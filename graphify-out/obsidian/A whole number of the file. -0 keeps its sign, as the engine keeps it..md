---
source_file: "python/test_shapes.py"
type: "rationale"
community: "Community 109"
location: "L53"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_109
---

# A whole number of the file. "-0" keeps its sign, as the engine keeps it.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[test_shapes.py|python/test_shapes.py]] · [python/test_shapes.py:53-54](vscode://file/C:/Users/3agamawy/fieldgeom/python/test_shapes.py:53)

```python
    """A whole number of the file. "-0" keeps its sign, as the engine keeps it."""
    return -0.0 if text.startswith("-") and text.strip("-0") == "" else int(text)
```
<!-- context:end -->

## Connections
- [[whole()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_109