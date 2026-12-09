---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 176"
location: "L986"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_176
---

# .set()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:986](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:986)

```python
    def set(self, i, text):
        for item in self.items:
            if item[0] == i:
                item[1] = text
                return
        raise KeyError(i)
```
<!-- context:end -->

## Connections
- [[Writer_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_176