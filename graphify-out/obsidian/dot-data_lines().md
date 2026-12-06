---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Part Writers"
location: "L734"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# .data_lines()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:734](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:734)

```python
    def data_lines(self):
        return ['#%d=%s;' % (i, t) for (i, t) in self.items]
```
<!-- context:end -->

## Connections
- [[dot-text()_2]] - `calls` [EXTRACTED]
- [[Writer]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers