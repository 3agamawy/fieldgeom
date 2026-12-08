---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 179"
location: "L797"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_179
---

# evaluate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:797](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:797)

```cpp
void evaluate(const Bricks& bricks, std::span<const Vec3> points, std::span<brick::Answer> out,
              unsigned threads) {
  const brick::Placed alone = brick::placed(bricks.view());
  evaluate(std::span(&alone, 1), points, out, threads);
}
```
<!-- context:end -->

## Connections
- [[Answer]] - `references` [EXTRACTED]
- [[Bricks]] - `references` [EXTRACTED]
- [[Placed_5]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[evaluate()]] - `calls` [EXTRACTED]
- [[span_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_179