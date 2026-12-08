---
source_file: "src/core/own_frame.cpp"
type: "code"
community: "Community 154"
location: "L111"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_154
---

# fingerprint_code()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[own_frame.cpp]] · [src/core/own_frame.cpp:111](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/own_frame.cpp:111)

```cpp
std::string fingerprint_code(std::string prefix, std::span<const std::int64_t> numbers) {
  Sha256 hash;
  for (const std::int64_t v : numbers) {
    std::array<std::uint8_t, 8> bytes{};
    for (std::size_t i = 0; i < 8; ++i) {
      bytes[i] = static_cast<std::uint8_t>(static_cast<std::uint64_t>(v) >> (8 * i));
    }
    hash.update(bytes);
  }
  const std::string hex = to_hex(hash.finish());
  for (std::size_t i = 0; i < 32; i += 8) prefix += "-" + hex.substr(i, 8);
  return prefix;
}
```
<!-- context:end -->

## Connections
- [[Sha256]] - `references` [INFERRED]
- [[code_of()_1]] - `calls` [INFERRED]
- [[fingerprint()_1]] - `calls` [INFERRED]
- [[int64_t_1]] - `references` [EXTRACTED]
- [[own_frame.cpp]] - `contains` [EXTRACTED]
- [[span_11]] - `references` [EXTRACTED]
- [[string_17]] - `references` [EXTRACTED]
- [[to_hex()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_154