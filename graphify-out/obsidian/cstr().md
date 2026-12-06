---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Model Dump Functions"
location: "L1027"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Model_Dump_Functions
---

# cstr()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1027](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1027)

```python
def cstr(s):
    return '"' + s.replace('\\', '\\\\').replace('"', '\\"') + '"'
```
<!-- context:end -->

## Connections
- [[dot-file()]] - `calls` [EXTRACTED]
- [[dump_part()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Model_Dump_Functions