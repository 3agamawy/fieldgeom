---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 307"
location: "L1789"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_307
---

# revolution()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1789](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1789)

```python
    def revolution(w, k):
        ln = w.add("LINE('',#%d,#%d)" % (w.point((6.0, 0.0, 0.0), k),
                                        w.add("VECTOR('',#%d,1.)" % w.direction(Z))))
        ax = w.add("AXIS1_PLACEMENT('',#%d,#%d)" % (w.point((0.0, 0.0, 0.0), k), w.direction(Z)))
        return w.add("SURFACE_OF_REVOLUTION('',#%d,#%d)" % (ln, ax)), 'revolution'
```
<!-- context:end -->

## Connections
- [[write_parts()]] - `indirect_call` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_307