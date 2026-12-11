---
source_file: "bench/harness.h"
type: "code"
community: "Community 310"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_310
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
- [[function_6]] - `references` [EXTRACTED]
- [[harness.cpp]] - `contains` [EXTRACTED]
- [[main()_10]] - `calls` [INFERRED]
- [[string_83]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_310