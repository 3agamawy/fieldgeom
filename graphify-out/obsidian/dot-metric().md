---
source_file: "bench/harness.h"
type: "code"
community: "Harness JSON Output"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Harness_JSON_Output
---

# .metric()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::bench::Context::metric` · in [[harness.h]] · [bench/harness.h:34](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.h:34)

```cpp
  void metric(std::string_view name, double value, std::string_view unit);
```

Defined at [bench/harness.cpp:142](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.cpp:142):

```cpp
void Context::metric(std::string_view name, double value, std::string_view unit) {
  metrics_.push_back(Metric{std::string(name), value, std::string(unit)});
}
```
<!-- context:end -->

## Connections
- [[Context]] - `method` [EXTRACTED]
- [[harness.cpp]] - `contains` [EXTRACTED]
- [[string_view_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Harness_JSON_Output