#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_BITWISE_EMULATED_TERNARYLOGIC_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_BITWISE_EMULATED_TERNARYLOGIC_H_
#include <src/raze/vx/hw/x86/bitwise/Andnot.h>
#include <src/raze/vx/hw/x86/bitwise/BitAnd.h>
#include <src/raze/vx/hw/x86/bitwise/BitOr.h>
#include <src/raze/vx/hw/x86/bitwise/BitXor.h>
#include <src/raze/vx/hw/x86/bitwise/BitNot.h>
#include <src/raze/vx/hw/x86/construct/Zero.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class V, u8 Op, class Or, class Xor,
    class And, class Andnot, class Not, class Zero>
raze_always_inline V ternarylogic_emulated_(V x, V y, V z,
    std::integral_constant<u8, Op>, Or or_, Xor xor_, And and_,
    Andnot andn_, Not not_, Zero zero) noexcept
{
    if constexpr ((Op & 0xf0) == 0x00) {
        if constexpr (Op == 0x00) return zero();
        else if constexpr (Op == 0x01) return not_(or_(x, or_(y, z)));
        else if constexpr (Op == 0x02) return andn_(or_(x, y), z);
        else if constexpr (Op == 0x03) return not_(or_(x, y));
        else if constexpr (Op == 0x04) return andn_(or_(x, z), y);
        else if constexpr (Op == 0x05) return not_(or_(x, z));
        else if constexpr (Op == 0x06) return andn_(x, xor_(y, z));
        else if constexpr (Op == 0x07) return not_(or_(x, and_(y, z)));
        else if constexpr (Op == 0x08) return and_(andn_(x, y), z);
        else if constexpr (Op == 0x09) return not_(or_(x, xor_(y, z)));
        else if constexpr (Op == 0x0a) return andn_(x, z);
        else if constexpr (Op == 0x0b) return andn_(x, or_(not_(y), z));
        else if constexpr (Op == 0x0c) return andn_(x, y);
        else if constexpr (Op == 0x0d) return andn_(x, or_(y, not_(z)));
        else if constexpr (Op == 0x0e) return andn_(x, or_(y, z));
        else return not_(x);
    }
    else if constexpr ((Op & 0xf0) == 0x10) {
        if constexpr (Op == 0x10) return andn_(or_(y, z), x);
        else if constexpr (Op == 0x11) return not_(or_(y, z));
        else if constexpr (Op == 0x12) return andn_(y, xor_(x, z));
        else if constexpr (Op == 0x13) return not_(or_(y, and_(x, z)));
        else if constexpr (Op == 0x14) return andn_(z, xor_(x, y));
        else if constexpr (Op == 0x15) return not_(or_(z, and_(x, y)));
        else if constexpr (Op == 0x16) return or_(andn_(or_(y, z), x), andn_(x, xor_(y, z)));
        else if constexpr (Op == 0x17) return or_(not_(or_(y, z)), andn_(x, xor_(y, z)));
        else if constexpr (Op == 0x18) return and_(xor_(x, z), xor_(x, y));
        else if constexpr (Op == 0x19) return andn_(and_(x, y), not_(xor_(y, z)));
        else if constexpr (Op == 0x1a) return andn_(and_(x, y), xor_(x, z));
        else if constexpr (Op == 0x1b) return not_(or_(and_(z, x), andn_(z, y)));
        else if constexpr (Op == 0x1c) return andn_(and_(x, z), xor_(x, y));
        else if constexpr (Op == 0x1d) return not_(or_(and_(y, x), andn_(y, z)));
        else if constexpr (Op == 0x1e) return xor_(x, or_(y, z));
        else return not_(and_(x, or_(y, z)));
    }
    else if constexpr ((Op & 0xf0) == 0x20) {
        if constexpr (Op == 0x20) return and_(andn_(y, x), z);
        else if constexpr (Op == 0x21) return not_(or_(y, xor_(x, z)));
        else if constexpr (Op == 0x22) return andn_(y, z);
        else if constexpr (Op == 0x23) return andn_(y, or_(not_(x), z));
        else if constexpr (Op == 0x24) return and_(xor_(x, y), xor_(y, z));
        else if constexpr (Op == 0x25) return andn_(and_(x, y), xor_(x, not_(z)));
        else if constexpr (Op == 0x26) return andn_(and_(x, y), xor_(y, z));
        else if constexpr (Op == 0x27) return not_(or_(and_(z, y), andn_(z, x)));
        else if constexpr (Op == 0x28) return and_(z, xor_(x, y));
        else if constexpr (Op == 0x29) return or_(and_(z, xor_(y, x)), andn_(z, not_(or_(y, x))));
        else if constexpr (Op == 0x2a) return andn_(and_(y, x), z);
        else if constexpr (Op == 0x2b) return or_(andn_(and_(y, x), z), andn_(z, not_(or_(y, x))));
        else if constexpr (Op == 0x2c) return and_(or_(y, z), xor_(x, y));
        else if constexpr (Op == 0x2d) return xor_(x, or_(y, not_(z)));
        else if constexpr (Op == 0x2e) return or_(and_(y, not_(x)), andn_(y, z));
        else return or_(andn_(y, z), not_(x));
    }
    else if constexpr ((Op & 0xf0) == 0x30) {
        if constexpr (Op == 0x30) return andn_(y, x);
        else if constexpr (Op == 0x31) return andn_(y, or_(x, not_(z)));
        else if constexpr (Op == 0x32) return andn_(y, or_(x, z));
        else if constexpr (Op == 0x33) return not_(y);
        else if constexpr (Op == 0x34) return andn_(and_(y, z), xor_(x, y));
        else if constexpr (Op == 0x35) return not_(or_(and_(x, y), andn_(x, z)));
        else if constexpr (Op == 0x36) return xor_(y, or_(x, z));
        else if constexpr (Op == 0x37) return not_(and_(y, or_(x, z)));
        else if constexpr (Op == 0x38) return and_(or_(x, z), xor_(x, y));
        else if constexpr (Op == 0x39) return xor_(y, or_(x, not_(z)));
        else if constexpr (Op == 0x3a) return or_(and_(x, not_(y)), andn_(x, z));
        else if constexpr (Op == 0x3b) return or_(andn_(x, z), not_(y));
        else if constexpr (Op == 0x3c) return xor_(y, x);
        else if constexpr (Op == 0x3d) return or_(xor_(x, y), not_(or_(x, z)));
        else if constexpr (Op == 0x3e) return or_(andn_(x, z), xor_(x, y));
        else return not_(and_(y, x));
    }
    else if constexpr ((Op & 0xf0) == 0x40) {
        if constexpr (Op == 0x40) return and_(andn_(z, x), y);
        else if constexpr (Op == 0x41) return not_(or_(z, xor_(y, x)));
        else if constexpr (Op == 0x42) return and_(xor_(x, z), xor_(y, z));
        else if constexpr (Op == 0x43) return andn_(and_(x, z), xor_(x, not_(y)));
        else if constexpr (Op == 0x44) return andn_(z, y);
        else if constexpr (Op == 0x45) return andn_(z, or_(not_(x), y));
        else if constexpr (Op == 0x46) return andn_(and_(x, z), xor_(y, z));
        else if constexpr (Op == 0x47) return not_(or_(and_(y, z), andn_(y, x)));
        else if constexpr (Op == 0x48) return and_(y, xor_(x, z));
        else if constexpr (Op == 0x49) return or_(and_(y, xor_(x, z)), andn_(y, not_(or_(x, z))));
        else if constexpr (Op == 0x4a) return and_(or_(y, z), xor_(x, z));
        else if constexpr (Op == 0x4b) return xor_(x, or_(not_(y), z));
        else if constexpr (Op == 0x4c) return andn_(and_(x, z), y);
        else if constexpr (Op == 0x4d) return or_(andn_(and_(x, z), y), andn_(y, not_(or_(x, z))));
        else if constexpr (Op == 0x4e) return or_(and_(z, not_(x)), andn_(z, y));
        else return or_(not_(x), andn_(z, y));
    }
    else if constexpr ((Op & 0xf0) == 0x50) {
        if constexpr (Op == 0x50) return andn_(z, x);
        else if constexpr (Op == 0x51) return andn_(z, or_(x, not_(y)));
        else if constexpr (Op == 0x52) return andn_(and_(y, z), xor_(x, z));
        else if constexpr (Op == 0x53) return not_(or_(and_(x, z), andn_(x, y)));
        else if constexpr (Op == 0x54) return andn_(z, or_(x, y));
        else if constexpr (Op == 0x55) return not_(z);
        else if constexpr (Op == 0x56) return xor_(z, or_(y, x));
        else if constexpr (Op == 0x57) return not_(and_(z, or_(y, x)));
        else if constexpr (Op == 0x58) return and_(or_(x, y), xor_(x, z));
        else if constexpr (Op == 0x59) return xor_(z, or_(x, not_(y)));
        else if constexpr (Op == 0x5a) return xor_(z, x);
        else if constexpr (Op == 0x5b) return or_(xor_(x, z), not_(or_(x, y)));
        else if constexpr (Op == 0x5c) return or_(and_(x, not_(z)), andn_(x, y));
        else if constexpr (Op == 0x5d) return or_(andn_(x, y), not_(z));
        else if constexpr (Op == 0x5e) return or_(andn_(z, y), xor_(x, z));
        else return not_(and_(z, x));
    }
    else if constexpr ((Op & 0xf0) == 0x60) {
        if constexpr (Op == 0x60) return and_(x, xor_(y, z));
        else if constexpr (Op == 0x61) return or_(and_(x, xor_(y, z)), andn_(x, not_(or_(y, z))));
        else if constexpr (Op == 0x62) return and_(or_(x, z), xor_(y, z));
        else if constexpr (Op == 0x63) return xor_(y, or_(not_(x), z));
        else if constexpr (Op == 0x64) return and_(or_(x, y), xor_(y, z));
        else if constexpr (Op == 0x65) return xor_(z, or_(not_(x), y));
        else if constexpr (Op == 0x66) return xor_(z, y);
        else if constexpr (Op == 0x67) return or_(xor_(y, z), not_(or_(x, y)));
        else if constexpr (Op == 0x68) return or_(and_(x, xor_(y, z)), andn_(x, and_(y, z)));
        else if constexpr (Op == 0x69) return not_(xor_(x, xor_(y, z)));
        else if constexpr (Op == 0x6a) return xor_(z, and_(y, x));
        else if constexpr (Op == 0x6b) return or_(andn_(x, z), xor_(not_(x), xor_(y, z)));
        else if constexpr (Op == 0x6c) return xor_(y, and_(x, z));
        else if constexpr (Op == 0x6d) return or_(andn_(x, y), xor_(not_(x), xor_(y, z)));
        else if constexpr (Op == 0x6e) return or_(andn_(x, y), xor_(y, z));
        else return or_(xor_(y, z), not_(x));
    }
    else if constexpr ((Op & 0xf0) == 0x70) {
        if constexpr (Op == 0x70) return andn_(and_(y, z), x);
        else if constexpr (Op == 0x71) return or_(not_(or_(y, z)), and_(x, xor_(y, z)));
        else if constexpr (Op == 0x72) return or_(and_(z, not_(y)), andn_(z, x));
        else if constexpr (Op == 0x73) return or_(andn_(z, x), not_(y));
        else if constexpr (Op == 0x74) return or_(and_(y, not_(z)), andn_(y, x));
        else if constexpr (Op == 0x75) return or_(andn_(y, x), not_(z));
        else if constexpr (Op == 0x76) return or_(andn_(y, x), xor_(y, z));
        else if constexpr (Op == 0x77) return not_(and_(y, z));
        else if constexpr (Op == 0x78) return xor_(x, and_(y, z));
        else if constexpr (Op == 0x79) return or_(andn_(y, x), xor_(not_(y), xor_(x, z)));
        else if constexpr (Op == 0x7a) return or_(andn_(y, x), xor_(x, z));
        else if constexpr (Op == 0x7b) return or_(xor_(x, z), not_(y));
        else if constexpr (Op == 0x7c) return or_(andn_(z, x), xor_(x, y));
        else if constexpr (Op == 0x7d) return or_(xor_(x, y), not_(z));
        else if constexpr (Op == 0x7e) return or_(xor_(x, y), xor_(x, z));
        else return not_(and_(x, and_(y, z)));
    }
    else if constexpr ((Op & 0xf0) == 0x80) {
        if constexpr (Op == 0x80) return and_(x, and_(y, z));
        else if constexpr (Op == 0x81) return andn_(xor_(x, z), xor_(x, not_(y)));
        else if constexpr (Op == 0x82) return andn_(xor_(y, x), z);
        else if constexpr (Op == 0x83) return andn_(xor_(x, y), or_(not_(x), z));
        else if constexpr (Op == 0x84) return andn_(xor_(x, z), y);
        else if constexpr (Op == 0x85) return andn_(xor_(x, z), or_(y, not_(z)));
        else if constexpr (Op == 0x86) return and_(or_(y, z), xor_(z, xor_(x, y)));
        else if constexpr (Op == 0x87) return not_(xor_(x, and_(y, z)));
        else if constexpr (Op == 0x88) return and_(z, y);
        else if constexpr (Op == 0x89) return andn_(xor_(y, z), or_(not_(x), y));
        else if constexpr (Op == 0x8a) return andn_(andn_(y, x), z);
        else if constexpr (Op == 0x8b) return or_(and_(y, z), andn_(y, not_(x)));
        else if constexpr (Op == 0x8c) return andn_(andn_(z, x), y);
        else if constexpr (Op == 0x8d) return or_(and_(z, y), andn_(z, not_(x)));
        else if constexpr (Op == 0x8e) return or_(and_(y, z), andn_(x, xor_(y, z)));
        else return or_(and_(y, z), not_(x));
    }
    else if constexpr ((Op & 0xf0) == 0x90) {
        if constexpr (Op == 0x90) return andn_(xor_(y, z), x);
        else if constexpr (Op == 0x91) return andn_(xor_(y, z), or_(x, not_(y)));
        else if constexpr (Op == 0x92) return and_(or_(x, z), xor_(z, xor_(x, y)));
        else if constexpr (Op == 0x93) return not_(xor_(y, and_(x, z)));
        else if constexpr (Op == 0x94) return and_(or_(x, y), xor_(y, xor_(x, z)));
        else if constexpr (Op == 0x95) return not_(xor_(z, and_(y, x)));
        else if constexpr (Op == 0x96) return xor_(x, xor_(y, z));
        else if constexpr (Op == 0x97) return or_(andn_(xor_(y, z), x), andn_(x, not_(and_(y, z))));
        else if constexpr (Op == 0x98) return andn_(xor_(y, z), or_(x, y));
        else if constexpr (Op == 0x99) return not_(xor_(z, y));
        else if constexpr (Op == 0x9a) return xor_(andn_(y, x), z);
        else if constexpr (Op == 0x9b) return or_(andn_(x, z), xor_(y, not_(z)));
        else if constexpr (Op == 0x9c) return xor_(andn_(z, x), y);
        else if constexpr (Op == 0x9d) return or_(andn_(x, y), xor_(y, not_(z)));
        else if constexpr (Op == 0x9e) return or_(and_(y, z), xor_(z, xor_(x, y)));
        else return not_(and_(x, xor_(y, z)));
    }
    else if constexpr ((Op & 0xf0) == 0xa0) {
        if constexpr (Op == 0xa0) return and_(z, x);
        else if constexpr (Op == 0xa1) return andn_(xor_(x, z), or_(x, not_(y)));
        else if constexpr (Op == 0xa2) return andn_(andn_(x, y), z);
        else if constexpr (Op == 0xa3) return or_(and_(x, z), andn_(x, not_(y)));
        else if constexpr (Op == 0xa4) return andn_(xor_(x, z), or_(x, y));
        else if constexpr (Op == 0xa5) return not_(xor_(z, x));
        else if constexpr (Op == 0xa6) return xor_(andn_(x, y), z);
        else if constexpr (Op == 0xa7) return or_(andn_(y, z), xor_(x, not_(z)));
        else if constexpr (Op == 0xa8) return and_(z, or_(x, y));
        else if constexpr (Op == 0xa9) return not_(xor_(z, or_(y, x)));
        else if constexpr (Op == 0xaa) return z;
        else if constexpr (Op == 0xab) return or_(z, not_(or_(y, x)));
        else if constexpr (Op == 0xac) return or_(and_(x, z), andn_(x, y));
        else if constexpr (Op == 0xad) return or_(and_(y, z), xor_(x, not_(z)));
        else if constexpr (Op == 0xae) return or_(z, andn_(x, y));
        else return or_(z, not_(x));
    }
    else if constexpr ((Op & 0xf0) == 0xb0) {
        if constexpr (Op == 0xb0) return andn_(andn_(z, y), x);
        else if constexpr (Op == 0xb1) return or_(and_(z, x), andn_(z, not_(y)));
        else if constexpr (Op == 0xb2) return or_(and_(y, and_(x, z)), andn_(y, or_(x, z)));
        else if constexpr (Op == 0xb3) return or_(and_(x, z), not_(y));
        else if constexpr (Op == 0xb4) return xor_(andn_(z, y), x);
        else if constexpr (Op == 0xb5) return or_(andn_(y, x), xor_(x, not_(z)));
        else if constexpr (Op == 0xb6) return or_(and_(x, z), xor_(x, xor_(y, z)));
        else if constexpr (Op == 0xb7) return not_(and_(y, xor_(x, z)));
        else if constexpr (Op == 0xb8) return or_(and_(y, z), andn_(y, x));
        else if constexpr (Op == 0xb9) return or_(and_(x, z), xor_(y, not_(z)));
        else if constexpr (Op == 0xba) return or_(andn_(y, x), z);
        else if constexpr (Op == 0xbb) return or_(z, not_(y));
        else if constexpr (Op == 0xbc) return or_(and_(x, z), xor_(x, y));
        else if constexpr (Op == 0xbd) return or_(xor_(x, y), xor_(x, not_(z)));
        else if constexpr (Op == 0xbe) return or_(z, xor_(y, x));
        else return or_(z, not_(and_(y, x)));
    }
    else if constexpr ((Op & 0xf0) == 0xc0) {
        if constexpr (Op == 0xc0) return and_(y, x);
        else if constexpr (Op == 0xc1) return andn_(xor_(x, y), or_(x, not_(z)));
        else if constexpr (Op == 0xc2) return andn_(xor_(y, x), or_(x, z));
        else if constexpr (Op == 0xc3) return not_(xor_(y, x));
        else if constexpr (Op == 0xc4) return andn_(andn_(x, z), y);
        else if constexpr (Op == 0xc5) return or_(and_(x, y), andn_(x, not_(z)));
        else if constexpr (Op == 0xc6) return xor_(andn_(x, z), y);
        else if constexpr (Op == 0xc7) return or_(andn_(z, y), xor_(x, not_(y)));
        else if constexpr (Op == 0xc8) return and_(y, or_(x, z));
        else if constexpr (Op == 0xc9) return not_(xor_(y, or_(x, z)));
        else if constexpr (Op == 0xca) return or_(and_(x, y), andn_(x, z));
        else if constexpr (Op == 0xcb) return or_(and_(y, z), xor_(x, not_(y)));
        else if constexpr (Op == 0xcc) return y;
        else if constexpr (Op == 0xcd) return or_(y, not_(or_(x, z)));
        else if constexpr (Op == 0xce) return or_(andn_(x, z), y);
        else return or_(y, not_(x));
    }
    else if constexpr ((Op & 0xf0) == 0xd0) {
        if constexpr (Op == 0xd0) return andn_(andn_(y, z), x);
        else if constexpr (Op == 0xd1) return or_(and_(y, x), andn_(y, not_(z)));
        else if constexpr (Op == 0xd2) return xor_(andn_(y, z), x);
        else if constexpr (Op == 0xd3) return or_(andn_(z, x), xor_(x, not_(y)));
        else if constexpr (Op == 0xd4) return or_(andn_(z, y), andn_(xor_(y, z), x));
        else if constexpr (Op == 0xd5) return or_(and_(x, y), not_(z));
        else if constexpr (Op == 0xd6) return or_(and_(x, y), xor_(y, xor_(x, z)));
        else if constexpr (Op == 0xd7) return not_(and_(z, xor_(y, x)));
        else if constexpr (Op == 0xd8) return or_(and_(z, y), andn_(z, x));
        else if constexpr (Op == 0xd9) return or_(and_(x, y), xor_(y, not_(z)));
        else if constexpr (Op == 0xda) return or_(and_(x, y), xor_(x, z));
        else if constexpr (Op == 0xdb) return or_(xor_(x, z), xor_(x, not_(y)));
        else if constexpr (Op == 0xdc) return or_(andn_(z, x), y);
        else if constexpr (Op == 0xdd) return or_(y, not_(z));
        else if constexpr (Op == 0xde) return or_(y, xor_(x, z));
        else return or_(y, not_(and_(x, z)));
    }
    else if constexpr ((Op & 0xf0) == 0xe0) {
        if constexpr (Op == 0xe0) return and_(x, or_(y, z));
        else if constexpr (Op == 0xe1) return not_(xor_(x, or_(y, z)));
        else if constexpr (Op == 0xe2) return or_(and_(y, x), andn_(y, z));
        else if constexpr (Op == 0xe3) return or_(and_(x, z), xor_(x, not_(y)));
        else if constexpr (Op == 0xe4) return or_(and_(z, x), andn_(z, y));
        else if constexpr (Op == 0xe5) return or_(and_(x, y), xor_(x, not_(z)));
        else if constexpr (Op == 0xe6) return or_(and_(x, y), xor_(y, z));
        else if constexpr (Op == 0xe7) return or_(xor_(y, z), xor_(x, not_(y)));
        else if constexpr (Op == 0xe8) return or_(and_(y, z), and_(x, xor_(y, z)));
        else if constexpr (Op == 0xe9) return or_(and_(x, y), xor_(y, xor_(x, not_(z))));
        else if constexpr (Op == 0xea) return or_(z, and_(y, x));
        else if constexpr (Op == 0xeb) return or_(z, not_(xor_(y, x)));
        else if constexpr (Op == 0xec) return or_(y, and_(x, z));
        else if constexpr (Op == 0xed) return or_(y, not_(xor_(x, z)));
        else if constexpr (Op == 0xee) return or_(z, y);
        else return or_(y, or_(not_(x), z));
    }
    else {
        if constexpr (Op == 0xf0) return x;
        else if constexpr (Op == 0xf1) return or_(x, not_(or_(y, z)));
        else if constexpr (Op == 0xf2) return or_(andn_(y, z), x);
        else if constexpr (Op == 0xf3) return or_(x, not_(y));
        else if constexpr (Op == 0xf4) return or_(andn_(z, y), x);
        else if constexpr (Op == 0xf5) return or_(x, not_(z));
        else if constexpr (Op == 0xf6) return or_(x, xor_(y, z));
        else if constexpr (Op == 0xf7) return or_(x, not_(and_(y, z)));
        else if constexpr (Op == 0xf8) return or_(x, and_(y, z));
        else if constexpr (Op == 0xf9) return or_(x, not_(xor_(y, z)));
        else if constexpr (Op == 0xfa) return or_(z, x);
        else if constexpr (Op == 0xfb) return or_(x, or_(not_(y), z));
        else if constexpr (Op == 0xfc) return or_(y, x);
        else if constexpr (Op == 0xfd) return or_(or_(x, y), not_(z));
        else if constexpr (Op == 0xfe) return or_(or_(x, y), z);
        else return not_(zero());
    }
}

template <class V, u8 Op, raw_mask_type M, class Select, class Or,
    class Xor, class And, class Andnot, class Not, class Zero>
raze_nodiscard raze_always_inline V ternarylogic_emulated_(V x, V y, V z,
    std::integral_constant<u8, Op> op, M mask, Select selector, Or or_,
    Xor xor_, And and_, Andnot andn_, Not not_, Zero zero) noexcept
{
    return selector(ternarylogic_emulated_(x, y, z, op, or_, xor_, and_, andn_, not_, zero), mask);
}

template <class V, u8 Op, raw_mask_type M, class Select, class Or,
    class Xor, class And, class Andnot, class Not, class Zero>
raze_always_inline V ternarylogic_emulated_(V x, V y, V z,
    std::integral_constant<u8, Op> op, M mask, Select selector, V src, Or or_,
    Xor xor_, And and_, Andnot andn_, Not not_, Zero zero) noexcept
{
    return selector(ternarylogic_emulated_(x, y, z, op, or_, xor_, and_, andn_, not_, zero), src, mask);
}

__RAZE_VX_NAMESPACE_END
#endif
