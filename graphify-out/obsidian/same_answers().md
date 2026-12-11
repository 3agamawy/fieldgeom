---
source_file: "python/test_shapes.py"
type: "code"
community: "Community 32"
location: "L117"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_32
---

# same_answers()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[test_shapes.py]] · [python/test_shapes.py:117](vscode://file/C:/Users/3agamawy/fieldgeom/python/test_shapes.py:117)

```python
def same_answers(mine, theirs, what):
    low, high = theirs.box
    points = rng.uniform(low - 5, high + 5, (4000, 3))
    for within in (0, 0.001):
        a = engine.distances(mine, points, within=within, faces=True)
        b = engine.distances(theirs, points, within=within, faces=True)
        assert all(np.array_equal(x, y) for x, y in zip(a, b)), what
    return len(points)
```
<!-- context:end -->

## Connections
- [[numpy]] - `calls` [EXTRACTED]
- [[test_shapes.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_32