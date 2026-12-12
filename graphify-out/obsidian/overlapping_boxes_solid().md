---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 307"
location: "L869"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_307
---

# overlapping_boxes_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:869](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:869)

```python
def overlapping_boxes_solid(name, lo, hi, by):
    """A box and a copy of it moved by `by`, in one shell. The shell is closed and every edge has
    two faces, so the reader sees a sound file, but the surface passes through itself: the C++
    side reads it as one body (face_set.crossing). It has no twin."""
    s = box_solid(name, lo, hi)
    t = box_solid(name, add(lo, by), add(hi, by))
    nv, nc, ns, ne = len(s.verts), len(s.curves), len(s.surfs), len(s.edges)
    s.verts += t.verts
    s.curves += t.curves
    s.surfs += t.surfs
    s.edges += [[c + nc, v0 + nv, v1 + nv, same] for (c, v0, v1, same) in t.edges]
    s.faces += [[g + ns, same, [[(e + ne, fwd) for (e, fwd) in loop] for loop in loops]]
                for (g, same, loops) in t.faces]
    s.twin = None
    return s
```
<!-- context:end -->

## Connections
- [[A box and a copy of it moved by `by`, in one shell. The shell is closed and…]] - `rationale_for` [EXTRACTED]
- [[add()_3]] - `calls` [EXTRACTED]
- [[box_solid()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[write_parts()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_307