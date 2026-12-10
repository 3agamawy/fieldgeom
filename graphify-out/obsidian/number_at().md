---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 289"
location: "L561"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_289
---

# number_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:561](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:561)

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
- [[TEST()_6]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[size_t_34]] - `references` [EXTRACTED]
- [[vector_67]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_289