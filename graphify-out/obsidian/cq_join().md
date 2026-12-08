---
source_file: "tools/race.py"
type: "code"
community: "Community 68"
location: "L131"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_68
---

# cq_join()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[race.py]] · [tools/race.py:131](vscode://file/C:/Users/3agamawy/fieldgeom/tools/race.py:131)

```python
def cq_join(kind, shapes):
    return getattr(shapes[0], {"union": "fuse", "difference": "cut",
                               "intersection": "intersect"}[kind])(*shapes[1:]).clean()
```
<!-- context:end -->

## Connections
- [[prep()]] - `indirect_call` [INFERRED]
- [[race.py]] - `contains` [EXTRACTED]
- [[run()_5]] - `indirect_call` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_68