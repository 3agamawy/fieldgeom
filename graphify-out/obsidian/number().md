---
source_file: "tools/check_shape_schema.py"
type: "code"
community: "Community 109"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# number()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check_shape_schema.py]] · [tools/check_shape_schema.py:36](vscode://file/C:/Users/3agamawy/fieldgeom/tools/check_shape_schema.py:36)

```python
    def number(text_of):
        value = float(text_of)
        if not math.isfinite(value):
            raise NotJson(text_of + " is outside what a float64 holds")
        return value
```
<!-- context:end -->

## Connections
- [[NotJson]] - `calls` [EXTRACTED]
- [[strict_json()]] - `indirect_call` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_109