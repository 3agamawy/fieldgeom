---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Shell Emission"
location: "L785"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# lengths()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:785](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:785)

```python
    def lengths(g):
        if g.kind == 'cone':
            return (scaled(g.params[0], k), scaled(g.params[1], u.ang))
        return tuple(scaled(p, k) for p in g.params)
```
<!-- context:end -->

## Connections
- [[emit_solid()]] - `contains` [EXTRACTED]
- [[scaled()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission