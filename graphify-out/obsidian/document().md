---
source_file: "tools/race.py"
type: "code"
community: "Community 68"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_68
---

# document()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[race.py]] · [tools/race.py:59](vscode://file/C:/Users/3agamawy/fieldgeom/tools/race.py:59)

```python
# ------------------------------------------------------------ building a design, step by step
def document(name):
    return json.load(open(f"{ROOT}/tests/data/{name}.shape.json", encoding="utf-8"))
```
<!-- context:end -->

## Connections
- [[Json]] - `calls` [EXTRACTED]
- [[prep()]] - `calls` [EXTRACTED]
- [[race.py]] - `contains` [EXTRACTED]
- [[run()_6]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_68