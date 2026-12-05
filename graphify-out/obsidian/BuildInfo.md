---
source_file: "bench/harness.h"
type: "code"
community: "Benchmark Harness API"
location: "L80"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# BuildInfo

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::bench::BuildInfo` · in [[harness.h]] · [bench/harness.h:80](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.h:80)

```cpp
struct BuildInfo {
  std::string library_version;
  std::string compiler;
  std::string build_type;
};
```
<!-- context:end -->

## Connections
- [[build_type]] - `defines` [EXTRACTED]
- [[compiler]] - `defines` [EXTRACTED]
- [[harness.h]] - `contains` [EXTRACTED]
- [[library_version]] - `defines` [EXTRACTED]
- [[string_2]] - `references` [EXTRACTED]
- [[to_json()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API