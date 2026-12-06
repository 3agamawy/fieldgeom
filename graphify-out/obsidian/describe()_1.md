---
source_file: "tools/express_attrs.py"
type: "code"
community: "Fixture Shell Emission"
location: "L111"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# describe()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[express_attrs.py]] · [tools/express_attrs.py:111](vscode://file/C:/Users/3agamawy/fieldgeom/tools/express_attrs.py:111)

```python
def describe(entities, name):
    ent = entities.get(name)
    if ent is None:
        return None
    return {
        'supertypes': list(ent.supertypes),
        'own': [a + ('?' if opt else '') for a, opt, _ in ent.own],
        'types': [t for _, _, t in ent.own],
        'full': [a for _, a in full_order(entities, name)],
        'derived': sorted(set(ent.derived)),
    }
```
<!-- context:end -->

## Connections
- [[cmd_show()]] - `calls` [EXTRACTED]
- [[express_attrs.py]] - `contains` [EXTRACTED]
- [[full_order()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission