---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L1279"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# single_unbalanced()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1279](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1279)

```python
    # diags are computed before the text edit runs, so the edit can use the shape they recorded
    def single_unbalanced():
        u = Units()
        w = Writer('box_unbalanced', 'AP214')
        shape = Shape(w, 'box_unbalanced', u, [box()])
        shape.close()
        d = unbalanced_diags(w, shape, None)
        text, _ = unbalance(w, w.text())
        out.file('box_unbalanced.stp', 'damaged', text, 0, [], [], d, True)
```
<!-- context:end -->

## Connections
- [[dot-close()_1]] - `calls` [INFERRED]
- [[dot-text()_2]] - `calls` [INFERRED]
- [[Shape_2]] - `calls` [EXTRACTED]
- [[Units_1]] - `calls` [EXTRACTED]
- [[Writer]] - `calls` [EXTRACTED]
- [[unbalance()]] - `calls` [EXTRACTED]
- [[unbalanced_diags()]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data