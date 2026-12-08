---
source_file: "tests/cli_test.cpp"
type: "code"
community: "B-rep Topology Types"
location: "L538"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# number_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:538](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:538)

```cpp
template <typename T>
T number_at(const std::vector<unsigned char>& bytes, std::size_t index) {
  T out{};
  std::memcpy(&out, bytes.data() + index * sizeof(T), sizeof(T));  // tests run on x86-64
  return out;
}
```
<!-- context:end -->

## Connections
- [[TEST()_5]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[size_t_10]] - `references` [EXTRACTED]
- [[vector_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types