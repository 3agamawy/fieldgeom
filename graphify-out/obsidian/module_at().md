---
source_file: "python/test_shapes.py"
type: "code"
community: "Community 293"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# module_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[test_shapes.py]] · [python/test_shapes.py:25](vscode://file/C:/Users/3agamawy/fieldgeom/python/test_shapes.py:25)

```python
def module_at(path):
    spec = importlib.util.spec_from_file_location(path.stem, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module
```
<!-- context:end -->

## Connections
- [[test_shapes.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293