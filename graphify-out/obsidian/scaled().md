---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Shell Emission"
location: "L797"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# scaled()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:797](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:797)

```python
def scaled(v, k):
    """What a reader holds after converting a written value: (v / k) * k."""
    return (v / k) * k
```
<!-- context:end -->

## Connections
- [[What a reader holds after converting a written value (v  k)  k.]] - `rationale_for` [EXTRACTED]
- [[emit_solid()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[lengths()]] - `calls` [EXTRACTED]
- [[place()_1]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission