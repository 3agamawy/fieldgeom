---
source_file: "bench/speed_check.cpp"
type: "code"
community: "Community 261"
location: "L349"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_261
---

# threads

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[speed_check.cpp]] · [bench/speed_check.cpp:349](vscode://file/C:/Users/3agamawy/fieldgeom/bench/speed_check.cpp:349)

```cpp
  std::size_t reference = 200'000;  // points that time the reference
  unsigned threads = std::max(1U, std::thread::hardware_concurrency());
```
<!-- context:end -->

## Connections
- [[Settings]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_261