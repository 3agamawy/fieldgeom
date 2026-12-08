---
source_file: "src/brep/bricks_score.cpp"
type: "code"
community: "Community 29"
location: "L122"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_29
---

# score()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_score.cpp]] · [src/brep/bricks_score.cpp:122](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_score.cpp:122)

```cpp
void score(const Bricks& bricks, std::span<const Ball> body, const Poses& poses, float tolerance,
           std::span<Score> runs, std::vector<Open>& open, unsigned threads) {
  const brick::Placed alone = brick::placed(bricks.view());
  score(std::span(&alone, 1), body, poses, tolerance, runs, open, threads);
}
```
<!-- context:end -->

## Connections
- [[dot-merge()]] - `calls` [INFERRED]
- [[Ball]] - `references` [EXTRACTED]
- [[Bricks]] - `references` [EXTRACTED]
- [[Go]] - `references` [EXTRACTED]
- [[Open]] - `references` [EXTRACTED]
- [[Placed_6]] - `references` [EXTRACTED]
- [[Poses_2]] - `references` [EXTRACTED]
- [[View_8]] - `references` [EXTRACTED]
- [[add_pose()]] - `calls` [INFERRED]
- [[bricks_score.cpp]] - `contains` [EXTRACTED]
- [[full_score()]] - `calls` [INFERRED]
- [[is_open()]] - `calls` [INFERRED]
- [[on_threads()]] - `calls` [EXTRACTED]
- [[score()]] - `calls` [EXTRACTED]
- [[settle()_1]] - `references` [EXTRACTED]
- [[span_21]] - `references` [EXTRACTED]
- [[vector_67]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_29