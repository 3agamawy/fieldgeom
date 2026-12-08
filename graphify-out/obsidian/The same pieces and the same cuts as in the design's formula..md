---
source_file: "tools/race.py"
type: "rationale"
community: "Community 68"
location: "L64"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_68
---

# The same pieces and the same cuts as in the design's formula.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[race.py|tools/race.py]] · [tools/race.py:64-66](vscode://file/C:/Users/3agamawy/fieldgeom/tools/race.py:64)

```python
    """The same pieces and the same cuts as in the design's formula."""
    params = {p["id"]: p["value"] for p in doc.get("params", [])}
    nodes = {n["id"]: n for n in doc["nodes"]}
```
<!-- context:end -->

## Connections
- [[walk()_1]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_68