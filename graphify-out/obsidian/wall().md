---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 307"
location: "L746"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_307
---

# wall()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:746](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:746)

```python
    def wall(surf, material, below, above):
        """One face between two rings, with a seam."""
        (e0, v0), (e1, v1) = below, above
        seam = s.seg(v0, v1)
        if material:
            s.f(surf, True, [[(e0, True), (seam, True), (e1, False), (seam, False)]])
        else:
            s.f(surf, False, [[(seam, True), (e1, True), (seam, False), (e0, False)]])
```
<!-- context:end -->

## Connections
- [[plate_features_solid()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_307