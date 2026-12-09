---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 232"
location: "L1003"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_232
---

# .text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1003](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1003)

```python
    def text(self):
        return self.head + '\n'.join(self.data_lines()) + '\nENDSEC;\nEND-ISO-10303-21;\n'
```
<!-- context:end -->

## Connections
- [[dot-data_lines()]] - `calls` [EXTRACTED]
- [[Writer_1]] - `method` [EXTRACTED]
- [[single()]] - `calls` [INFERRED]
- [[single_unbalanced()]] - `calls` [INFERRED]
- [[write_assembly()_1]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_232