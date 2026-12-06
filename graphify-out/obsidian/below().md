---
source_file: "tests/reader_fuzz_test.cpp"
type: "code"
community: "Expected Edge Data"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Edge_Data
---

# below()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_fuzz_test.cpp]] · [tests/reader_fuzz_test.cpp:36](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_fuzz_test.cpp:36)

```cpp
// Only raw outputs of the generator are used, so that both compilers corrupt the same way.
std::size_t below(std::mt19937_64& rng, std::size_t n) { return n == 0 ? 0 : rng() % n; }
```
<!-- context:end -->

## Connections
- [[corrupt()]] - `calls` [EXTRACTED]
- [[mt19937_64_1]] - `references` [EXTRACTED]
- [[reader_fuzz_test.cpp]] - `contains` [EXTRACTED]
- [[size_t_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Edge_Data