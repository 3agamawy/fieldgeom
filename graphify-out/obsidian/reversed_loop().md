---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Shell Emission"
location: "L287"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# reversed_loop()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:287](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:287)

```python
def reversed_loop(loop):
    if loop[0] == 'v':
        return loop
    return [(e, not fwd) for (e, fwd) in reversed(loop)]
```
<!-- context:end -->

## Connections
- [[emit_solid()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission