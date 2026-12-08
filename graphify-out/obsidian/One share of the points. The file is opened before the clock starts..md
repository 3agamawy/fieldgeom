---
source_file: "tools/race.py"
type: "rationale"
community: "Community 291"
location: "L186"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_291
---

# One share of the points. The file is opened before the clock starts.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[race.py|tools/race.py]] · [tools/race.py:186-193](vscode://file/C:/Users/3agamawy/fieldgeom/tools/race.py:186)

```python
    """One share of the points. The file is opened before the clock starts."""
    which, path, points = job
    if held.get("path") != path:
        held.update(path=path, shape=occt_open(path))
    if points is None:
        time.sleep(0.3)  # so that every worker takes one of these
        return os.getpid()
    return (occt_ask if which == "occt" else cq_ask)(held["shape"], points)
```
<!-- context:end -->

## Connections
- [[worker()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_291