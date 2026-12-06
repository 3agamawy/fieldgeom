---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L1269"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# unbalanced_diags()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1269](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1269)

```python
    def unbalanced_diags(w, sh, m):
        unbalance.shape.append(sh)
        pid = sh.solids[0][1]['ids']['vertex'][0] - 1
        vid = pid + 1
        return [('step.syntax', pid, w.line_of(pid), 1), ('step.undefined_references', 0, 0, 1),
                ('step.dangling_reference', vid, w.line_of(vid), 1), ('step.unusable', 0, 0, 3),
                ('step.incomplete_face', 0, 0, 3),
                ('brep.shell_not_closed', sh.solids[0][1]['ids']['shell'][0], 0, 1)]
```
<!-- context:end -->

## Connections
- [[single_unbalanced()]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data