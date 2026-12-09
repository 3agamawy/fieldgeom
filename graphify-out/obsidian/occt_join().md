---
source_file: "tools/race.py"
type: "code"
community: "Community 68"
location: "L98"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_68
---

# occt_join()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[race.py]] · [tools/race.py:98](vscode://file/C:/Users/3agamawy/fieldgeom/tools/race.py:98)

```python
def occt_join(kind, shapes):
    op = {"union": BRepAlgoAPI_Fuse, "difference": BRepAlgoAPI_Cut,
          "intersection": BRepAlgoAPI_Common}[kind]()
    first, rest = TopTools_ListOfShape(), TopTools_ListOfShape()
    first.Append(shapes[0])
    for s in shapes[1:]:
        rest.Append(s)
    op.SetArguments(first)
    op.SetTools(rest)
    op.SetRunParallel(True)
    op.Build()
    op.SimplifyResult()
    return op.Shape()
```
<!-- context:end -->

## Connections
- [[race.py]] - `contains` [EXTRACTED]
- [[run()_7]] - `indirect_call` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_68