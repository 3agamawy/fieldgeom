---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 307"
location: "L468"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_307
---

# box_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:468](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:468)

```python
# -------------------------------------------------------------------------------------- models
def box_solid(name, lo, hi):
    s = Solid(name, ('box', lo, hi))
    ax = [X, Y, Z]
    vid = {}
    for i in (0, 1):
        for j in (0, 1):
            for k in (0, 1):
                vid[(i, j, k)] = s.v((hi[0] if i else lo[0], hi[1] if j else lo[1],
                                      hi[2] if k else lo[2]))
    eid = {}
    for a in range(3):
        b, c = (a + 1) % 3, (a + 2) % 3
        for sb in (0, 1):
            for sc in (0, 1):
                b0 = [0, 0, 0]
                b0[b], b0[c] = sb, sc
                b1 = list(b0)
                b1[a] = 1
                v0, v1 = vid[tuple(b0)], vid[tuple(b1)]
                eid[(v0, v1)] = s.e(s.line(s.verts[v0], ax[a]), v0, v1)
    for a in range(3):
        b, c = (a + 1) % 3, (a + 2) % 3
        for side in (0, 1):
            seq = [(0, 0), (1, 0), (1, 1), (0, 1)]
            if side == 0:
                seq.reverse()
            vs = []
            for (sb, sc) in seq:
                bits = [0, 0, 0]
                bits[a], bits[b], bits[c] = side, sb, sc
                vs.append(vid[tuple(bits)])
            loop = []
            for n in range(4):
                u, w = vs[n], vs[(n + 1) % 4]
                loop.append((eid[(u, w)], True) if (u, w) in eid else (eid[(w, u)], False))
            nrm = tuple((1.0 if side else -1.0) if q == a else 0.0 for q in range(3))
            s.f(s.plane(s.verts[vs[0]], nrm, ax[b]), True, [loop])
    return s
```
<!-- context:end -->

## Connections
- [[dot-e()]] - `calls` [INFERRED]
- [[dot-f()]] - `calls` [INFERRED]
- [[dot-line()_2]] - `calls` [INFERRED]
- [[dot-plane()_1]] - `calls` [INFERRED]
- [[dot-v()]] - `calls` [INFERRED]
- [[Solid_3]] - `calls` [EXTRACTED]
- [[box_void_solid()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[open_shell()]] - `calls` [EXTRACTED]
- [[overlapping_boxes_solid()]] - `calls` [EXTRACTED]
- [[plate_features_solid()]] - `calls` [EXTRACTED]
- [[write_assembly()]] - `calls` [EXTRACTED]
- [[write_parts()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_307