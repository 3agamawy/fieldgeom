---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture STEP Writer"
location: "L702"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_STEP_Writer
---

# .point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:702](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:702)

```python
    # -- small entities
    def point(self, p, scale=1.0):
        return self.add("CARTESIAN_POINT('',(%s,%s,%s))" % tuple(real(c / scale) for c in p))
```
<!-- context:end -->

## Connections
- [[dot-add()_3]] - `calls` [EXTRACTED]
- [[dot-placement()]] - `calls` [EXTRACTED]
- [[Writer]] - `method` [EXTRACTED]
- [[real()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_STEP_Writer