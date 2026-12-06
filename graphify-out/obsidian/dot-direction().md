---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Part Writers"
location: "L758"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# .direction()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:758](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:758)

```python
    def direction(self, d):
        return self.add("DIRECTION('',(%s,%s,%s))" % tuple(real(c) for c in d))
```
<!-- context:end -->

## Connections
- [[dot-add()_4]] - `calls` [EXTRACTED]
- [[dot-placement()]] - `calls` [EXTRACTED]
- [[Writer]] - `method` [EXTRACTED]
- [[real()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers