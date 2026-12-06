---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Part Writers"
location: "L761"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# .placement()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:761](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:761)

```python
    def placement(self, o, axis, ref, scale=1.0, omit=''):
        p = self.point(o, scale)
        a = '$' if omit == 'both' else '#%d' % self.direction(axis)
        r = '$' if omit in ('both', 'ref') else '#%d' % self.direction(ref)
        return self.add("AXIS2_PLACEMENT_3D('',#%d,%s,%s)" % (p, a, r))
```
<!-- context:end -->

## Connections
- [[dot-add()_4]] - `calls` [EXTRACTED]
- [[dot-direction()]] - `calls` [EXTRACTED]
- [[dot-point()]] - `calls` [EXTRACTED]
- [[Writer]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers