---
source_file: "tools/race.py"
type: "code"
community: "Community 265"
location: "L185"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_265
---

# worker()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[race.py]] · [tools/race.py:185](vscode://file/C:/Users/3agamawy/fieldgeom/tools/race.py:185)

```python
def worker(job):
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
- [[One share of the points. The file is opened before the clock starts.]] - `rationale_for` [EXTRACTED]
- [[ask()_2]] - `indirect_call` [INFERRED]
- [[occt_open()]] - `calls` [EXTRACTED]
- [[os]] - `calls` [EXTRACTED]
- [[race.py]] - `contains` [EXTRACTED]
- [[time]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_265