---
source_file: "src/brep/bricks_score.cpp"
type: "code"
community: "Community 29"
location: "L161"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_29
---

# settle()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_score.cpp]] · [src/brep/bricks_score.cpp:161](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_score.cpp:161)

```cpp
std::size_t settle(const FaceSet& set, std::span<const Ball> body, std::span<const Pose> poses,
                   float tolerance, std::span<Score> runs, std::span<const Open> open,
                   unsigned threads) {
  const Stand alone{&set, Frame3{}};
  return settle(std::span(&alone, 1), body, poses, tolerance, runs, open, threads);
}
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[FaceSet_12]] - `references` [EXTRACTED]
- [[Open]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[Stand]] - `references` [EXTRACTED]
- [[TEST()_17]] - `calls` [INFERRED]
- [[ask()_2]] - `calls` [EXTRACTED]
- [[bricks_score.cpp]] - `contains` [EXTRACTED]
- [[merge()]] - `calls` [INFERRED]
- [[on_threads()]] - `calls` [EXTRACTED]
- [[score()]] - `references` [EXTRACTED]
- [[settle()_1]] - `calls` [EXTRACTED]
- [[simulate()]] - `calls` [INFERRED]
- [[size_t_25]] - `references` [EXTRACTED]
- [[span_20]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_29