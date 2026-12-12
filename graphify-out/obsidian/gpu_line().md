---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 398"
location: "L459"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_398
---

# gpu_line()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:459](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:459)

```cpp
void gpu_line(const char* path, const api::GpuUse& g) {
  if (g.used) {
    std::printf(
        "    %-9s GPU %s: %llu points asked, %llu left to the processor, %.1f MB of bricks\n", path,
        g.device.c_str(), static_cast<unsigned long long>(g.points),
        static_cast<unsigned long long>(g.left), megabytes(g.memory));
  } else {
    std::printf("    %-9s processor (%s)\n", path, g.why.empty() ? "no GPU asked" : g.why.c_str());
  }
}
```
<!-- context:end -->

## Connections
- [[GpuUse_6]] - `references` [EXTRACTED]
- [[megabytes()_2]] - `calls` [EXTRACTED]
- [[plate()_1]] - `calls` [EXTRACTED]
- [[spring()]] - `calls` [EXTRACTED]
- [[surface_paths.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_398