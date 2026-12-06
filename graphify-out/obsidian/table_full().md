---
source_file: "tools/express_attrs.py"
type: "code"
community: "Fixture Shell Emission"
location: "L194"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# table_full()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[express_attrs.py]] · [tools/express_attrs.py:194](vscode://file/C:/Users/3agamawy/fieldgeom/tools/express_attrs.py:194)

```python
        def table_full(n, seen):
            if n in seen or n not in table:
                return []
            seen.add(n)
            out = []
            for s in table[n][0]:
                out += table_full(s, seen)
            return out + table[n][1]
```
<!-- context:end -->

## Connections
- [[cmd_check()]] - `contains` [EXTRACTED]
- [[table_full()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission