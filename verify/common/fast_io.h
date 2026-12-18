#pragma once

// Fast stdin/stdout for the verify files; not part of the library.
//
//   FastInput in;    // maps stdin, or reads the whole of it
//   FastOutput out;  // writes to stdout as its buffer fills, and when destroyed
//   in >> n >> s;
//   out << x << ' ' << "text" << '\n';
//
// Integers are of any integral type or __int128, signed or not.

#include <sys/mman.h>
#include <sys/stat.h>

#include <array>
#include <bit>
#include <concepts>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <string_view>
#include <type_traits>

static_assert(std::endian::native == std::endian::little);

namespace fast_io {

// std::integral leaves out __int128 when GNU extensions are off.
template <class T>
concept Integer =
    std::integral<T> || std::same_as<T, __int128> || std::same_as<T, unsigned __int128>;
template <class T>
using Unsigned = std::conditional_t<(sizeof(T) > 8), unsigned __int128, uint64_t>;

}  // namespace fast_io

class FastInput {
public:
  FastInput() {
    // A regular file, as on the judge, is mapped rather than copied into fresh memory, which costs
    // more there than parsing it does. It is mapped over the start of zeros PADDING bytes longer,
    // where reads past its end stay, and with all its pages at once rather than a fault for each.
    struct stat st;
    if (fstat(0, &st) == 0 && S_ISREG(st.st_mode) && st.st_size > 0) {
      void* p = mmap(nullptr, st.st_size + PADDING, PROT_READ, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
      if (p != MAP_FAILED &&
          mmap(p, st.st_size, PROT_READ, MAP_PRIVATE | MAP_FIXED | POPULATE, 0, 0) != MAP_FAILED) {
        pos = static_cast<char*>(p);
        return;
      }
    }
    size_t size = 0, capacity = 1 << 16;
    data = static_cast<char*>(std::malloc(capacity));
    while (true) {
      const size_t want = capacity - PADDING - size;
      const size_t got = std::fread(data + size, 1, want, stdin);
      size += got;
      if (got < want) break;
      capacity *= 2;
      data = static_cast<char*>(std::realloc(data, capacity));
    }
    // Zeros after the input: an 8-byte read never leaves the buffer, and '\0'
    // stops every scan.
    std::memset(data + size, 0, PADDING);
    pos = data;
  }
  FastInput(const FastInput&) = delete;
  FastInput& operator=(const FastInput&) = delete;
  ~FastInput() { std::free(data); }

  template <fast_io::Integer T>
  FastInput& operator>>(T& x) {
    Skip();
    const bool negative = *pos == '-';
    pos += negative;
    fast_io::Unsigned<T> value = 0;
    while (true) {
      uint64_t chunk;
      std::memcpy(&chunk, pos, 8);
      chunk -= 0x3030303030303030;
      // The top bit of a byte ends up set exactly where the character is not
      // a digit; bytes after the first such one do not matter.
      const uint64_t stop = (chunk | (chunk + 0x7676767676767676)) & 0x8080808080808080;
      if (stop == 0) {
        value = value * 100000000 + Parse8(chunk);
        pos += 8;
        continue;
      }
      const int digits = std::countr_zero(stop) / 8;
      if (digits > 0) value = value * POW10[digits] + Parse8(chunk << (64 - 8 * digits));
      pos += digits;
      break;
    }
    x = negative ? T(-value) : T(value);
    return *this;
  }

  FastInput& operator>>(char& c) {
    Skip();
    c = *pos++;
    return *this;
  }

  FastInput& operator>>(std::string& s) {
    Skip();
    const char* start = pos;
    while (static_cast<unsigned char>(*pos) > ' ') pos++;
    s.assign(start, pos - start);
    return *this;
  }

private:
  static constexpr size_t PADDING = 16;
  static constexpr uint64_t POW10[8] = {1, 10, 100, 1000, 10000, 100000, 1000000, 10000000};
#ifdef MAP_POPULATE
  static constexpr int POPULATE = MAP_POPULATE;
#else
  static constexpr int POPULATE = 0;  // macOS
#endif

  char* data = nullptr;  // read, not mapped
  char* pos;

  void Skip() {
    while (*pos != '\0' && static_cast<unsigned char>(*pos) <= ' ') pos++;
  }

  // The value of eight digits (0-9, not ASCII), the first in the lowest byte.
  static uint64_t Parse8(uint64_t chunk) {
    chunk = chunk * 10 + (chunk >> 8);  // pairs in bytes 0, 2, 4, 6
    chunk = (chunk & 0x00FF00FF00FF00FF) * 100 + ((chunk >> 16) & 0x00FF00FF00FF00FF);
    chunk = (chunk & 0x0000FFFF0000FFFF) * 10000 + ((chunk >> 32) & 0x0000FFFF0000FFFF);
    return chunk & 0xFFFFFFFF;
  }
};

class FastOutput {
public:
  FastOutput() = default;
  FastOutput(const FastOutput&) = delete;
  FastOutput& operator=(const FastOutput&) = delete;
  ~FastOutput() { Flush(); }

  // bool is handled here rather than by an overload of its own, which a string
  // literal would convert to ahead of std::string_view.
  template <fast_io::Integer T>
  FastOutput& operator<<(T x) {
    Reserve(40);
    if constexpr (std::same_as<T, bool>) {
      *pos++ = x ? '1' : '0';
    } else {
      fast_io::Unsigned<T> value = x;
      if constexpr (T(-1) < T(0)) {
        if (x < 0) {
          *pos++ = '-';
          value = -value;
        }
      }
      WriteUnsigned(value);
    }
    return *this;
  }

  FastOutput& operator<<(char c) {
    Reserve(1);
    *pos++ = c;
    return *this;
  }

  FastOutput& operator<<(std::string_view s) {
    if (s.size() > CAPACITY) {
      Flush();
      std::fwrite(s.data(), 1, s.size(), stdout);
      return *this;
    }
    Reserve(s.size());
    std::memcpy(pos, s.data(), s.size());
    pos += s.size();
    return *this;
  }

private:
  static constexpr size_t CAPACITY = 1 << 16;
  static constexpr auto PAIRS = [] {
    std::array<char, 200> pairs{};
    for (int i = 0; i < 100; i++) {
      pairs[2 * i] = char('0' + i / 10);
      pairs[2 * i + 1] = char('0' + i % 10);
    }
    return pairs;
  }();

  char buffer[CAPACITY];
  char* pos = buffer;

  void Flush() {
    std::fwrite(buffer, 1, pos - buffer, stdout);
    pos = buffer;
  }

  void Reserve(size_t n) {
    if (size_t(buffer + CAPACITY - pos) < n) Flush();
  }

  void WriteUnsigned(uint64_t value) {
    constexpr uint64_t E8 = 100000000;
    if (value < E8) {
      WriteHead(value);
    } else if (value < E8 * E8) {
      WriteHead(value / E8);
      Write8(value % E8);
    } else {
      WriteHead(value / (E8 * E8));
      Write8(value / E8 % E8);
      Write8(value % E8);
    }
  }

  void WriteUnsigned(unsigned __int128 value) {
    constexpr uint64_t E8 = 100000000;
    if (value >> 64 == 0) return WriteUnsigned(uint64_t(value));
    WriteUnsigned(value / (E8 * E8));
    const uint64_t low = value % (E8 * E8);
    Write8(low / E8);
    Write8(low % E8);
  }

  // Up to eight digits, without leading zeros.
  void WriteHead(uint32_t n) {
    char digits[8];
    char* start = digits + 8;
    while (n >= 100) {
      start -= 2;
      std::memcpy(start, &PAIRS[n % 100 * 2], 2);
      n /= 100;
    }
    if (n >= 10) {
      start -= 2;
      std::memcpy(start, &PAIRS[n * 2], 2);
    } else {
      *--start = char('0' + n);
    }
    std::memcpy(pos, start, digits + 8 - start);
    pos += digits + 8 - start;
  }

  // Exactly eight digits, with leading zeros.
  void Write8(uint32_t n) {
    const uint32_t high = n / 10000, low = n % 10000;
    std::memcpy(pos, &PAIRS[high / 100 * 2], 2);
    std::memcpy(pos + 2, &PAIRS[high % 100 * 2], 2);
    std::memcpy(pos + 4, &PAIRS[low / 100 * 2], 2);
    std::memcpy(pos + 6, &PAIRS[low % 100 * 2], 2);
    pos += 8;
  }
};
