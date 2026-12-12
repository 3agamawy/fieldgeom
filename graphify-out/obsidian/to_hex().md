---
source_file: "src/core/sha256.cpp"
type: "code"
community: "Community 27"
location: "L119"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# to_hex()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[sha256.cpp]] · [src/core/sha256.cpp:119](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/sha256.cpp:119)

```cpp
std::string to_hex(const Digest& digest) {
  static constexpr char kDigits[] = "0123456789abcdef";
  std::string out;
  out.reserve(64);
  for (const std::uint8_t b : digest) {
    out.push_back(kDigits[b >> 4]);
    out.push_back(kDigits[b & 15]);
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-face_set()]] - `calls` [INFERRED]
- [[dot-sweep()]] - `calls` [INFERRED]
- [[Digest]] - `references` [EXTRACTED]
- [[fingerprint_code()]] - `calls` [INFERRED]
- [[sha256.cpp]] - `contains` [EXTRACTED]
- [[string_75]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_27