---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Fixture Shell Emission"
location: "L817"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# Writes one solid. Returns (its instance, what the tests expect of it).

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:817-826](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:817)

```python
    """Writes one solid. Returns (its instance, what the tests expect of it)."""
    k = u.len
    conv = lambda p: tuple(scaled(c, k) for c in p)
    xp = dict(vertices=[], curves=[], surfaces=[], edges=[], faces=[], shells=[])
    # How far the solid reaches: the box of its vertices and of its edge curves, sampled finely
    # (short of the true box by less than 3e-7 of the largest radius). None when a curve is
    # written as something else, whose shape this script does not know.
    inf = float('inf')
    box = None if any(g.written for g in s.curves) else [[inf] * 3, [-inf] * 3]
    xp['box'] = box
```
<!-- context:end -->

## Connections
- [[emit_solid()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Fixture_Shell_Emission