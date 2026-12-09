---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 196"
location: "L159"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_196
---

# .report()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:159](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:159)

```cpp
  // What was used since.
  void report(GpuUse& use) const {
    if (card == nullptr) return;
    use = card->use();
    use.preparing = before.points == 0 ? use.preparing : 0.0;
    use.points -= before.points;
    use.left -= before.left;
    use.left_by -= before.left_by;
    use.asking -= before.asking;
  }
```
<!-- context:end -->

## Connections
- [[Chosen]] - `method` [EXTRACTED]
- [[GpuUse_5]] - `references` [EXTRACTED]
- [[use_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_196