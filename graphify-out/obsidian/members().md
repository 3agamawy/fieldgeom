---
source_file: "tools/check_shape_schema.py"
type: "code"
community: "Community 109"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# members()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check_shape_schema.py]] · [tools/check_shape_schema.py:42](vscode://file/C:/Users/3agamawy/fieldgeom/tools/check_shape_schema.py:42)

```python
    def members(pairs):
        out = {}
        for name, value in pairs:
            if name in out:
                raise NotJson('the name "' + name + '" is used twice in one object')
            out[name] = value
        return out
```
<!-- context:end -->

## Connections
- [[NotJson]] - `calls` [EXTRACTED]
- [[strict_json()]] - `indirect_call` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_109