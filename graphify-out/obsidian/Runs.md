---
source_file: "bench/speed_check.cpp"
type: "code"
community: "Community 162"
location: "L207"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_162
---

# Runs

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[speed_check.cpp]] · [bench/speed_check.cpp:207](vscode://file/C:/Users/3agamawy/fieldgeom/bench/speed_check.cpp:207)

```cpp
// Simulations: each run is a finishing pass over the part with a ball-nosed tool, seen from another
// side. At each place of a raster the tool comes down along its axis until it touches. The score
// tells whether the shank or the holder hits the part.
struct Runs {
  std::vector<brick::Ball> body;
  std::vector<brick::Pose> poses;
  std::vector<brick::Score> scores;
};
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[Score]] - `references` [EXTRACTED]
- [[body_2]] - `defines` [EXTRACTED]
- [[make_runs()]] - `references` [EXTRACTED]
- [[poses_1]] - `defines` [EXTRACTED]
- [[scores]] - `defines` [EXTRACTED]
- [[speed_check.cpp]] - `contains` [EXTRACTED]
- [[vector_35]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_162