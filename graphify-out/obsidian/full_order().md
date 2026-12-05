---
source_file: "tools/express_attrs.py"
type: "code"
community: "EXPRESS Attribute Tool"
location: "L97"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/EXPRESS_Attribute_Tool
---

# full_order()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[express_attrs.py]] · [tools/express_attrs.py:97](vscode://file/C:/Users/3agamawy/fieldgeom/tools/express_attrs.py:97)

```python
def full_order(entities, name, seen=None):
    """Attributes in exchange-file order: supertypes first, each once, then the entity's own."""
    seen = set() if seen is None else seen
    if name in seen or name not in entities:
        return []
    seen.add(name)
    ent = entities[name]
    out = []
    for s in ent.supertypes:
        out += full_order(entities, s, seen)
    out += [(name, a) for a, _, _ in ent.own]
    return out
```
<!-- context:end -->

## Connections
- [[Attributes in exchange-file order supertypes first, each once, then the…]] - `rationale_for` [EXTRACTED]
- [[cmd_check()]] - `calls` [EXTRACTED]
- [[describe()_2]] - `calls` [EXTRACTED]
- [[express_attrs.py]] - `contains` [EXTRACTED]
- [[full_order()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/EXPRESS_Attribute_Tool