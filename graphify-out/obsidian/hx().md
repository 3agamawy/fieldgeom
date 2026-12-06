---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Model Dump Functions"
location: "L1023"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Model_Dump_Functions
---

# hx()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1023](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1023)

```python
# ---------------------------------------------------------------------------- expected values
def hx(v):
    return float(v).hex()
```
<!-- context:end -->

## Connections
- [[dump_geo()]] - `calls` [EXTRACTED]
- [[dump_part()]] - `calls` [EXTRACTED]
- [[frame12()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[vec3()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Model_Dump_Functions