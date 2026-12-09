---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 176"
location: "L1013"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_176
---

# .placement()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1013](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1013)

```python
    def placement(self, o, axis, ref, scale=1.0, omit=''):
        p = self.point(o, scale)
        a = '$' if omit == 'both' else '#%d' % self.direction(axis)
        r = '$' if omit in ('both', 'ref') else '#%d' % self.direction(ref)
        return self.add("AXIS2_PLACEMENT_3D('',#%d,%s,%s)" % (p, a, r))
```
<!-- context:end -->

## Connections
- [[dot-add()_18]] - `calls` [EXTRACTED]
- [[dot-direction()_1]] - `calls` [EXTRACTED]
- [[dot-point()_2]] - `calls` [EXTRACTED]
- [[Writer_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_176