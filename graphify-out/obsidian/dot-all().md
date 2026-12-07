---
source_file: "bench/harness.h"
type: "code"
community: "Community 140"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_140
---

# .all()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::bench::Registry::all` · in [[harness.h]] · [bench/harness.h:56](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.h:56)

```cpp
  const std::vector<Benchmark>& all() const { return benchmarks_; }
```
<!-- context:end -->

## Connections
- [[Benchmark]] - `references` [EXTRACTED]
- [[Registry]] - `method` [EXTRACTED]
- [[run()_1]] - `calls` [INFERRED]
- [[run_benchmarks()]] - `calls` [INFERRED]
- [[vector_68]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_140