---
source_file: "tools/race.py"
type: "code"
community: "Community 68"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_68
---

# walk()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[race.py]] · [tools/race.py:63](vscode://file/C:/Users/3agamawy/fieldgeom/tools/race.py:63)

```python
def walk(doc, make, join):
    """The same pieces and the same cuts as in the design's formula."""
    params = {p["id"]: p["value"] for p in doc.get("params", [])}
    nodes = {n["id"]: n for n in doc["nodes"]}

    def build(i):
        n = nodes[i]
        a = [params[x["param"]] if isinstance(x, dict) else x for x in n.get("args", [])]
        shapes = [build(j) for j in n.get("inputs", [])]
        if n["kind"] in ("union", "difference", "intersection"):
            return join(n["kind"], shapes)
        return make(n["kind"], a, shapes)
    return build(doc["root"])
```
<!-- context:end -->

## Connections
- [[The same pieces and the same cuts as in the design's formula.]] - `rationale_for` [EXTRACTED]
- [[build()_2]] - `contains` [EXTRACTED]
- [[prep()]] - `calls` [EXTRACTED]
- [[race.py]] - `contains` [EXTRACTED]
- [[run()_6]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_68