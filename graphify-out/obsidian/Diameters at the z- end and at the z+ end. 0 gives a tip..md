---
source_file: "python/fieldgeom/shapes.py"
type: "rationale"
community: "Community 47"
location: "L159"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_47
---

# Diameters at the z- end and at the z+ end. 0 gives a tip.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[shapes.py|python/fieldgeom/shapes.py]] · [python/fieldgeom/shapes.py:159-160](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:159)

```python
        """Diameters at the z- end and at the z+ end. 0 gives a tip."""
        return self.node("cone", (), (low_diameter, high_diameter, height), name)
```
<!-- context:end -->

## Connections
- [[dot-cone()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_47