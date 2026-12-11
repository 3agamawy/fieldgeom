---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 32"
location: "L104"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_32
---

# face_id_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:104](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:104)

```python
def face_id_text(patch) -> str:
    """One record as the engine writes it in JSON: 16 hexadecimal digits."""
    return f"{int(patch):016x}"
```
<!-- context:end -->

## Connections
- [[One record as the engine writes it in JSON 16 hexadecimal digits.]] - `rationale_for` [EXTRACTED]
- [[__init__.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_32