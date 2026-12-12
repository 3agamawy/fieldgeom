---
source_file: "tests/core_test.cpp"
type: "code"
community: "Community 379"
location: "L347"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_379
---

# bytes_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[core_test.cpp]] · [tests/core_test.cpp:347](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:347)

```cpp
// The content hash that names a blob kept outside the graph. The expected values are the
// examples of the standard (FIPS 180-4) and digests made with Python's hashlib.
std::span<const std::uint8_t> bytes_of(const std::string& s) {
  return {reinterpret_cast<const std::uint8_t*>(s.data()), s.size()};
}
```
<!-- context:end -->

## Connections
- [[TEST()_47]] - `calls` [EXTRACTED]
- [[core_test.cpp]] - `contains` [EXTRACTED]
- [[span_36]] - `references` [EXTRACTED]
- [[string_101]] - `references` [EXTRACTED]
- [[uint8_t_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_379