---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Diagnostics Test Helpers"
location: "L406"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# check_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:406](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:406)

```python
def check_solid(s, genus):
    """Asserts that the model is a valid, outward-oriented boundary of its twin."""
    tol = 1e-9
    for ei, (c, v0, v1, same) in enumerate(s.edges):
        g = s.curves[c]
        t0, t1 = s.range_of(ei)
        assert norm(sub(curve_point(g, t0), s.verts[v0])) < tol, (s.name, 'edge start', ei)
        assert norm(sub(curve_point(g, t1), s.verts[v1])) < tol, (s.name, 'edge end', ei)
        if g.kind in ('hyperbola', 'parabola', 'b_spline'):
            assert (t1 > t0) == same, (s.name, 'edge direction', ei)
    face_of = {}
    for fi, (_, _, loops) in enumerate(s.faces):
        for loop in loops:
            if loop[0] != 'v':
                for ce in loop:
                    face_of.setdefault(ce[0], []).append(fi)
    total_genus = 0
    for faces, _ in s.all_shells():
        st = shell_stats(s, faces)
        assert st['closed'], (s.name, st)
        total_genus += st['genus']
    assert total_genus == genus, (s.name, total_genus)
    step, eps = 0.05, 0.02
    for fi, (si, fsame, loops) in enumerate(s.faces):
        surf = s.surfs[si]
        for loop in loops:
            if loop[0] == 'v':
                q, n = surf_project(surf, s.verts[loop[1]])
                assert norm(sub(q, s.verts[loop[1]])) < tol, (s.name, 'vertex loop')
                continue
            for (e, fwd) in loop:
                c, v0, v1, same = s.edges[e]
                g = s.curves[c]
                t0, t1 = s.range_of(e)
                for k in range(65):
                    p = curve_point(g, t0 + (t1 - t0) * k / 64.0)
                    q, _ = surf_project(surf, p)
                    assert norm(sub(q, p)) < s.gap, (s.name, 'edge off surface', fi, e)
                for k in (1, 2, 3):
                    t = t0 + (t1 - t0) * k / 4.0
                    p = curve_point(g, t)
                    d = curve_tangent(g, t)
                    if (t1 < t0) != (not fwd):
                        d = neg(d)
                    _, n = surf_project(surf, p)
                    if not fsame:
                        n = neg(n)
                    left = unit(cross(n, d))
                    q, nq = surf_project(surf, add(p, mul(left, step)))
                    if not fsame:
                        nq = neg(nq)
                    where = (s.name, 'face', fi, 'edge', e)
                    assert abs(tw(s.twin, q)) < tol, where + ('the face is not on the left',)
                    assert tw(s.twin, add(q, mul(nq, eps))) > 1e-7, where + ('normal points in',)
                    assert tw(s.twin, sub(q, mul(nq, eps))) < -1e-7, where + ('no material',)
                    others = [o for o in face_of[e] if o != fi]
                    if others and s.faces[others[0]][0] != si:
                        q2, _ = surf_project(surf, sub(p, mul(left, step)))
                        assert abs(tw(s.twin, q2)) > 1e-7, where + ('face on both sides',)
```
<!-- context:end -->

## Connections
- [[Asserts that the model is a valid, outward-oriented boundary of its twin.]] - `rationale_for` [EXTRACTED]
- [[add()_2]] - `calls` [EXTRACTED]
- [[cross()_3]] - `calls` [EXTRACTED]
- [[curve_point()]] - `calls` [EXTRACTED]
- [[curve_tangent()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[neg()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [EXTRACTED]
- [[shell_stats()]] - `calls` [EXTRACTED]
- [[single()]] - `calls` [EXTRACTED]
- [[sub()]] - `calls` [EXTRACTED]
- [[surf_project()]] - `calls` [EXTRACTED]
- [[tw()]] - `calls` [EXTRACTED]
- [[unit()_3]] - `calls` [EXTRACTED]
- [[write_assembly()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers