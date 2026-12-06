---
source_file: "tests/determinism_test.cpp"
type: "code"
community: "Community 169"
location: "L74"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_169
---

# put()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[determinism_test.cpp]] · [tests/determinism_test.cpp:74](vscode://file/C:/Users/3agamawy/fieldgeom/tests/determinism_test.cpp:74)

```cpp
// Numbers go into the digest byte by byte, lowest first, so that it does not depend on how the
// machine stores them.
void put(fg::Sha256& h, std::uint64_t v) {
  std::uint8_t bytes[8];
  for (int i = 0; i < 8; ++i) {
    bytes[i] = static_cast<std::uint8_t>(v >> (8 * i));
  }
  h.update(bytes);
}
```
<!-- context:end -->

## Connections
- [[PatchId]] - `references` [EXTRACTED]
- [[Sha256]] - `references` [EXTRACTED]
- [[Status_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[determinism_test.cpp]] - `contains` [EXTRACTED]
- [[digest_of()]] - `calls` [EXTRACTED]
- [[put()_1]] - `calls` [EXTRACTED]
- [[uint64_t_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_169