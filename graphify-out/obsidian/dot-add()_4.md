---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Part Writers"
location: "L712"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:712](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:712)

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
- [[dot-direction()]] - `calls` [EXTRACTED]
- [[dot-placement()]] - `calls` [EXTRACTED]
- [[dot-point()]] - `calls` [EXTRACTED]
- [[dot-product()]] - `calls` [EXTRACTED]
- [[dot-reserve()]] - `calls` [EXTRACTED]
- [[Writer]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers