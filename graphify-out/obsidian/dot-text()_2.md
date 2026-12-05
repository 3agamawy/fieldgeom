---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Part Writers"
location: "L698"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Part_Writers
---

# .text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:698](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:698)

```python
    def text(self):
        return self.head + '\n'.join(self.data_lines()) + '\nENDSEC;\nEND-ISO-10303-21;\n'
```
<!-- context:end -->

## Connections
- [[dot-data_lines()]] - `calls` [EXTRACTED]
- [[Writer]] - `method` [EXTRACTED]
- [[single()]] - `calls` [INFERRED]
- [[single_unbalanced()]] - `calls` [INFERRED]
- [[write_assembly()_1]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Fixture_Part_Writers