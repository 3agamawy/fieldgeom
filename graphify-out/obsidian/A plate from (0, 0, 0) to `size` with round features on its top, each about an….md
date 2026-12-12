---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Community 307"
location: "L725"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_307
---

# A plate from (0, 0, 0) to `size` with round features on its top, each about an…

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:725-740](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:725)

```python
    """A plate from (0, 0, 0) to `size` with round features on its top, each about an axis along z.
    What each feature is, is known here, which is what the recogniser of round features is tested
    against (docs/specs/PHASE_1_5.md, #23). A feature is a tuple:
      ('hole', x, y, r)                 a hole through the plate, its wall one face with a seam
      ('hole2', x, y, r)                the same with its wall in two halves
      ('blind', x, y, r, depth)         a hole with a flat floor
      ('csk', x, y, r, r_top)           a through hole with a countersink of 90 degrees
      ('cbore', x, y, r, r_big, depth)  a through hole with a counterbore
      ('drill', x, y, r, depth, tip)    a hole that ends in a cone with its apex `tip` deeper
      ('boss', x, y, r, h)              a round boss standing on the top
      ('pin2', x, y, r, h)              the same with its wall in two halves
    Its genus is the number of features that go through."""
    lo, (length, width, t) = (0.0, 0.0, 0.0), size
    s = box_solid(name, lo, size)
    bottom, top = 4, 5  # box_solid makes its faces in this order: -x, +x, -y, +y, -z, +z
    cuts, adds = [], []
```
<!-- context:end -->

## Connections
- [[plate_features_solid()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_307