---
source_file: "bench/harness.h"
type: "code"
community: "Community 303"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_303
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::bench::Registry::add` · in [[harness.h]] · [bench/harness.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.h:55)

```cpp
  void add(std::string name, std::function<void(Context&)> body);
```

Defined at [bench/harness.cpp:152](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.cpp:152):

```cpp
void Registry::add(std::string name, std::function<void(Context&)> body) {
  benchmarks_.push_back(Benchmark{std::move(name), std::move(body)});
}
```
<!-- context:end -->

## Connections
- [[Registry]] - `method` [EXTRACTED]
- [[function_8]] - `references` [EXTRACTED]
- [[harness.cpp]] - `contains` [EXTRACTED]
- [[main()_9]] - `calls` [INFERRED]
- [[string_66]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_303