---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Model Dump Functions"
location: "L1035"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Model_Dump_Functions
---

# frame12()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1035](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1035)

```python
def frame12(f):
    return '{%s}' % ', '.join(hx(c) for part in f for c in part)
```
<!-- context:end -->

## Connections
- [[dot-file()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[hx()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Model_Dump_Functions