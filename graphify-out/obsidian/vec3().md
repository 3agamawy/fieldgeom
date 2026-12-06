---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Model Dump Functions"
location: "L1031"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Model_Dump_Functions
---

# vec3()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1031](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1031)

```python
def vec3(v):
    return '{%s, %s, %s}' % tuple(hx(c) for c in v)
```
<!-- context:end -->

## Connections
- [[dump_geo()]] - `calls` [EXTRACTED]
- [[dump_part()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[hx()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Model_Dump_Functions