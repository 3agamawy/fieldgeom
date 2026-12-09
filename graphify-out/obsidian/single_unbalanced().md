---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 193"
location: "L1568"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_193
---

# single_unbalanced()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1568](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1568)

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
- [[dot-close()_2]] - `calls` [INFERRED]
- [[dot-text()_2]] - `calls` [INFERRED]
- [[Shape_3]] - `calls` [EXTRACTED]
- [[Units_1]] - `calls` [EXTRACTED]
- [[Writer_1]] - `calls` [EXTRACTED]
- [[unbalance()]] - `calls` [EXTRACTED]
- [[unbalanced_diags()]] - `calls` [EXTRACTED]
- [[write_parts()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_193