---
source_file: "bench/harness.h"
type: "code"
community: "Benchmark Harness API"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# Registry

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::bench::Registry` · in [[harness.h]] · [bench/harness.h:53](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.h:53)

```cpp
class Registry {
 public:
  void add(std::string name, std::function<void(Context&)> body);
  const std::vector<Benchmark>& all() const { return benchmarks_; }

 private:
  std::vector<Benchmark> benchmarks_;
};
```
<!-- context:end -->

## Connections
- [[dot-add()_2]] - `method` [EXTRACTED]
- [[dot-all()]] - `method` [EXTRACTED]
- [[Benchmark]] - `references` [EXTRACTED]
- [[benchmarks_]] - `defines` [EXTRACTED]
- [[harness.h]] - `contains` [EXTRACTED]
- [[run()]] - `references` [EXTRACTED]
- [[run_benchmarks()]] - `references` [EXTRACTED]
- [[vector_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API