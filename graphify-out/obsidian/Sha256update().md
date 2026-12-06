---
source_file: "src/core/sha256.cpp"
type: "code"
community: "Web Stack Licences"
location: "L66"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# Sha256::update()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Sha256::update` · in [[sha256.cpp]] · [src/core/sha256.cpp:66](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/sha256.cpp:66)

```cpp
void Sha256::update(std::span<const std::uint8_t> bytes) {
  bytes_ += bytes.size();
  std::size_t at = 0;
  if (filled_ != 0) {
    const std::size_t take = std::min(bytes.size(), buffer_.size() - filled_);
    std::copy_n(bytes.data(), take, buffer_.data() + filled_);
    filled_ += take;
    at = take;
    if (filled_ < buffer_.size()) {
      return;
    }
    block(buffer_.data());
    filled_ = 0;
  }
  for (; at + 64 <= bytes.size(); at += 64) {
    block(bytes.data() + at);
  }
  filled_ = bytes.size() - at;
  std::copy_n(bytes.data() + at, filled_, buffer_.data());
}
```
<!-- context:end -->

## Connections
- [[dot-block()]] - `calls` [EXTRACTED]
- [[Sha256]] - `method` [EXTRACTED]
- [[sha256.cpp]] - `contains` [EXTRACTED]
- [[span_12]] - `references` [EXTRACTED]
- [[uint8_t_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Web_Stack_Licences