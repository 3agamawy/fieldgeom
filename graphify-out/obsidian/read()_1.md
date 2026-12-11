---
source_file: "tools/check_shape_schema.py"
type: "code"
community: "Community 109"
location: "L162"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# read()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check_shape_schema.py]] · [tools/check_shape_schema.py:162](vscode://file/C:/Users/3agamawy/fieldgeom/tools/check_shape_schema.py:162)

```python
def read(path):
    with open(path, "r", encoding="utf-8", newline="") as f:
        return f.read()
```
<!-- context:end -->

## Connections
- [[check_shape_schema.py]] - `contains` [EXTRACTED]
- [[main()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_109