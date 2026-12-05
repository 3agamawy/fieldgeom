---
source_file: "bench/harness.cpp"
type: "code"
community: "Benchmark Harness API"
location: "L91"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# ParseOutcome

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[harness.cpp]] · [bench/harness.cpp:91](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.cpp:91)

```cpp
struct ParseOutcome {
  Options options;
  std::string error;
  bool help = false;
};
```
<!-- context:end -->

## Connections
- [[Options]] - `references` [EXTRACTED]
- [[error]] - `defines` [EXTRACTED]
- [[harness.cpp]] - `contains` [EXTRACTED]
- [[help]] - `defines` [EXTRACTED]
- [[options_1]] - `defines` [EXTRACTED]
- [[parse_arguments()]] - `references` [EXTRACTED]
- [[string_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API