---
source_file: "tools/race.py"
type: "code"
community: "Community 265"
location: "L137"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_265
---

# occt_open()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[race.py]] · [tools/race.py:137](vscode://file/C:/Users/3agamawy/fieldgeom/tools/race.py:137)

```python
# ------------------------------------------------------------------------------------ jobs
def occt_open(path):
    reader = STEPControl_Reader()
    assert int(reader.ReadFile(path)) == 1, path
    reader.TransferRoots()
    return reader.OneShape()
```
<!-- context:end -->

## Connections
- [[prep()]] - `calls` [EXTRACTED]
- [[race.py]] - `contains` [EXTRACTED]
- [[run()_6]] - `calls` [EXTRACTED]
- [[worker()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_265