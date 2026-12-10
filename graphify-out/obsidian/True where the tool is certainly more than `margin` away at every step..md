---
source_file: "python/fieldgeom/__init__.py"
type: "rationale"
community: "Community 279"
location: "L241"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_279
---

# True where the tool is certainly more than `margin` away at every step.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[__init__.py|python/fieldgeom/__init__.py]] · [python/fieldgeom/__init__.py:241-242](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:241)

```python
        """True where the tool is certainly more than `margin` away at every step."""
        return self.at_least - self.miss > margin
```
<!-- context:end -->

## Connections
- [[dot-clear()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_279