---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 23"
location: "L269"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_23
---

# Solid

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:269](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:269)

```python
# ---------------------------------------------------------------------------------------- solids
class Solid:
    def __init__(self, name, twin):
        self.name, self.twin = name, twin
        self.verts, self.curves, self.surfs = [], [], []
        self.edges = []   # [curve, v0, v1, same_sense]
        self.faces = []   # [surface, same_sense, loops]; a loop: [(edge, forward)...] or ('v', vertex)
        self.shells = []  # (faces, is_void). Empty: one outer shell with every face
        self.wrap = {}    # edge -> how its curve is wrapped in the file
        self.bound_reversed = set()  # (face, loop): written the other way round with orientation .F.
        self.dangling_face = None    # this face's surface reference is written as #99999
        self.tips = []    # points a face reaches with no vertex or edge there: they count for the box
        self.ranges = {}  # edge -> (t0, t1) on a B-spline curve, where the model says it
        self.gap = 1e-9   # how far an edge may lie from its faces: more for a fitted curve

    def v(self, p):
        self.verts.append(tuple(float(c) for c in p))
        return len(self.verts) - 1

    def _c(self, g):
        self.curves.append(g)
        return len(self.curves) - 1

    def _s(self, g):
        self.surfs.append(g)
        return len(self.surfs) - 1

    def line(self, p, d):
        return self._c(Geo('line', p, d, None))

    def circle(self, c, axis, ref, r):
        return self._c(Geo('circle', c, axis, ref, (r,)))

    def ellipse(self, c, axis, ref, a, b):
        return self._c(Geo('ellipse', c, axis, ref, (a, b)))

    def hyperbola(self, c, axis, ref, a, b):
        return self._c(Geo('hyperbola', c, axis, ref, (a, b)))

    def parabola(self, c, axis, ref, focal):
        return self._c(Geo('parabola', c, axis, ref, (focal,)))

    def spline(self, degree, points, weights, knots):
        return self._c(spline_geo(degree, points, weights, knots))

    def range_of(self, ei):
        """Where edge number ei runs on its curve."""
        if ei in self.ranges:
            return self.ranges[ei]
        c, v0, v1, same = self.edges[ei]
        return edge_range(self.curves[c], self.verts[v0], self.verts[v1], same, v0 == v1)

    def plane(self, o, n, ref):
        return self._s(Geo('plane', o, n, ref))

    def cyl(self, o, axis, ref, r):
        return self._s(Geo('cylinder', o, axis, ref, (r,)))

    def cone(self, o, axis, ref, r, a):
        return self._s(Geo('cone', o, axis, ref, (r, a)))

    def sphere(self, c, axis, ref, r):
        return self._s(Geo('sphere', c, axis, ref, (r,)))

    def torus(self, c, axis, ref, big, small):
        return self._s(Geo('torus', c, axis, ref, (big, small)))

    def e(self, curve, v0, v1, same=True):
        self.edges.append([curve, v0, v1, same])
        return len(self.edges) - 1

    def seg(self, v0, v1):
        """A straight edge from v0 to v1."""
        return self.e(self.line(self.verts[v0], unit(sub(self.verts[v1], self.verts[v0]))), v0, v1)

    def f(self, surf, same, loops):
        self.faces.append([surf, same, [list(l) if l[0] != 'v' else l for l in loops]])
        return len(self.faces) - 1

    def all_shells(self):
```
*… 7 more lines: [tools/gen_step_fixtures.py:268-354](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:268)*
<!-- context:end -->

## Connections
- [[dot-__init__()_6]] - `method` [EXTRACTED]
- [[dot-_c()]] - `method` [EXTRACTED]
- [[dot-_s()]] - `method` [EXTRACTED]
- [[dot-all_shells()]] - `method` [EXTRACTED]
- [[dot-circle()_1]] - `method` [EXTRACTED]
- [[dot-cone()_1]] - `method` [EXTRACTED]
- [[dot-cyl()]] - `method` [EXTRACTED]
- [[dot-e()]] - `method` [EXTRACTED]
- [[dot-ellipse()]] - `method` [EXTRACTED]
- [[dot-ends()_1]] - `method` [EXTRACTED]
- [[dot-f()]] - `method` [EXTRACTED]
- [[dot-hyperbola()]] - `method` [EXTRACTED]
- [[dot-line()_2]] - `method` [EXTRACTED]
- [[dot-parabola()]] - `method` [EXTRACTED]
- [[dot-plane()_1]] - `method` [EXTRACTED]
- [[dot-range_of()]] - `method` [EXTRACTED]
- [[dot-seg()]] - `method` [EXTRACTED]
- [[dot-sphere()_1]] - `method` [EXTRACTED]
- [[dot-spline()_1]] - `method` [EXTRACTED]
- [[dot-torus()_1]] - `method` [EXTRACTED]
- [[dot-v()]] - `method` [EXTRACTED]
- [[box_solid()]] - `calls` [EXTRACTED]
- [[bracket_solid()]] - `calls` [EXTRACTED]
- [[cone_apex_solid()]] - `calls` [EXTRACTED]
- [[cone_bare_apex_solid()]] - `calls` [EXTRACTED]
- [[cross_hole_solid()]] - `calls` [EXTRACTED]
- [[cut_cone_solid()]] - `calls` [EXTRACTED]
- [[cut_cylinder_solid()]] - `calls` [EXTRACTED]
- [[cylinder_solid()]] - `calls` [EXTRACTED]
- [[frustum_solid()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[rounded_cylinder_solid()]] - `calls` [EXTRACTED]
- [[sphere_bands_solid()]] - `calls` [EXTRACTED]
- [[sphere_cap_solid()]] - `calls` [EXTRACTED]
- [[sphere_solid()]] - `calls` [EXTRACTED]
- [[torus_piece_solid()]] - `calls` [EXTRACTED]
- [[torus_solid()]] - `calls` [EXTRACTED]
- [[wedge_solid()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_23