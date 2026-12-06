---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L313"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# .range_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:313](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:313)

```python
    def range_of(self, ei):
        """Where edge number ei runs on its curve."""
        if ei in self.ranges:
            return self.ranges[ei]
        c, v0, v1, same = self.edges[ei]
        return edge_range(self.curves[c], self.verts[v0], self.verts[v1], same, v0 == v1)
```
<!-- context:end -->

## Connections
- [[Solid_2]] - `method` [EXTRACTED]
- [[Where edge number ei runs on its curve.]] - `rationale_for` [EXTRACTED]
- [[edge_range()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data