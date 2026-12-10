---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 230"
location: "L270"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_230
---

# .load()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:270](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:270)

```python
    def load(self, path) -> Scene:
        """A STEP file or a shape file."""
        return self.load_bytes(Path(path).read_bytes(), Path(path).name)
```
<!-- context:end -->

## Connections
- [[dot-load_bytes()]] - `calls` [EXTRACTED]
- [[A STEP file or a shape file.]] - `rationale_for` [EXTRACTED]
- [[Engine_2]] - `method` [EXTRACTED]
- [[Scene_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_230