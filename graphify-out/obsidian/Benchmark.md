---
source_file: "bench/harness.h"
type: "code"
community: "Benchmark Harness API"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# Benchmark

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::bench::Benchmark` · in [[harness.h]] · [bench/harness.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.h:48)

```cpp
struct Benchmark {
  std::string name;
  std::function<void(Context&)> body;
};
```
<!-- context:end -->

## Connections
- [[dot-all()]] - `references` [EXTRACTED]
- [[Registry]] - `references` [EXTRACTED]
- [[body]] - `defines` [EXTRACTED]
- [[function]] - `references` [EXTRACTED]
- [[harness.h]] - `contains` [EXTRACTED]
- [[is_selected()]] - `references` [EXTRACTED]
- [[name_1]] - `defines` [EXTRACTED]
- [[string_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API