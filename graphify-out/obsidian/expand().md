---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Shell Emission"
location: "L1498"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# expand()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1498](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1498)

```python
    def expand(shape, path, to_root):
        occurrences.append((path, shape.name if shape.solids else '', to_root))
        for (name, child, t) in tree.get(shape.name, []):
            expand(child, path + '/' + name, compose(to_root, t))
```
<!-- context:end -->

## Connections
- [[compose()_1]] - `calls` [EXTRACTED]
- [[expand()]] - `calls` [EXTRACTED]
- [[write_assembly()_1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission