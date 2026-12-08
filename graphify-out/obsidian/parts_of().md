---
source_file: "tools/race.py"
type: "code"
community: "Community 68"
location: "L144"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_68
---

# parts_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[race.py]] · [tools/race.py:144](vscode://file/C:/Users/3agamawy/fieldgeom/tools/race.py:144)

```python
def parts_of(shape, kind):
    out, e = [], TopExp_Explorer(shape, kind)
    while e.More():
        out.append(e.Current())
        e.Next()
    return out
```
<!-- context:end -->

## Connections
- [[cq_ask()]] - `calls` [EXTRACTED]
- [[occt_ask()]] - `calls` [EXTRACTED]
- [[prep()]] - `calls` [EXTRACTED]
- [[race.py]] - `contains` [EXTRACTED]
- [[run()_5]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_68