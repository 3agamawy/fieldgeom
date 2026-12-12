---
source_file: "tests/surface_golden_test.cpp"
type: "code"
community: "Community 196"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_196
---

# .put()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_golden_test.cpp]] · [tests/surface_golden_test.cpp:25](vscode://file/C:/Users/3agamawy/fieldgeom/tests/surface_golden_test.cpp:25)

```cpp
  template <typename T>
  void put(const T& v) {
    std::uint8_t bytes[sizeof(T)];
    std::memcpy(bytes, &v, sizeof(T));
    sha_.update(bytes);
  }
```
<!-- context:end -->

## Connections
- [[dot-put()]] - `calls` [EXTRACTED]
- [[Hasher]] - `method` [EXTRACTED]
- [[Sha256]] - `references` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_196