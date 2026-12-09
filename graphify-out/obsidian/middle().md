---
source_file: "tools/race.py"
type: "code"
community: "Community 282"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_282
---

# middle()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[race.py]] · [tools/race.py:49](vscode://file/C:/Users/3agamawy/fieldgeom/tools/race.py:49)

```python
def middle(work):
    times = []
    for _ in range(3):
        start = time.perf_counter()
        out = work()
        times.append(time.perf_counter() - start)
    return sorted(times)[1], out
```
<!-- context:end -->

## Connections
- [[race.py]] - `contains` [EXTRACTED]
- [[run()_8]] - `calls` [EXTRACTED]
- [[time]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_282