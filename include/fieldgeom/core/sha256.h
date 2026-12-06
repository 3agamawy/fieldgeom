// SHA-256 (FIPS 180-4): the content hash that names a blob kept outside the graph, such as an
// imported solid, and later every stored output. Written from the public standard.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>

namespace fg {

using Digest = std::array<std::uint8_t, 32>;

class Sha256 {
 public:
  Sha256();
  // Bytes may arrive in pieces of any size.
  void update(std::span<const std::uint8_t> bytes);
  // The digest of everything given so far. The object is spent afterwards.
  Digest finish();

 private:
  void block(const std::uint8_t* p);
  std::array<std::uint32_t, 8> state_;
  std::array<std::uint8_t, 64> buffer_{};
  std::size_t filled_ = 0;
  std::uint64_t bytes_ = 0;
};

Digest sha256(std::span<const std::uint8_t> bytes);
// 64 lower-case hexadecimal digits.
std::string to_hex(const Digest& digest);

}  // namespace fg
