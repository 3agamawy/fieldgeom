---
source_file: "tools/race.py"
type: "code"
community: "Community 282"
location: "L196"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_282
---

# ask()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[race.py]] · [tools/race.py:196](vscode://file/C:/Users/3agamawy/fieldgeom/tools/race.py:196)

```python
def ask(pool, which, path, points):
    # Not before all of them are there: with little memory some fail to start, and are tried again.
    while len(set(pool.map(worker, [(which, path, None)] * WORKERS, 1))) < WORKERS:
        pass
    size = 25
    jobs = [(which, path, points[i:i + size]) for i in range(0, len(points), size)]
    start = time.perf_counter()
    answers = pool.map(worker, jobs, 1)
    return time.perf_counter() - start, [d for part in answers for d in part]
```
<!-- context:end -->

## Connections
- [[race.py]] - `contains` [EXTRACTED]
- [[run()_7]] - `calls` [EXTRACTED]
- [[time]] - `calls` [EXTRACTED]
- [[worker()]] - `indirect_call` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_282