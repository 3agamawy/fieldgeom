---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 258"
location: "L240"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_258
---

# .clear()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:240](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:240)

```python
    def clear(self, margin: float = 0.0) -> np.ndarray:
        """True where the tool is certainly more than `margin` away at every step."""
        return self.at_least - self.miss > margin
```
<!-- context:end -->

## Connections
- [[Result_1]] - `method` [EXTRACTED]
- [[True where the tool is certainly more than `margin` away at every step.]] - `rationale_for` [EXTRACTED]
- [[ndarray]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_258