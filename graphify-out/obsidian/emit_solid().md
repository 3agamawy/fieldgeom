---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L1094"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# emit_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1094](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1094)

```python
def emit_solid(w, s, u):
    """Writes one solid. Returns (its instance, what the tests expect of it)."""
    k = u.len
    conv = lambda p: tuple(scaled(c, k) for c in p)
    xp = dict(vertices=[], curves=[], surfaces=[], edges=[], faces=[], shells=[])
    # How far the solid reaches: the box of its vertices and of its edge curves, sampled finely
    # (short of the true box by less than 3e-7 of the largest radius). None when a curve is
    # written as something else, whose shape this script does not know.
    inf = float('inf')
    drawn = ('b_spline', 'hyperbola', 'parabola')  # a reader's box of these is a measurement
    unknown = any(g.written or g.kind in drawn for g in s.curves)
    box = None if unknown else [[inf] * 3, [-inf] * 3]
    xp['box'] = box

    def grow(b, p):
        for i in range(3):
            b[0][i] = min(b[0][i], p[i])
            b[1][i] = max(b[1][i], p[i])

    def frame_of(g):
        axis = Z if g.omit == 'both' else g.axis
        ref = X if g.omit in ('both', 'ref') else g.ref
        return make_frame(conv(g.o), axis, ref)

    def lengths(g):
        if g.kind == 'cone':
            return (scaled(g.params[0], k), scaled(g.params[1], u.ang))
        return tuple(scaled(p, k) for p in g.params)

    surf_ids = []
    for g in s.surfs:
        if g.written:
            sid, kind = g.written(w, k)
            xp['surfaces'].append((sid, kind, IDENT, (0.0, 0.0)))
            surf_ids.append(sid)
            continue
        a2p = w.placement(g.o, g.axis, g.ref, k, g.omit)
        if g.kind == 'plane':
            sid = w.add("PLANE('',#%d)" % a2p)
        elif g.kind == 'cylinder':
            sid = w.add("CYLINDRICAL_SURFACE('',#%d,%s)" % (a2p, real(g.params[0] / k)))
        elif g.kind == 'cone':
            sid = w.add("CONICAL_SURFACE('',#%d,%s,%s)" %
                        (a2p, real(g.params[0] / k), real(g.params[1] / u.ang)))
        elif g.kind == 'sphere':
            sid = w.add("SPHERICAL_SURFACE('',#%d,%s)" % (a2p, real(g.params[0] / k)))
        else:
            sid = w.add("TOROIDAL_SURFACE('',#%d,%s,%s)" %
                        (a2p, real(g.params[0] / k), real(g.params[1] / k)))
        xp['surfaces'].append((sid, g.kind, frame_of(g), (lengths(g) + (0.0, 0.0))[:2]))
        surf_ids.append(sid)

    curve_ids = []
    for g in s.curves:
        if g.written:
            cid, kind = g.written(w, k)
            xp['curves'].append((cid, kind, IDENT, (0.0, 0.0)))
        elif g.kind == 'line':
            p = w.point(g.o, k)
            vec = w.add("VECTOR('',#%d,1.)" % w.direction(g.axis))
            cid = w.add("LINE('',#%d,#%d)" % (p, vec))
            x = div(g.axis, norm(g.axis))
            xp['curves'].append((cid, 'line', (conv(g.o), x, (0.0,) * 3, (0.0,) * 3), (0.0, 0.0)))
        elif g.kind == 'b_spline':
            cid = write_spline(w, g.data, k)
            xp['curves'].append((cid, 'b_spline', IDENT, (0.0, 0.0)))
        else:
            a2p = w.placement(g.o, g.axis, g.ref, k, g.omit)
            if g.kind == 'circle':
                cid = w.add("CIRCLE('',#%d,%s)" % (a2p, real(g.params[0] / k)))
            elif g.kind == 'parabola':
                cid = w.add("PARABOLA('',#%d,%s)" % (a2p, real(g.params[0] / k)))
            else:
                cid = w.add("%s('',#%d,%s,%s)" % (g.kind.upper(), a2p, real(g.params[0] / k),
                                                 real(g.params[1] / k)))
            xp['curves'].append((cid, g.kind, frame_of(g), (lengths(g) + (0.0, 0.0))[:2]))
        curve_ids.append(cid)

    vert_ids = []
    for p in s.verts:
```
*… 109 more lines: [tools/gen_step_fixtures.py:1094-1282](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1094)*
<!-- context:end -->

## Connections
- [[dot-__init__()_6]] - `calls` [EXTRACTED]
- [[Geo]] - `calls` [EXTRACTED]
- [[Writes one solid. Returns (its instance, what the tests expect of it).]] - `rationale_for` [EXTRACTED]
- [[curve_point()]] - `calls` [EXTRACTED]
- [[div()]] - `calls` [EXTRACTED]
- [[edge_range()]] - `indirect_call` [INFERRED]
- [[flag()]] - `calls` [EXTRACTED]
- [[frame_of()_1]] - `contains` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[grow()_1]] - `contains` [EXTRACTED]
- [[lengths()]] - `contains` [EXTRACTED]
- [[norm()_1]] - `calls` [EXTRACTED]
- [[open_shell()]] - `calls` [EXTRACTED]
- [[pcurve()]] - `contains` [EXTRACTED]
- [[real()]] - `calls` [EXTRACTED]
- [[reversed_loop()]] - `calls` [EXTRACTED]
- [[scaled()]] - `calls` [EXTRACTED]
- [[shell_stats()]] - `calls` [EXTRACTED]
- [[write_parts()]] - `calls` [EXTRACTED]
- [[write_spline()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data