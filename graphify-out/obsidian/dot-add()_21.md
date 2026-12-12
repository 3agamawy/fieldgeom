---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 199"
location: "L1129"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_199
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1129](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1129)

```python
    def add(self, text):
        self.items.append([self.next, text])
        self.next += 1
        return self.next - 1
```
<!-- context:end -->

## Connections
- [[dot-__init__()_4]] - `calls` [EXTRACTED]
- [[dot-context()]] - `calls` [EXTRACTED]
- [[dot-direction()_1]] - `calls` [EXTRACTED]
- [[dot-placement()]] - `calls` [EXTRACTED]
- [[dot-point()_4]] - `calls` [EXTRACTED]
- [[dot-product()_4]] - `calls` [EXTRACTED]
- [[dot-reserve()]] - `calls` [EXTRACTED]
- [[Writer_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_199