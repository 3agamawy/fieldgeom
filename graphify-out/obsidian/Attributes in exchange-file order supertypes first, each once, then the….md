---
source_file: "tools/express_attrs.py"
type: "rationale"
community: "Fixture Shell Emission"
location: "L98"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# Attributes in exchange-file order: supertypes first, each once, then the…

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[express_attrs.py|tools/express_attrs.py]] · [tools/express_attrs.py:98-108](vscode://file/C:/Users/3agamawy/fieldgeom/tools/express_attrs.py:98)

```python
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
- [[full_order()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Fixture_Shell_Emission