#pragma once

#include <cstdint>


// In the comments, + and * are the nim sum (xor) and product. For F = 2^w, w a power of two,
// F * F = F + F/2; so for x = x1 F + x0 and y = y1 F + y0 with x0, x1, y0, y1 < F,
// x * y = (m + x0 y0) F + x0 y0 + x1 y1 F/2, m = (x0 + x1)(y0 + y1): three products below F, and
// one by F/2.

// The nim product of a, b < 2^w by the recursion above, in O(w^2); for the tables below.
inline uint32_t NimProductSlow(uint32_t a, uint32_t b, int w = 16) {
  if (w == 1) return a & b;
  const int h = w / 2;
  const uint32_t mask = (1u << h) - 1, a0 = a & mask, a1 = a >> h, b0 = b & mask, b1 = b >> h;
  const uint32_t low = NimProductSlow(a0, b0, h), mid = NimProductSlow(a0 ^ a1, b0 ^ b1, h);
  const uint32_t high = NimProductSlow(NimProductSlow(a1, b1, h), 1u << (h - 1), h);
  return (mid ^ low) << h | (low ^ high);
}

// The nim product of 64-bit nimbers, in 28 table lookups (13 ns): the recursion above at
// F = 2^32 and 2^16, and below 2^16, x * y = g^(log x + log y) for the generator g = 10279,
// 2^15 being g^3. The 512 KiB of tables are built in about 1 ms at the first call.
inline uint64_t NimProduct(uint64_t a, uint64_t b) {
  static const struct Tables {
    uint16_t log[1 << 16], exp[3 * 65535];
    Tables() {
      uint16_t g[16];  // g * 2^j, to multiply by g bit by bit
      for (int j = 0; j < 16; j++) g[j] = NimProductSlow(10279, 1 << j);
      for (uint32_t i = 0, x = 1; i < 65535; i++) {
        exp[i] = exp[i + 65535] = exp[i + 2 * 65535] = x, log[x] = i;
        uint32_t y = 0;
        for (int j = 0; j < 16; j++) y ^= x >> j & 1 ? g[j] : 0;
        x = y;
      }
    }
  } t;
  auto mul16 = [&](uint32_t x, uint32_t y, int s) -> uint32_t {  // x * y * (2^15)^s
    return x && y ? t.exp[t.log[x] + t.log[y] + 3 * s] : 0;
  };
  auto mul32 = [&](uint32_t x, uint32_t y) {
    const uint32_t x0 = x & 0xFFFF, x1 = x >> 16, y0 = y & 0xFFFF, y1 = y >> 16;
    const uint32_t low = mul16(x0, y0, 0), mid = mul16(x0 ^ x1, y0 ^ y1, 0);
    return (mid ^ low) << 16 | (low ^ mul16(x1, y1, 1));
  };
  // x * y * 2^31, 2^31 being 2^16 * 2^15: mul32 times 2^16, then each half times 2^15.
  auto mul32_half = [&](uint32_t x, uint32_t y) {
    const uint32_t x0 = x & 0xFFFF, x1 = x >> 16, y0 = y & 0xFFFF, y1 = y >> 16;
    const uint32_t xm = x0 ^ x1, ym = y0 ^ y1;
    return (mul16(xm, ym, 1) ^ mul16(x1, y1, 2)) << 16 | (mul16(xm, ym, 2) ^ mul16(x0, y0, 2));
  };
  const uint32_t a0 = a, a1 = a >> 32, b0 = b, b1 = b >> 32;
  const uint64_t low = mul32(a0, b0), mid = mul32(a0 ^ a1, b0 ^ b1);
  return (mid ^ low) << 32 | (low ^ mul32_half(a1, b1));
}
