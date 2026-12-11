---
source_file: "tests/surface_golden_test.cpp"
type: "code"
community: "Community 196"
location: "L20"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_196
---

# Hasher

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_golden_test.cpp]] · [tests/surface_golden_test.cpp:20](vscode://file/C:/Users/3agamawy/fieldgeom/tests/surface_golden_test.cpp:20)

```cpp
class Hasher {
 public:
  template <typename T>
  void put(const T& v) {
    std::uint8_t bytes[sizeof(T)];
    std::memcpy(bytes, &v, sizeof(T));
    sha_.update(bytes);
  }
  void put(const fg::Vec3& v) {
    put(v.x);
    put(v.y);
    put(v.z);
  }
  std::string hex() { return fg::to_hex(sha_.finish()); }

 private:
  fg::Sha256 sha_;
};
```
<!-- context:end -->

## Connections
- [[dot-hex()]] - `method` [EXTRACTED]
- [[dot-put()]] - `method` [EXTRACTED]
- [[Sha256]] - `references` [EXTRACTED]
- [[put_face()]] - `references` [EXTRACTED]
- [[sha_]] - `defines` [EXTRACTED]
- [[surface_golden_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_196