---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 313"
location: "L437"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_313
---

# .memory()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:437](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:437)

```cpp
  void memory(const char* when) const {
    const api::MemoryUse m = engine->memory();
    std::printf("  GPU memory %s: %.1f MB of %.1f MB allowed (%s)\n", when, megabytes(m.used),
                megabytes(m.allowed), m.from.c_str());
  }
```
<!-- context:end -->

## Connections
- [[Bench]] - `method` [EXTRACTED]
- [[megabytes()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_313