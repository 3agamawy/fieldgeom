---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Shell Emission"
location: "L1044"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# cstr()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1044](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1044)

```python
def cstr(s):
    return '"' + s.replace('\\', '\\\\').replace('"', '\\"') + '"'
```
<!-- context:end -->

## Connections
- [[dot-file()]] - `calls` [EXTRACTED]
- [[dump_part()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission