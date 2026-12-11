---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 136"
location: "L1010"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_136
---

# .line_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1010](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1010)

```python
    def line_of(self, i):
        first = self.head.count('\n') + 1
        for k, item in enumerate(self.items):
            if item[0] == i:
                return first + k
        raise KeyError(i)
```
<!-- context:end -->

## Connections
- [[Writer_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_136