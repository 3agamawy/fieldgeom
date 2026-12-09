---
source_file: "tools/race.py"
type: "code"
community: "Community 68"
location: "L68"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_68
---

# build()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[race.py]] · [tools/race.py:68](vscode://file/C:/Users/3agamawy/fieldgeom/tools/race.py:68)

```python
    def build(i):
        n = nodes[i]
        a = [params[x["param"]] if isinstance(x, dict) else x for x in n.get("args", [])]
        shapes = [build(j) for j in n.get("inputs", [])]
        if n["kind"] in ("union", "difference", "intersection"):
            return join(n["kind"], shapes)
        return make(n["kind"], a, shapes)
```
<!-- context:end -->

## Connections
- [[build()_1]] - `calls` [EXTRACTED]
- [[walk()_1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_68