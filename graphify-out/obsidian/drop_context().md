---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Part Writers"
location: "L1336"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Part_Writers
---

# drop_context()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1336](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1336)

```python
    def drop_context(w, text):
        old = [l for l in text.split('\n') if 'ADVANCED_BREP_SHAPE_REPRESENTATION(' in l][0]
        return text.replace(old, old[:old.rindex(',')] + ',$);'), len(w.items)
```
<!-- context:end -->

## Connections
- [[write_parts()_1]] - `indirect_call` [INFERRED]

#graphify/code #graphify/INFERRED #community/Fixture_Part_Writers