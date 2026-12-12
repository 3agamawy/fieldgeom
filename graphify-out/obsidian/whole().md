---
source_file: "python/test_shapes.py"
type: "code"
community: "Community 293"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# whole()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[test_shapes.py]] · [python/test_shapes.py:52](vscode://file/C:/Users/3agamawy/fieldgeom/python/test_shapes.py:52)

```python
def whole(text):
    """A whole number of the file. "-0" keeps its sign, as the engine keeps it."""
    return -0.0 if text.startswith("-") and text.strip("-0") == "" else int(text)
```
<!-- context:end -->

## Connections
- [[A whole number of the file. -0 keeps its sign, as the engine keeps it.]] - `rationale_for` [EXTRACTED]
- [[rebuilt()]] - `indirect_call` [INFERRED]
- [[test_shapes.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293