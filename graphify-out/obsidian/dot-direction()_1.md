---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 199"
location: "L1161"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_199
---

# .direction()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1161](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1161)

```python
    def direction(self, d):
        return self.add("DIRECTION('',(%s,%s,%s))" % tuple(real(c) for c in d))
```
<!-- context:end -->

## Connections
- [[dot-add()_21]] - `calls` [EXTRACTED]
- [[dot-placement()]] - `calls` [EXTRACTED]
- [[Writer_1]] - `method` [EXTRACTED]
- [[real()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_199