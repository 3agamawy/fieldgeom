---
source_file: "bench/harness.h"
type: "code"
community: "Community 140"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_140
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
- [[function_1]] - `references` [EXTRACTED]
- [[harness.h]] - `contains` [EXTRACTED]
- [[is_selected()]] - `references` [EXTRACTED]
- [[name_12]] - `defines` [EXTRACTED]
- [[string_62]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_140