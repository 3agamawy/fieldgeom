---
source_file: "tools/race.py"
type: "code"
community: "Community 68"
location: "L266"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_68
---

# draw()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[race.py]] · [tools/race.py:266](vscode://file/C:/Users/3agamawy/fieldgeom/tools/race.py:266)

```python
            def draw(work):
                times = []
                for _ in range(3):
                    BRepTools.Clean_s(shape)
                    start = time.perf_counter()
                    work()
                    times.append(time.perf_counter() - start)
                return sorted(times)[1]
```
<!-- context:end -->

## Connections
- [[run()_8]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_68