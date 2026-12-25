#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_TRANSFORM_HEXCOMMON_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_TRANSFORM_HEXCOMMON_H_
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/vx/hw/ArchTag.h>
#include <concepts>
#include <cstddef>
#include <iterator>
#include <type_traits>
#include <utility>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

#if defined(RAZE_TARGET_NAMESPACE)
using ::raze::algorithm::unhex_result;
#endif

template <class T>
consteval bool is_byte_int_hex() noexcept {
	using U = std::remove_cvref_t<T>;
	if constexpr (std::integral<U> && !std::same_as<U, bool>) return sizeof(U) == 1;
	return false;
}

template <class Dest>
consteval auto deduce_hex_dest_value_type() noexcept {
	using D = std::remove_cvref_t<Dest>;
	using ContigVal = destination_value_t<D>;
	if constexpr (!std::is_void_v<ContigVal>) return std::type_identity<ContigVal>{};
	else if constexpr (requires { typename D::unchecked_iterator_type::container_type::value_type; })
		return std::type_identity<typename D::unchecked_iterator_type::container_type::value_type>{};
	else if constexpr (requires { typename std::indirectly_readable_traits<typename D::unchecked_iterator_type>::value_type; })
		return std::type_identity<typename std::indirectly_readable_traits<typename D::unchecked_iterator_type>::value_type>{};
	else
		return std::type_identity<void>{};
}

template <class Dest>
using hex_dest_value_t = typename decltype(deduce_hex_dest_value_type<Dest>())::type;

template <class T>
struct is_byte_like_hex : std::bool_constant<
	std::same_as<std::remove_cvref_t<T>, std::byte> || is_byte_int_hex<T>()> {};

template <class T>
inline constexpr bool is_byte_like_hex_v = is_byte_like_hex<T>::value;

template <bool Uppercase, class OutT>
raze_always_inline constexpr OutT nibble_to_hex(unsigned n) noexcept {
	constexpr const char* digits = Uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
	return static_cast<OutT>(digits[n & 0x0Fu]);
}

template <class Ch>
raze_always_inline constexpr int hex_char_to_nibble(Ch ch) noexcept {
	using U = std::make_unsigned_t<std::remove_cvref_t<Ch>>;
	const auto c = static_cast<U>(ch);
	if (c >= static_cast<U>('0') && c <= static_cast<U>('9')) return static_cast<int>(c - static_cast<U>('0'));
	if (c >= static_cast<U>('A') && c <= static_cast<U>('F')) return static_cast<int>(c - static_cast<U>('A') + 10);
	if (c >= static_cast<U>('a') && c <= static_cast<U>('f')) return static_cast<int>(c - static_cast<U>('a') + 10);
	return -1;
}

template <class T>
raze_always_inline constexpr u8 to_hex_byte(T v) noexcept {
	if constexpr (std::same_as<std::remove_cvref_t<T>, std::byte>)
		return std::to_integer<u8>(v);
	else
		return static_cast<u8>(v);
}

#if defined(raze_processor_x86)
template <bool Uppercase, arch::ISA ISA>
raze_always_inline void hex_encode_x86_chunk_16(const void* in_ptr, void* out_ptr) noexcept {
	if constexpr (vx::has_ssse3<ISA>) {
		const __m128i lut = Uppercase
			? _mm_setr_epi8('0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F')
			: _mm_setr_epi8('0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f');
		const __m128i mask0f = _mm_set1_epi8(0x0F);
		const __m128i v = _mm_loadu_si128(static_cast<const __m128i*>(in_ptr));
		const __m128i hi = _mm_shuffle_epi8(lut, _mm_and_si128(_mm_srli_epi16(v, 4), mask0f));
		const __m128i lo = _mm_shuffle_epi8(lut, _mm_and_si128(v, mask0f));
		const __m128i r0 = _mm_unpacklo_epi8(hi, lo);
		const __m128i r1 = _mm_unpackhi_epi8(hi, lo);
		auto* dst = static_cast<u8*>(out_ptr);
		_mm_storeu_si128(reinterpret_cast<__m128i*>(dst), r0);
		_mm_storeu_si128(reinterpret_cast<__m128i*>(dst + 16), r1);
	}
}

template <bool Uppercase, arch::ISA ISA>
raze_always_inline void hex_encode_x86_chunk_32(const void* in_ptr, void* out_ptr) noexcept {
	if constexpr (vx::has_avx2<ISA>) {
		const __m128i lut128 = Uppercase
			? _mm_setr_epi8('0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F')
			: _mm_setr_epi8('0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f');
		const __m256i lut = _mm256_broadcastsi128_si256(lut128);
		const __m256i mask0f = _mm256_set1_epi8(0x0F);
		const __m256i v = _mm256_loadu_si256(static_cast<const __m256i*>(in_ptr));
		const __m256i hi = _mm256_shuffle_epi8(lut, _mm256_and_si256(_mm256_srli_epi16(v, 4), mask0f));
		const __m256i lo = _mm256_shuffle_epi8(lut, _mm256_and_si256(v, mask0f));
		const __m256i u0 = _mm256_unpacklo_epi8(hi, lo);
		const __m256i u1 = _mm256_unpackhi_epi8(hi, lo);
		const __m256i r0 = _mm256_permute2x128_si256(u0, u1, 0x20);
		const __m256i r1 = _mm256_permute2x128_si256(u0, u1, 0x31);
		auto* dst = static_cast<u8*>(out_ptr);
		_mm256_storeu_si256(reinterpret_cast<__m256i*>(dst), r0);
		_mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + 32), r1);
	}
}

raze_always_inline bool unhex_decode_x86_chunk_16(const void* in_ptr, void* out_ptr) noexcept {
	const __m128i v = _mm_loadu_si128(static_cast<const __m128i*>(in_ptr));
	// Convert to uppercase for A-F / a-f check without altering digits.
	const __m128i is_dig = _mm_and_si128(
		_mm_cmpgt_epi8(v, _mm_set1_epi8('0' - 1)),
		_mm_cmpgt_epi8(_mm_set1_epi8('9' + 1), v));
	const __m128i upper = _mm_and_si128(v, _mm_set1_epi8(static_cast<char>(0xDF)));
	const __m128i is_alpha = _mm_and_si128(
		_mm_cmpgt_epi8(upper, _mm_set1_epi8('A' - 1)),
		_mm_cmpgt_epi8(_mm_set1_epi8('F' + 1), upper));
	const __m128i valid = _mm_or_si128(is_dig, is_alpha);
	if (_mm_movemask_epi8(valid) != 0xFFFF) return false;

	const __m128i dig_val = _mm_sub_epi8(v, _mm_set1_epi8('0'));
	const __m128i alpha_val = _mm_sub_epi8(upper, _mm_set1_epi8('A' - 10));
	const __m128i nib = _mm_or_si128(_mm_and_si128(is_dig, dig_val), _mm_andnot_si128(is_dig, alpha_val));

	// Pair adjacent nibbles: even -> high nibble, odd -> low nibble.
	const __m128i hi = _mm_slli_epi16(_mm_and_si128(nib, _mm_set1_epi16(0x00FF)), 4);
	const __m128i lo = _mm_srli_epi16(nib, 8);
	const __m128i combined = _mm_or_si128(hi, lo);
	const __m128i packed = _mm_packus_epi16(combined, combined);
	_mm_storel_epi64(static_cast<__m128i*>(out_ptr), packed);
	return true;
}

template <arch::ISA ISA>
raze_always_inline bool unhex_decode_x86_chunk_32(const void* in_ptr, void* out_ptr) noexcept {
	if constexpr (vx::has_avx2<ISA>) {
		const __m256i v = _mm256_loadu_si256(static_cast<const __m256i*>(in_ptr));
		const __m256i is_dig = _mm256_and_si256(
			_mm256_cmpgt_epi8(v, _mm256_set1_epi8('0' - 1)),
			_mm256_cmpgt_epi8(_mm256_set1_epi8('9' + 1), v));
		const __m256i upper = _mm256_and_si256(v, _mm256_set1_epi8(static_cast<char>(0xDF)));
		const __m256i is_alpha = _mm256_and_si256(
			_mm256_cmpgt_epi8(upper, _mm256_set1_epi8('A' - 1)),
			_mm256_cmpgt_epi8(_mm256_set1_epi8('F' + 1), upper));
		const __m256i valid = _mm256_or_si256(is_dig, is_alpha);
		if (static_cast<u32>(_mm256_movemask_epi8(valid)) != 0xFFFFFFFFu) return false;

		const __m256i dig_val = _mm256_sub_epi8(v, _mm256_set1_epi8('0'));
		const __m256i alpha_val = _mm256_sub_epi8(upper, _mm256_set1_epi8('A' - 10));
		const __m256i nib = _mm256_or_si256(_mm256_and_si256(is_dig, dig_val), _mm256_andnot_si256(is_dig, alpha_val));

		const __m256i hi = _mm256_slli_epi16(_mm256_and_si256(nib, _mm256_set1_epi16(0x00FF)), 4);
		const __m256i lo = _mm256_srli_epi16(nib, 8);
		const __m256i combined = _mm256_or_si256(hi, lo);
		const __m256i packed = _mm256_permute4x64_epi64(_mm256_packus_epi16(combined, combined), 0xD8);
		_mm_storeu_si128(static_cast<__m128i*>(out_ptr), _mm256_castsi256_si128(packed));
		return true;
	}
	return false;
}
#endif

template <bool Uppercase, class Traits>
struct hex_encode_kernel {
	template <source Source, destination Destination>
	struct kernel {
		using source_type = std::remove_cvref_t<Source>;
		using dest_type = std::remove_cvref_t<Destination>;
		using iterator_type = typename source_type::iterator_type;
		using out_iterator_type = typename dest_type::iterator_type;
		using unchecked_it = typename source_type::unchecked_iterator_type;
		using unchecked_sent = typename source_type::unchecked_sentinel_type;
		using unchecked_out = typename dest_type::unchecked_iterator_type;

		using in_val_t = std::iter_value_t<unchecked_it>;
		using out_val_t = hex_dest_value_t<dest_type>;
		using vector_value_type = u8;

		static consteval bool is_byte_pair() noexcept {
			return contiguous_source<source_type> && contiguous_destination<dest_type> &&
				!traits::is_iterator_volatile_v<iterator_type> &&
				!traits::is_iterator_volatile_v<out_iterator_type> &&
				is_byte_like_hex_v<in_val_t> &&
				is_byte_int_hex<out_val_t>();
		}

		static consteval bool vectorizable() noexcept {
			return is_byte_pair();
		}

		raze_no_unique_address source_type _source;
		raze_no_unique_address dest_type _dest;
		unchecked_it _in;
		raze_no_unique_address unchecked_sent _sent;
		unchecked_out _out;

		constexpr explicit kernel(Source&& src, Destination&& dst)
			: _source(std::forward<Source>(src)), _dest(std::forward<Destination>(dst)),
			  _in(_source.ubegin()), _sent(_source.uend()), _out(_dest.ubegin())
		{}

		raze_always_inline constexpr void operator()() {
			using out_t = std::conditional_t<std::is_void_v<out_val_t>, char, out_val_t>;
			if constexpr (is_byte_like_hex_v<in_val_t>) {
				for (; _in != _sent; ++_in) {
					const u8 b = algorithm::to_hex_byte(*_in);
					*_out = algorithm::nibble_to_hex<Uppercase, out_t>(b >> 4);
					++_out;
					*_out = algorithm::nibble_to_hex<Uppercase, out_t>(b);
					++_out;
				}
			}
			else {
				using unsigned_in = std::make_unsigned_t<std::remove_cvref_t<in_val_t>>;
				for (; _in != _sent; ++_in) {
					const unsigned_in val = static_cast<unsigned_in>(*_in);
					for (int shift = static_cast<int>(sizeof(unsigned_in) * 8) - 4; shift >= 0; shift -= 4) {
						*_out = algorithm::nibble_to_hex<Uppercase, out_t>(static_cast<unsigned>((val >> shift) & 0x0Fu));
						++_out;
					}
				}
			}
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, sizetype /*aligned_size*/) {
			auto* in_ptr = algorithm::to_address(_in);
			auto* out_ptr = algorithm::to_address(_out);
			const auto* end_ptr = algorithm::to_address(_sent);
			sizetype rem = static_cast<sizetype>(end_ptr - in_ptr);

#if defined(raze_processor_x86)
			constexpr auto isa = vx::abi_t<Tag>::isa;
			if constexpr (vx::has_avx2<isa>) {
				while (rem >= 32) {
					algorithm::hex_encode_x86_chunk_32<Uppercase, isa>(in_ptr, out_ptr);
					in_ptr += 32;
					out_ptr += 64;
					rem -= 32;
				}
			}
			if constexpr (vx::has_ssse3<isa>) {
				while (rem >= 16) {
					algorithm::hex_encode_x86_chunk_16<Uppercase, isa>(in_ptr, out_ptr);
					in_ptr += 16;
					out_ptr += 32;
					rem -= 16;
				}
			}
#endif
			source_type::from_ptr(_in, in_ptr);
			dest_type::from_ptr(_out, out_ptr);
		}

		raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size()
			requires(constexpr_sized_source<source_type>)
		{
			return source_type::static_size();
		}

		raze_nodiscard constexpr raze_always_inline auto size() const {
			return _source.size();
		}

		static consteval auto targets() {
			return algorithm::targets<arch::ISA::AVX2, arch::ISA::SSSE3>{};
		}

		raze_nodiscard constexpr raze_always_inline std::ranges::in_out_result<iterator_type, out_iterator_type> result() {
			return { _source.wrap(std::move(_in)), _dest.wrap(std::move(_out)) };
		}
	};
};

template <class Traits>
struct unhex_decode_kernel {
	template <source Source, destination Destination>
	struct kernel {
		using source_type = std::remove_cvref_t<Source>;
		using dest_type = std::remove_cvref_t<Destination>;
		using iterator_type = typename source_type::iterator_type;
		using out_iterator_type = typename dest_type::iterator_type;
		using unchecked_it = typename source_type::unchecked_iterator_type;
		using unchecked_sent = typename source_type::unchecked_sentinel_type;
		using unchecked_out = typename dest_type::unchecked_iterator_type;

		using in_val_t = std::iter_value_t<unchecked_it>;
		using out_val_t = hex_dest_value_t<dest_type>;
		using vector_value_type = u8;

		static consteval bool is_byte_pair() noexcept {
			return contiguous_source<source_type> && contiguous_destination<dest_type> &&
				!traits::is_iterator_volatile_v<iterator_type> &&
				!traits::is_iterator_volatile_v<out_iterator_type> &&
				is_byte_int_hex<in_val_t>() &&
				is_byte_like_hex_v<out_val_t>;
		}

		static consteval bool vectorizable() noexcept {
			return is_byte_pair();
		}

		raze_no_unique_address source_type _source;
		raze_no_unique_address dest_type _dest;
		unchecked_it _in;
		raze_no_unique_address unchecked_sent _sent;
		unchecked_out _out;
		bool _ok = true;

		constexpr explicit kernel(Source&& src, Destination&& dst)
			: _source(std::forward<Source>(src)), _dest(std::forward<Destination>(dst)),
			  _in(_source.ubegin()), _sent(_source.uend()), _out(_dest.ubegin())
		{}

		raze_always_inline constexpr void operator()() {
			using out_t = std::conditional_t<std::is_void_v<out_val_t>, u8, out_val_t>;
			if constexpr (sizeof(out_t) == 1) {
				while (_in != _sent) {
					if constexpr (std::forward_iterator<unchecked_it>) {
						auto first_it = _in;
						const int hi = algorithm::hex_char_to_nibble(*_in);
						if (hi < 0) {
							_ok = false;
							return;
						}
						++_in;
						if (_in == _sent) {
							_in = first_it;
							_ok = false;
							return;
						}
						const int lo = algorithm::hex_char_to_nibble(*_in);
						if (lo < 0) {
							_ok = false;
							return;
						}
						++_in;
						const u8 byte_val = static_cast<u8>((hi << 4) | lo);
						if constexpr (std::same_as<std::remove_cvref_t<out_t>, std::byte>)
							*_out = static_cast<std::byte>(byte_val);
						else
							*_out = static_cast<out_t>(byte_val);
						++_out;
					}
					else {
						const int hi = algorithm::hex_char_to_nibble(*_in);
						if (hi < 0) {
							_ok = false;
							return;
						}
						++_in;
						if (_in == _sent) {
							_ok = false;
							return;
						}
						const int lo = algorithm::hex_char_to_nibble(*_in);
						if (lo < 0) {
							_ok = false;
							return;
						}
						++_in;
						const u8 byte_val = static_cast<u8>((hi << 4) | lo);
						if constexpr (std::same_as<std::remove_cvref_t<out_t>, std::byte>)
							*_out = static_cast<std::byte>(byte_val);
						else
							*_out = static_cast<out_t>(byte_val);
						++_out;
					}
				}
			}
			else {
				using unsigned_out = std::make_unsigned_t<std::remove_cvref_t<out_val_t>>;
				constexpr int nibbles = static_cast<int>(sizeof(unsigned_out) * 2);
				while (_in != _sent) {
					if constexpr (std::forward_iterator<unchecked_it>) {
						auto start_it = _in;
						unsigned_out val = 0;
						for (int i = 0; i < nibbles; ++i) {
							if (_in == _sent) {
								_in = start_it;
								_ok = false;
								return;
							}
							const int nib = algorithm::hex_char_to_nibble(*_in);
							if (nib < 0) {
								_ok = false;
								return;
							}
							val = static_cast<unsigned_out>((val << 4) | static_cast<unsigned_out>(nib));
							++_in;
						}
						*_out = static_cast<out_val_t>(val);
						++_out;
					}
					else {
						unsigned_out val = 0;
						for (int i = 0; i < nibbles; ++i) {
							if (_in == _sent) {
								_ok = false;
								return;
							}
							const int nib = algorithm::hex_char_to_nibble(*_in);
							if (nib < 0) {
								_ok = false;
								return;
							}
							val = static_cast<unsigned_out>((val << 4) | static_cast<unsigned_out>(nib));
							++_in;
						}
						*_out = static_cast<out_val_t>(val);
						++_out;
					}
				}
			}
		}

		template <vectorizable_tag Tag>
		raze_always_inline bool operator()(Tag, sizetype /*aligned_size*/) {
			auto* in_ptr = algorithm::to_address(_in);
			auto* out_ptr = algorithm::to_address(_out);
			const auto* end_ptr = algorithm::to_address(_sent);
			sizetype rem = static_cast<sizetype>(end_ptr - in_ptr);

#if defined(raze_processor_x86)
			constexpr auto isa = vx::abi_t<Tag>::isa;
			if constexpr (vx::has_avx2<isa>) {
				while (rem >= 32) {
					if (!algorithm::unhex_decode_x86_chunk_32<isa>(in_ptr, out_ptr)) {
						source_type::from_ptr(_in, in_ptr);
						dest_type::from_ptr(_out, out_ptr);
						(*this)();
						return false;
					}
					in_ptr += 32;
					out_ptr += 16;
					rem -= 32;
				}
			}
			while (rem >= 16) {
				if (!algorithm::unhex_decode_x86_chunk_16(in_ptr, out_ptr)) {
					source_type::from_ptr(_in, in_ptr);
					dest_type::from_ptr(_out, out_ptr);
					(*this)();
					return false;
				}
				in_ptr += 16;
				out_ptr += 8;
				rem -= 16;
			}
#endif
			source_type::from_ptr(_in, in_ptr);
			dest_type::from_ptr(_out, out_ptr);
			return true;
		}

		raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size()
			requires(constexpr_sized_source<source_type>)
		{
			return source_type::static_size();
		}

		raze_nodiscard constexpr raze_always_inline auto size() const {
			return _source.size();
		}

		static consteval auto targets() {
			return algorithm::targets<arch::ISA::AVX2, arch::ISA::SSE2>{};
		}

		raze_nodiscard constexpr raze_always_inline unhex_result<iterator_type, out_iterator_type> result() {
			return { _source.wrap(std::move(_in)), _dest.wrap(std::move(_out)), _ok };
		}
	};
};

__RAZE_ALGORITHM_NAMESPACE_END
#endif
