---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L1250"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Expected_Geometry_Data
---

# truncate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1250](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1250)

```python
    def truncate(w, text):
        lines = text.split('\n')
        keep = w.head.count('\n') + (len(w.items) * 3) // 5
        cut = '\n'.join(lines[:keep]) + '\n' + lines[keep][:len(lines[keep]) // 2]
        truncate.line = keep + 1
        return cut, 0
```
<!-- context:end -->

## Connections
- [[write_parts()_1]] - `indirect_call` [INFERRED]

#graphify/code #graphify/INFERRED #community/Expected_Geometry_Data