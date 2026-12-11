---
source_file: "tools/check_shape_schema.py"
type: "code"
community: "Community 109"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# constant()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check_shape_schema.py]] · [tools/check_shape_schema.py:33](vscode://file/C:/Users/3agamawy/fieldgeom/tools/check_shape_schema.py:33)

```python
    def constant(name):
        raise NotJson(name + " is not JSON")
```
<!-- context:end -->

## Connections
- [[NotJson]] - `calls` [EXTRACTED]
- [[strict_json()]] - `indirect_call` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_109