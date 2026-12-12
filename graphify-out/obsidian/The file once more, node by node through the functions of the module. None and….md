---
source_file: "python/test_shapes.py"
type: "rationale"
community: "Community 109"
location: "L58"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_109
---

# The file once more, node by node through the functions of the module. None and…

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[test_shapes.py|python/test_shapes.py]] · [python/test_shapes.py:58-81](vscode://file/C:/Users/3agamawy/fieldgeom/python/test_shapes.py:58)

```python
    """The file once more, node by node through the functions of the module. None and a reason
    when this part of step #20 cannot write it yet."""
    doc = json.loads(text, parse_int=whole)
    if "features" in doc or "datums" in doc:
        return None, "feature records"
    if "next_ids" in doc:
        return None, "ids that were given out and removed"
    d = shapes.Design()
    params, made = {}, {}
    for at, p in enumerate(doc.get("params", []), start=1):
        if p["id"] != at:
            return None, "ids with gaps"
        params[at] = d.param(p.get("name", ""), p["value"])
    for at, n in enumerate(doc["nodes"], start=1):
        if n["id"] != at:
            return None, "ids with gaps"
        if n.get("resources"):
            return None, "an imported solid"
        if any(i not in made for i in n.get("inputs", [])):
            return None, "an input that comes later in the file"
        numbers = [params[a["param"]] if isinstance(a, dict) else a for a in n.get("args", [])]
        made[at] = d.node(n["kind"], [made[i] for i in n.get("inputs", [])], numbers,
                          n.get("name", ""), n.get("suppressed", False))
    return text_of(d, made[doc["root"]]), ""
```
<!-- context:end -->

## Connections
- [[rebuilt()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_109