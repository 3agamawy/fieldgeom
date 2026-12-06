---
source_file: "tests/core_test.cpp"
type: "code"
community: "Core Unit Tests"
location: "L331"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Core_Unit_Tests
---

# bytes_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[core_test.cpp]] · [tests/core_test.cpp:331](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:331)

```cpp
// The content hash that names a blob kept outside the graph. The expected values are the
// examples of the standard (FIPS 180-4) and digests made with Python's hashlib.
std::span<const std::uint8_t> bytes_of(const std::string& s) {
  return {reinterpret_cast<const std::uint8_t*>(s.data()), s.size()};
}
```
<!-- context:end -->

## Connections
- [[TEST()_13]] - `calls` [EXTRACTED]
- [[core_test.cpp]] - `contains` [EXTRACTED]
- [[span_6]] - `references` [EXTRACTED]
- [[string_26]] - `references` [EXTRACTED]
- [[uint8_t_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Core_Unit_Tests