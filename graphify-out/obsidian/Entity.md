---
source_file: "tools/express_attrs.py"
type: "code"
community: "Fixture Shell Emission"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# Entity

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[express_attrs.py]] · [tools/express_attrs.py:55](vscode://file/C:/Users/3agamawy/fieldgeom/tools/express_attrs.py:55)

```python
class Entity:
    def __init__(self, name):
        self.name = name
        self.supertypes = []
        self.own = []        # (attribute name, optional flag, type text)
        self.derived = []    # (supertype, attribute) redeclared as derived: written as "*"
```
<!-- context:end -->

## Connections
- [[dot-__init__()_2]] - `method` [EXTRACTED]
- [[express_attrs.py]] - `contains` [EXTRACTED]
- [[parse_schema()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission