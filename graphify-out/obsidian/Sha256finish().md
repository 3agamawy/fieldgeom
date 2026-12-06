---
source_file: "src/core/sha256.cpp"
type: "code"
community: "Web Stack Licences"
location: "L87"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# Sha256::finish()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Sha256::finish` · in [[sha256.cpp]] · [src/core/sha256.cpp:87](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/sha256.cpp:87)

```cpp
Digest Sha256::finish() {
  // One bit, zeros up to 8 bytes short of a block, then the length in bits.
  const std::uint64_t bits = bytes_ * 8;
  buffer_[filled_++] = 0x80;
  if (filled_ > 56) {
    std::fill(buffer_.begin() + static_cast<std::ptrdiff_t>(filled_), buffer_.end(),
              std::uint8_t{0});
    block(buffer_.data());
    filled_ = 0;
  }
  std::fill(buffer_.begin() + static_cast<std::ptrdiff_t>(filled_), buffer_.begin() + 56,
            std::uint8_t{0});
  for (int i = 0; i < 8; ++i) {
    buffer_[56 + static_cast<std::size_t>(i)] = static_cast<std::uint8_t>(bits >> (56 - 8 * i));
  }
  block(buffer_.data());
  Digest out;
  for (std::size_t i = 0; i < 8; ++i) {
    out[4 * i] = static_cast<std::uint8_t>(state_[i] >> 24);
    out[4 * i + 1] = static_cast<std::uint8_t>(state_[i] >> 16);
    out[4 * i + 2] = static_cast<std::uint8_t>(state_[i] >> 8);
    out[4 * i + 3] = static_cast<std::uint8_t>(state_[i]);
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-block()]] - `calls` [EXTRACTED]
- [[Digest]] - `references` [EXTRACTED]
- [[Sha256]] - `method` [EXTRACTED]
- [[sha256.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Web_Stack_Licences