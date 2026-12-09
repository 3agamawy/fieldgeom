---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 176"
location: "L978"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_176
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:978](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:978)

```python
    def add(self, text):
        self.items.append([self.next, text])
        self.next += 1
        return self.next - 1
```
<!-- context:end -->

## Connections
- [[dot-__init__()_1]] - `calls` [EXTRACTED]
- [[dot-context()]] - `calls` [EXTRACTED]
- [[dot-direction()_1]] - `calls` [EXTRACTED]
- [[dot-placement()]] - `calls` [EXTRACTED]
- [[dot-point()_2]] - `calls` [EXTRACTED]
- [[dot-product()_3]] - `calls` [EXTRACTED]
- [[dot-reserve()]] - `calls` [EXTRACTED]
- [[Writer_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_176