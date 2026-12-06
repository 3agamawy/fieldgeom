---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L1380"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Expected_Geometry_Data
---

# unknown()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1380](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1380)

```python
    def unknown(w, shape):
        w.add("FLUX_CAPACITOR('x',#%d)" % shape.solids[0][0])
        inside = w.add("QUANTUM_FOAM_SOLID('y')")
        shape.extra_absr_items.append(inside)
        return inside
```
<!-- context:end -->

## Connections
- [[write_parts()_1]] - `indirect_call` [INFERRED]

#graphify/code #graphify/INFERRED #community/Expected_Geometry_Data