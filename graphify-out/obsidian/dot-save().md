---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 377"
location: "L294"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_377
---

# .save()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:294](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:294)

```python
    def save(self, path, root: Shape) -> None:
        text = self.to_json(root)  # every check before the file is touched
        with open(path, "w", encoding="utf-8", newline="") as f:
            f.write(text)
```
<!-- context:end -->

## Connections
- [[dot-to_json()]] - `calls` [EXTRACTED]
- [[Design_2]] - `method` [EXTRACTED]
- [[Shape_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_377