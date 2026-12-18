#pragma once

#include <src/raze/concurrency/Config.h>
#include <algorithm>
#include <limits>

__RAZE_CONCURRENCY_NAMESPACE_BEGIN

struct chunk_geometry {
	sizetype chunk_size = 0;
	sizetype num_chunks = 0;
};

raze_nodiscard inline chunk_geometry calculate_chunk_geometry(
	sizetype total_size,
	sizetype threads,
	sizetype min_chunk_size,
	sizetype elem_size,
	sizetype align_bytes = cache_line_size
) noexcept {
	if (total_size == 0)
		return { 0, 0 };
	if (threads <= 1 || total_size <= min_chunk_size)
		return { total_size, 1 };

	const sizetype span_bytes = (std::max)(cache_line_size, align_bytes);
	const sizetype elems_per_span = (elem_size > 0 && (span_bytes / elem_size) > 0)
		? (span_bytes / elem_size)
		: sizetype{ 1 };

	const sizetype target_chunks = (threads <= (std::numeric_limits<sizetype>::max)() / 8)
		? (threads * 8)
		: (std::numeric_limits<sizetype>::max)();
	const sizetype raw_chunk_size = (std::max)(min_chunk_size, total_size / target_chunks);

	sizetype chunk_size = elems_per_span;
	if (raw_chunk_size > 0) {
		const sizetype blocks = (raw_chunk_size - 1) / elems_per_span + 1;
		if (blocks <= (std::numeric_limits<sizetype>::max)() / elems_per_span)
			chunk_size = (std::max)(elems_per_span, blocks * elems_per_span);
		else
			chunk_size = raw_chunk_size;
	}

	const sizetype num_chunks = total_size / chunk_size + (total_size % chunk_size != 0 ? 1 : 0);
	return { chunk_size, num_chunks };
}

__RAZE_CONCURRENCY_NAMESPACE_END

