---
source_file: "bench/harness.h"
type: "code"
community: "Community 270"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_270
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
- [[dot-all()_2]] - `references` [EXTRACTED]
- [[Registry]] - `references` [EXTRACTED]
- [[body_3]] - `defines` [EXTRACTED]
- [[function_5]] - `references` [EXTRACTED]
- [[harness.h]] - `contains` [EXTRACTED]
- [[is_selected()]] - `references` [EXTRACTED]
- [[name_24]] - `defines` [EXTRACTED]
- [[string_56]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_270