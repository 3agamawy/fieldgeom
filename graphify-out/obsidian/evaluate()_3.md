---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 217"
location: "L993"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_217
---

# evaluate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:993](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:993)

```cpp
void evaluate(const Bricks& bricks, std::span<const Vec3> points, std::span<brick::Answer> out,
              unsigned threads) {
  const brick::Placed alone = brick::placed(bricks.view());
  evaluate(std::span(&alone, 1), points, out, threads);
}
```
<!-- context:end -->

## Connections
- [[Answer_4]] - `references` [EXTRACTED]
- [[Bricks]] - `references` [EXTRACTED]
- [[Placed_4]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[evaluate()_3]] - `calls` [EXTRACTED]
- [[span_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_217