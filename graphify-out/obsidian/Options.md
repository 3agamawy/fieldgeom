---
source_file: "bench/harness.h"
type: "code"
community: "Benchmark Harness API"
location: "L72"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# Options

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::bench::Options` · in [[harness.h]] · [bench/harness.h:72](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.h:72)

```cpp
struct Options {
  std::string out_path;  // empty: write the document to standard output
  std::string filter;    // run benchmarks whose name contains this; empty: all
  std::string commit;    // recorded in the document
  int repetitions = 3;
  bool list = false;
};
```
<!-- context:end -->

## Connections
- [[ParseOutcome]] - `references` [EXTRACTED]
- [[commit]] - `defines` [EXTRACTED]
- [[filter]] - `defines` [EXTRACTED]
- [[harness.h]] - `contains` [EXTRACTED]
- [[is_selected()]] - `references` [EXTRACTED]
- [[list]] - `defines` [EXTRACTED]
- [[out_path]] - `defines` [EXTRACTED]
- [[repetitions]] - `defines` [EXTRACTED]
- [[run_benchmarks()]] - `references` [EXTRACTED]
- [[string_1]] - `references` [EXTRACTED]
- [[to_json()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API