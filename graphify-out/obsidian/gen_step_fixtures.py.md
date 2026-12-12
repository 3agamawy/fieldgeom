---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 317"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_317
---

# gen_step_fixtures.py

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tools/gen_step_fixtures.py](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py) · 2,018 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-09 · `20a7aac99` · Engine, fg and the service take --overlap-check all|freeform
- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-06 · `961259f50` · brep: a small torus face with such edges finds its starting points
- 2026-12-06 · `9137e9217` · brep: faces with B-spline, hyperbola or parabola edges are evaluated
- 2026-12-06 · `4be2b1e89` · step, brep: read hyperbolas and parabolas, read B-spline edge curves as known geometry
- 2026-12-05 · `4b9f58050` · brep: a cone face that holds its apex with nothing there reaches the apex
- 2026-12-05 · `83f8c787e` · step reader: a B-spline surface keeps the box of its control points
- 2026-12-05 · `dbad6b5d5` · test fixtures: a wedge with a fold edge and a sphere cap
- 2026-12-03 · `936aa5bdc` · P1: exact boxes along arcs, saved views are not placements, census kinds
- and 3 earlier

Opening comment:

```python
"""Writes the STEP test files of tests/data/step/ and the values the C++ tests expect.

A test fixture, not a product feature (docs/specs/P1.md, section 4). It is written independently
of the C++ reader. Each model is described here explicitly (vertices, curves, surfaces, edges,
loops), checked here against an exact description of the same solid as a Boolean expression of
primitives, and only then written out. Run it again after any change and commit what it writes:

    python -I tools/gen_step_fixtures.py tests/data/step

Sign convention: NEGATIVE inside (union = min). Models are described in millimetres. Each file is
written in the unit it declares, and the expected values are what a reader must hold after
converting that file to millimetres.
"""
```

> [!abstract]- Full source (2,018 lines)
> ```python
> #!/usr/bin/env python3
> """Writes the STEP test files of tests/data/step/ and the values the C++ tests expect.
>
> A test fixture, not a product feature (docs/specs/P1.md, section 4). It is written independently
> of the C++ reader. Each model is described here explicitly (vertices, curves, surfaces, edges,
> loops), checked here against an exact description of the same solid as a Boolean expression of
> primitives, and only then written out. Run it again after any change and commit what it writes:
>
>     python -I tools/gen_step_fixtures.py tests/data/step
>
> Sign convention: NEGATIVE inside (union = min). Models are described in millimetres. Each file is
> written in the unit it declares, and the expected values are what a reader must hold after
> converting that file to millimetres.
> """
> import math
> import os
> import sys
>
> X = (1.0, 0.0, 0.0)
> Y = (0.0, 1.0, 0.0)
> Z = (0.0, 0.0, 1.0)
> PI = math.pi
>
>
> # ------------------------------------------------------------------------------- vectors, frames
> def add(a, b):
>     return (a[0] + b[0], a[1] + b[1], a[2] + b[2])
>
>
> def sub(a, b):
>     return (a[0] - b[0], a[1] - b[1], a[2] - b[2])
>
>
> def mul(a, s):
>     return (a[0] * s, a[1] * s, a[2] * s)
>
>
> def div(a, s):
>     return (a[0] / s, a[1] / s, a[2] / s)
>
>
> def neg(a):
>     return (-a[0], -a[1], -a[2])
>
>
> def dot(a, b):
>     return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]
>
>
> def cross(a, b):
>     return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])
>
>
> def norm(a):
>     return math.sqrt(dot(a, a))
>
>
> def unit(a):
>     return div(a, norm(a))
>
>
> def make_frame(o, axis, ref):
>     """The same arithmetic, in the same order, as fg::make_frame: (origin, x, y, z)."""
>     z = div(axis, norm(axis))
>     r = div(ref, norm(ref))
>     c = dot(z, r)
>     xr = sub(r, mul(z, c))
>     x = div(xr, norm(xr))
>     return (o, x, cross(z, x), z)
>
>
> IDENT = ((0.0, 0.0, 0.0), X, Y, Z)
>
>
> def to_world(f, p):
>     o, x, y, z = f
>     return tuple(o[i] + p[0] * x[i] + p[1] * y[i] + p[2] * z[i] for i in range(3))
>
>
> def rotate(f, v):
>     _, x, y, z = f
>     return tuple(v[0] * x[i] + v[1] * y[i] + v[2] * z[i] for i in range(3))
>
>
> def compose(a, b):
>     """The transform "first b, then a"."""
>     return (to_world(a, b[0]), rotate(a, b[1]), rotate(a, b[2]), rotate(a, b[3]))
>
>
> def inverse(f):
>     o, x, y, z = f
>     return ((-dot(o, x), -dot(o, y), -dot(o, z)), (x[0], y[0], z[0]), (x[1], y[1], z[1]),
>             (x[2], y[2], z[2]))
>
>
> # ------------------------------------------------------------------------------------- geometry
> class Geo:
>     """A curve or a surface in millimetres: kind, placement and parameters.
>
>     `kind` is what the solid really is. `written` says how the file states it when that differs
>     (a plane written as a B-spline surface, say), and `omit` which placement directions the file
>     leaves out.
>     """
>
>     def __init__(self, kind, o, axis, ref, params=()):
>         self.kind, self.o, self.axis, self.ref = kind, o, axis, ref
>         self.params = tuple(float(p) for p in params)
>         self.written = None
>         self.omit = ''
>         self.data = None  # a B-spline curve: (degree, points, weights or None, knots)
>         if kind == 'line':
>             self.frame = (o, unit(axis), None, None)
>         else:
>             self.frame = make_frame(o, axis, ref)
>
>
> def spline_geo(degree, points, weights, knots):
>     g = Geo('b_spline', (0.0, 0.0, 0.0), Z, X)
>     g.data = (degree, [tuple(float(c) for c in p) for p in points], weights, knots)
>     return g
>
>
> def spline_point(data, t):
>     """De Boor's scheme. A parameter beyond the range continues from the curve's other end."""
>     p, pts, wts, knots = data
>     n = len(pts)
>     lo, hi = knots[p], knots[n]
>     if t > hi:
>         t -= hi - lo
>     elif t < lo:
>         t += hi - lo
>     t = min(max(t, lo), hi)
>     k = p
>     while k < n - 1 and knots[k + 1] <= t:
>         k += 1
>     while k > p and not knots[k + 1] > knots[k]:
>         k -= 1
>     w = [1.0 if wts is None else wts[k - p + j] for j in range(p + 1)]
>     d = [mul(pts[k - p + j], w[j]) for j in range(p + 1)]
>     for r in range(1, p + 1):
>         for j in range(p, r - 1, -1):
>             i = k - p + j
>             span = knots[i + p - r + 1] - knots[i]
>             a = (t - knots[i]) / span if span > 0.0 else 0.0
>             d[j] = add(mul(d[j - 1], 1.0 - a), mul(d[j], a))
>             w[j] = (1.0 - a) * w[j - 1] + a * w[j]
>     return div(d[p], w[p])
>
>
> def curve_point(c, t):
>     """By the conventions of brep/model.h. A hyperbola has the parameter tanh(u / 2)."""
>     if c.kind == 'b_spline':
>         return spline_point(c.data, t)
>     o, x, y, _ = c.frame
>     if c.kind == 'line':
>         return add(o, mul(x, t))
>     if c.kind == 'hyperbola':
>         a, b = c.params
>         return add(o, add(mul(x, a * (1.0 + t * t) / (1.0 - t * t)),
>                           mul(y, 2.0 * b * t / (1.0 - t * t))))
>     if c.kind == 'parabola':
>         f = c.params[0]
>         return add(o, add(mul(x, f * t * t), mul(y, 2.0 * f * t)))
>     a = c.params[0]
>     b = c.params[1] if c.kind == 'ellipse' else a
>     return add(o, add(mul(x, a * math.cos(t)), mul(y, b * math.sin(t))))
>
>
> def curve_tangent(c, t):
>     o, x, y, _ = c.frame
>     if c.kind == 'line':
>         return x
>     if c.kind in ('b_spline', 'hyperbola', 'parabola'):
>         h = 1e-6
>         return unit(sub(curve_point(c, t + h), curve_point(c, t - h)))
>     a = c.params[0]
>     b = c.params[1] if c.kind == 'ellipse' else a
>     return unit(add(mul(x, -a * math.sin(t)), mul(y, b * math.cos(t))))
>
>
> def curve_param(c, p):
>     """The parameter of the curve point nearest to p, by the conventions of brep/model.h."""
>     o, x, y, _ = c.frame
>     d = sub(p, o)
>     if c.kind == 'line':
>         return dot(d, x)
>     if c.kind == 'hyperbola':
>         s = dot(d, y) / c.params[1]
>         return s / (1.0 + math.sqrt(1.0 + s * s))
>     if c.kind == 'parabola':
>         return dot(d, y) / (2.0 * c.params[0])
>     a = c.params[0]
>     b = c.params[1] if c.kind == 'ellipse' else a
>     return math.atan2(dot(d, y) / b, dot(d, x) / a)
>
>
> def edge_range(c, p0, p1, same, closed):
>     t0 = curve_param(c, p0)
>     if c.kind in ('line', 'hyperbola', 'parabola'):
>         return t0, curve_param(c, p1)
>     if closed:
>         return t0, t0 + (2 * PI if same else -2 * PI)
>     t1 = curve_param(c, p1)
>     if same:
>         while t1 <= t0:
>             t1 += 2 * PI
>     else:
>         while t1 >= t0:
>             t1 -= 2 * PI
>     return t0, t1
>
>
> def surf_project(s, p):
>     """The surface point nearest to p and the surface normal there (away from the axis)."""
>     o, x, y, z = s.frame
>     d = sub(p, o)
>     h = dot(d, z)
>     if s.kind == 'plane':
>         return sub(p, mul(z, h)), z
>     if s.kind == 'sphere':
>         u = unit(d)
>         return add(o, mul(u, s.params[0])), u
>     radial = sub(d, mul(z, h))
>     rho = norm(radial)
>     u = div(radial, rho) if rho > 0.0 else x  # on the axis: the apex of a cone, from any side
>     if s.kind == 'cylinder':
>         return add(o, add(mul(z, h), mul(u, s.params[0]))), u
>     if s.kind == 'cone':
>         r, a = s.params
>         t = (rho - r) * math.sin(a) + h * math.cos(a)
>         q = add(o, add(mul(z, t * math.cos(a)), mul(u, r + t * math.sin(a))))
>         return q, sub(mul(u, math.cos(a)), mul(z, math.sin(a)))
>     if s.kind == 'torus':
>         cc = add(o, mul(u, s.params[0]))
>         w = unit(sub(p, cc))
>         return add(cc, mul(w, s.params[1])), w
>     raise ValueError(s.kind)
>
>
> # ------------------------------------------------- the same solid as a Boolean expression ("twin")
> def tw(t, p):
>     """An implicit function of the solid: negative inside. Not a distance."""
>     k = t[0]
>     if k == 'box':
>         return max(max(t[1][i] - p[i], p[i] - t[2][i]) for i in range(3))
>     if k == 'half':
>         return dot(sub(p, t[1]), t[2])
>     if k == 'sphere':
>         return norm(sub(p, t[1])) - t[2]
>     if k in ('cyl', 'cone', 'torus'):
>         d = sub(p, t[1])
>         h = dot(d, t[2])
>         rho = norm(sub(d, mul(t[2], h)))
>         if k == 'cyl':
>             return max(rho - t[3], t[4] - h, h - t[5])
>         if k == 'cone':
>             return max(rho - (t[3] + h * t[4]), t[5] - h, h - t[6])
>         return math.sqrt((rho - t[3]) ** 2 + h * h) - t[4]
>     if k == 'u':
>         return min(tw(c, p) for c in t[1:])
>     if k == 'i':
>         return max(tw(c, p) for c in t[1:])
>     if k == 'd':
>         return max(tw(t[1], p), -tw(t[2], p))
>     raise ValueError(k)
>
>
> # ---------------------------------------------------------------------------------------- solids
> class Solid:
>     def __init__(self, name, twin):
>         self.name, self.twin = name, twin
>         self.verts, self.curves, self.surfs = [], [], []
>         self.edges = []   # [curve, v0, v1, same_sense]
>         self.faces = []   # [surface, same_sense, loops]; a loop: [(edge, forward)...] or ('v', vertex)
>         self.shells = []  # (faces, is_void). Empty: one outer shell with every face
>         self.wrap = {}    # edge -> how its curve is wrapped in the file
>         self.bound_reversed = set()  # (face, loop): written the other way round with orientation .F.
>         self.dangling_face = None    # this face's surface reference is written as #99999
>         self.tips = []    # points a face reaches with no vertex or edge there: they count for the box
>         self.ranges = {}  # edge -> (t0, t1) on a B-spline curve, where the model says it
>         self.gap = 1e-9   # how far an edge may lie from its faces: more for a fitted curve
>
>     def v(self, p):
>         self.verts.append(tuple(float(c) for c in p))
>         return len(self.verts) - 1
>
>     def _c(self, g):
>         self.curves.append(g)
>         return len(self.curves) - 1
>
>     def _s(self, g):
>         self.surfs.append(g)
>         return len(self.surfs) - 1
>
>     def line(self, p, d):
>         return self._c(Geo('line', p, d, None))
>
>     def circle(self, c, axis, ref, r):
>         return self._c(Geo('circle', c, axis, ref, (r,)))
>
>     def ellipse(self, c, axis, ref, a, b):
>         return self._c(Geo('ellipse', c, axis, ref, (a, b)))
>
>     def hyperbola(self, c, axis, ref, a, b):
>         return self._c(Geo('hyperbola', c, axis, ref, (a, b)))
>
>     def parabola(self, c, axis, ref, focal):
>         return self._c(Geo('parabola', c, axis, ref, (focal,)))
>
>     def spline(self, degree, points, weights, knots):
>         return self._c(spline_geo(degree, points, weights, knots))
>
>     def range_of(self, ei):
>         """Where edge number ei runs on its curve."""
>         if ei in self.ranges:
>             return self.ranges[ei]
>         c, v0, v1, same = self.edges[ei]
>         return edge_range(self.curves[c], self.verts[v0], self.verts[v1], same, v0 == v1)
>
>     def plane(self, o, n, ref):
>         return self._s(Geo('plane', o, n, ref))
>
>     def cyl(self, o, axis, ref, r):
>         return self._s(Geo('cylinder', o, axis, ref, (r,)))
>
>     def cone(self, o, axis, ref, r, a):
>         return self._s(Geo('cone', o, axis, ref, (r, a)))
>
>     def sphere(self, c, axis, ref, r):
>         return self._s(Geo('sphere', c, axis, ref, (r,)))
>
>     def torus(self, c, axis, ref, big, small):
>         return self._s(Geo('torus', c, axis, ref, (big, small)))
>
>     def e(self, curve, v0, v1, same=True):
>         self.edges.append([curve, v0, v1, same])
>         return len(self.edges) - 1
>
>     def seg(self, v0, v1):
>         """A straight edge from v0 to v1."""
>         return self.e(self.line(self.verts[v0], unit(sub(self.verts[v1], self.verts[v0]))), v0, v1)
>
>     def f(self, surf, same, loops):
>         self.faces.append([surf, same, [list(l) if l[0] != 'v' else l for l in loops]])
>         return len(self.faces) - 1
>
>     def all_shells(self):
>         return self.shells if self.shells else [(list(range(len(self.faces))), False)]
>
>     def ends(self, coedge):
>         """Start and end vertex of one use of an edge."""
>         e, fwd = coedge
>         _, v0, v1, _ = self.edges[e]
>         return (v0, v1) if fwd else (v1, v0)
>
>
> def reversed_loop(loop):
>     if loop[0] == 'v':
>         return loop
>     return [(e, not fwd) for (e, fwd) in reversed(loop)]
>
>
> def shell_stats(s, faces):
>     """Counts and defects of one shell, found here without reference to the C++ reader."""
>     uses = {}
>     verts, loops, open_loops = set(), 0, 0
>     parent = {f: f for f in faces}
>
>     def find(a):
>         while parent[a] != a:
>             a = parent[a]
>         return a
>
>     first_face = {}
>     for f in faces:
>         for loop in s.faces[f][2]:
>             loops += 1
>             if loop[0] == 'v':
>                 verts.add(loop[1])
>                 continue
>             for ce in loop:
>                 uses.setdefault(ce[0], []).append(ce[1])
>                 a, b = s.ends(ce)
>                 verts.update((a, b))
>                 if ce[0] in first_face:
>                     parent[find(f)] = find(first_face[ce[0]])
>                 else:
>                     first_face[ce[0]] = f
>             if any(s.ends(loop[k])[1] != s.ends(loop[(k + 1) % len(loop)])[0]
>                    for k in range(len(loop))):
>                 open_loops += 1
>     boundary = sum(1 for u in uses.values() if len(u) == 1)
>     nonmanifold = sum(1 for u in uses.values() if len(u) > 2)
>     misoriented = sum(1 for u in uses.values() if len(u) == 2 and u[0] == u[1])
>     comps = len({find(f) for f in faces})
>     closed = not (open_loops or boundary or nonmanifold or misoriented)
>     chi = len(verts) - len(uses) + 2 * len(faces) - loops
>     genus = -1
>     if closed and (2 * comps - chi) % 2 == 0 and 2 * comps - chi >= 0:
>         genus = (2 * comps - chi) // 2
>     return dict(v=len(verts), e=len(uses), f=len(faces), l=loops, open_loops=open_loops,
>                 boundary=boundary, nonmanifold=nonmanifold, misoriented=misoriented,
>                 closed=closed, genus=genus)
>
>
> def check_solid(s, genus):
>     """Asserts that the model is a valid, outward-oriented boundary of its twin."""
>     tol = 1e-9
>     for ei, (c, v0, v1, same) in enumerate(s.edges):
>         g = s.curves[c]
>         t0, t1 = s.range_of(ei)
>         assert norm(sub(curve_point(g, t0), s.verts[v0])) < tol, (s.name, 'edge start', ei)
>         assert norm(sub(curve_point(g, t1), s.verts[v1])) < tol, (s.name, 'edge end', ei)
>         if g.kind in ('hyperbola', 'parabola', 'b_spline'):
>             assert (t1 > t0) == same, (s.name, 'edge direction', ei)
>     face_of = {}
>     for fi, (_, _, loops) in enumerate(s.faces):
>         for loop in loops:
>             if loop[0] != 'v':
>                 for ce in loop:
>                     face_of.setdefault(ce[0], []).append(fi)
>     total_genus = 0
>     for faces, _ in s.all_shells():
>         st = shell_stats(s, faces)
>         assert st['closed'], (s.name, st)
>         total_genus += st['genus']
>     assert total_genus == genus, (s.name, total_genus)
>     step, eps = 0.05, 0.02
>     for fi, (si, fsame, loops) in enumerate(s.faces):
>         surf = s.surfs[si]
>         for loop in loops:
>             if loop[0] == 'v':
>                 q, n = surf_project(surf, s.verts[loop[1]])
>                 assert norm(sub(q, s.verts[loop[1]])) < tol, (s.name, 'vertex loop')
>                 continue
>             for (e, fwd) in loop:
>                 c, v0, v1, same = s.edges[e]
>                 g = s.curves[c]
>                 t0, t1 = s.range_of(e)
>                 for k in range(65):
>                     p = curve_point(g, t0 + (t1 - t0) * k / 64.0)
>                     q, _ = surf_project(surf, p)
>                     assert norm(sub(q, p)) < s.gap, (s.name, 'edge off surface', fi, e)
>                 for k in (1, 2, 3):
>                     t = t0 + (t1 - t0) * k / 4.0
>                     p = curve_point(g, t)
>                     d = curve_tangent(g, t)
>                     if (t1 < t0) != (not fwd):
>                         d = neg(d)
>                     _, n = surf_project(surf, p)
>                     if not fsame:
>                         n = neg(n)
>                     left = unit(cross(n, d))
>                     q, nq = surf_project(surf, add(p, mul(left, step)))
>                     if not fsame:
>                         nq = neg(nq)
>                     where = (s.name, 'face', fi, 'edge', e)
>                     assert abs(tw(s.twin, q)) < tol, where + ('the face is not on the left',)
>                     assert tw(s.twin, add(q, mul(nq, eps))) > 1e-7, where + ('normal points in',)
>                     assert tw(s.twin, sub(q, mul(nq, eps))) < -1e-7, where + ('no material',)
>                     others = [o for o in face_of[e] if o != fi]
>                     if others and s.faces[others[0]][0] != si:
>                         q2, _ = surf_project(surf, sub(p, mul(left, step)))
>                         assert abs(tw(s.twin, q2)) > 1e-7, where + ('face on both sides',)
>
>
> # -------------------------------------------------------------------------------------- models
> def box_solid(name, lo, hi):
>     s = Solid(name, ('box', lo, hi))
>     ax = [X, Y, Z]
>     vid = {}
>     for i in (0, 1):
>         for j in (0, 1):
>             for k in (0, 1):
>                 vid[(i, j, k)] = s.v((hi[0] if i else lo[0], hi[1] if j else lo[1],
>                                       hi[2] if k else lo[2]))
>     eid = {}
>     for a in range(3):
>         b, c = (a + 1) % 3, (a + 2) % 3
>         for sb in (0, 1):
>             for sc in (0, 1):
>                 b0 = [0, 0, 0]
>                 b0[b], b0[c] = sb, sc
>                 b1 = list(b0)
>                 b1[a] = 1
>                 v0, v1 = vid[tuple(b0)], vid[tuple(b1)]
>                 eid[(v0, v1)] = s.e(s.line(s.verts[v0], ax[a]), v0, v1)
>     for a in range(3):
>         b, c = (a + 1) % 3, (a + 2) % 3
>         for side in (0, 1):
>             seq = [(0, 0), (1, 0), (1, 1), (0, 1)]
>             if side == 0:
>                 seq.reverse()
>             vs = []
>             for (sb, sc) in seq:
>                 bits = [0, 0, 0]
>                 bits[a], bits[b], bits[c] = side, sb, sc
>                 vs.append(vid[tuple(bits)])
>             loop = []
>             for n in range(4):
>                 u, w = vs[n], vs[(n + 1) % 4]
>                 loop.append((eid[(u, w)], True) if (u, w) in eid else (eid[(w, u)], False))
>             nrm = tuple((1.0 if side else -1.0) if q == a else 0.0 for q in range(3))
>             s.f(s.plane(s.verts[vs[0]], nrm, ax[b]), True, [loop])
>     return s
>
>
> def cylinder_solid(name, c0, r, h, seam=True):
>     top = add(c0, mul(Z, h))
>     s = Solid(name, ('cyl', c0, Z, r, 0.0, h))
>     vb, vt = s.v(add(c0, mul(X, r))), s.v(add(top, mul(X, r)))
>     eb = s.e(s.circle(c0, Z, X, r), vb, vb)
>     et = s.e(s.circle(top, Z, X, r), vt, vt)
>     # The bottom is written as a plane that looks up, used the other way round.
>     s.f(s.plane(c0, Z, X), False, [[(eb, False)]])
>     side = s.cyl(c0, Z, X, r)
>     if seam:
>         es = s.seg(vb, vt)
>         s.f(side, True, [[(eb, True), (es, True), (et, False), (es, False)]])
>     else:
>         s.f(side, True, [[(eb, True)], [(et, False)]])
>     s.f(s.plane(top, Z, X), True, [[(et, True)]])
>     return s
>
>
> def frustum_solid(name, c0, r0, r1, h):
>     top = add(c0, mul(Z, h))
>     tan_a = (r1 - r0) / h
>     s = Solid(name, ('cone', c0, Z, r0, tan_a, 0.0, h))
>     vb, vt = s.v(add(c0, mul(X, r0))), s.v(add(top, mul(X, r1)))
>     eb = s.e(s.circle(c0, Z, X, r0), vb, vb)
>     et = s.e(s.circle(top, Z, X, r1), vt, vt)
>     es = s.seg(vb, vt)
>     s.f(s.plane(c0, neg(Z), X), True, [[(eb, False)]])
>     s.f(s.cone(c0, Z, X, r0, math.atan(tan_a)), True,
>         [[(eb, True), (es, True), (et, False), (es, False)]])
>     s.f(s.plane(top, Z, X), True, [[(et, True)]])
>     return s
>
>
> def cone_apex_solid(name, c0, r0, h):
>     apex = add(c0, mul(Z, h))
>     tan_a = r0 / h
>     # Seen along its own axis, which points down, the cone widens.
>     s = Solid(name, ('cone', c0, neg(Z), r0, tan_a, -h, 0.0))
>     vb, va = s.v(add(c0, mul(X, r0))), s.v(apex)
>     eb = s.e(s.circle(c0, Z, X, r0), vb, vb)
>     es = s.seg(vb, va)
>     s.f(s.plane(c0, neg(Z), X), True, [[(eb, False)]])
>     s.f(s.cone(c0, neg(Z), X, r0, math.atan(tan_a)), True, [[(eb, True), (es, True), (es, False)]])
>     return s
>
>
> def cone_bare_apex_solid(name, c0, r0, h):
>     """The same cone with nothing at its apex: the side face has the base circle as its only
>     boundary and runs up to the apex. Some exporters write a cone this way."""
>     tan_a = r0 / h
>     s = Solid(name, ('cone', c0, neg(Z), r0, tan_a, -h, 0.0))
>     vb = s.v(add(c0, mul(X, r0)))
>     eb = s.e(s.circle(c0, Z, X, r0), vb, vb)
>     s.f(s.plane(c0, neg(Z), X), True, [[(eb, False)]])
>     s.f(s.cone(c0, neg(Z), X, r0, math.atan(tan_a)), True, [[(eb, True)]])
>     s.tips.append(add(c0, mul(Z, h)))
>     return s
>
>
> def sphere_solid(name, c, r, vertex_loop=False):
>     s = Solid(name, ('sphere', c, r))
>     vn = s.v(add(c, mul(Z, r)))
>     if vertex_loop:
>         f = s.f(s.sphere(c, Z, X, r), True, [('v', vn)])
>         s.surfs[s.faces[f][0]].omit = 'both'
>         return s
>     vs = s.v(sub(c, mul(Z, r)))
>     es = s.e(s.circle(c, neg(Y), X, r), vs, vn)  # the meridian in the xz plane, south to north
>     s.f(s.sphere(c, Z, X, r), True, [[(es, True), (es, False)]])
>     return s
>
>
> def torus_solid(name, c, big, small):
>     s = Solid(name, ('torus', c, Z, big, small))
>     v = s.v(add(c, mul(X, big + small)))
>     ea = s.e(s.circle(c, Z, X, big + small), v, v)
>     eb = s.e(s.circle(add(c, mul(X, big)), neg(Y), X, small), v, v)
>     s.f(s.torus(c, Z, X, big, small), True, [[(ea, True), (eb, True), (ea, False), (eb, False)]])
>     return s
>
>
> def cut_cylinder_solid(name, c0, r, h, phi):
>     pc = add(c0, mul(Z, h))
>     n = (math.sin(phi), 0.0, math.cos(phi))
>     major = (math.cos(phi), 0.0, -math.sin(phi))
>     s = Solid(name, ('i', ('cyl', c0, Z, r, 0.0, 10.0 * h), ('half', pc, n)))
>     vb = s.v(add(c0, mul(X, r)))
>     vt = s.v(add(c0, (r, 0.0, h - r * math.tan(phi))))
>     eb = s.e(s.circle(c0, Z, X, r), vb, vb)
>     ee = s.e(s.ellipse(pc, n, major, r / math.cos(phi), r), vt, vt)
>     es = s.seg(vb, vt)
>     s.f(s.plane(c0, neg(Z), X), True, [[(eb, False)]])
>     s.f(s.cyl(c0, Z, X, r), True, [[(eb, True), (es, True), (ee, False), (es, False)]])
>     # The file gives this plane a reference direction that is not perpendicular to its normal.
>     s.f(s.plane(pc, n, X), True, [[(ee, True)]])
>     return s
>
>
> def rounded_cylinder_solid(name, rc, h, rho):
>     mid, top = (0.0, 0.0, h - rho), (0.0, 0.0, h)
>     o = (0.0, 0.0, 0.0)
>     s = Solid(name, ('u', ('cyl', o, Z, rc, 0.0, h - rho), ('cyl', o, Z, rc - rho, 0.0, h),
>                      ('torus', mid, Z, rc - rho, rho)))
>     v0, v1, v2 = s.v((rc, 0.0, 0.0)), s.v((rc, 0.0, h - rho)), s.v((rc - rho, 0.0, h))
>     eb = s.e(s.circle(o, Z, X, rc), v0, v0)
>     em = s.e(s.circle(mid, Z, X, rc), v1, v1)
>     et = s.e(s.circle(top, Z, X, rc - rho), v2, v2)
>     s1 = s.seg(v0, v1)
>     s2 = s.e(s.circle((rc - rho, 0.0, h - rho), neg(Y), X, rho), v1, v2)  # a quarter circle
>     s.f(s.plane(o, neg(Z), X), True, [[(eb, False)]])
>     s.f(s.cyl(o, Z, X, rc), True, [[(eb, True), (s1, True), (em, False), (s1, False)]])
>     s.f(s.torus(mid, Z, X, rc - rho, rho), True,
>         [[(em, True), (s2, True), (et, False), (s2, False)]])
>     s.f(s.plane(top, Z, X), True, [[(et, True)]])
>     return s
>
>
> def torus_piece_solid(name, c, big, small, a0, a1):
>     """A small piece of a ring, as a rounded edge has it: the quarter of the tube that faces the
>     axis and down, between two planes through the axis at the angles a0 < a1. Its torus face is
>     bounded in both of the torus's angles, and by no whole circle."""
>     u = lambda a: (math.cos(a), math.sin(a), 0.0)   # away from the axis
>     t = lambda a: (-math.sin(a), math.cos(a), 0.0)  # the way the angle grows
>     s = Solid(name, ('i', ('torus', c, Z, big, small), ('half', c, Z),
>                      ('cyl', c, Z, big, -10.0 * small, 10.0 * small),
>                      ('half', c, neg(t(a0))), ('half', c, t(a1))))
>     low = sub(c, mul(Z, small))
>     vc = [s.v(add(c, mul(u(a), big))) for a in (a0, a1)]           # on the tube's centre line
>     vi = [s.v(add(c, mul(u(a), big - small))) for a in (a0, a1)]   # nearest to the axis
>     vb = [s.v(add(low, mul(u(a), big))) for a in (a0, a1)]         # lowest
>     ec = s.e(s.circle(c, Z, X, big), vc[0], vc[1])
>     ei = s.e(s.circle(c, Z, X, big - small), vi[0], vi[1])
>     eb = s.e(s.circle(low, Z, X, big), vb[0], vb[1])
>     li = [s.seg(vc[k], vi[k]) for k in (0, 1)]
>     lb = [s.seg(vc[k], vb[k]) for k in (0, 1)]
>     # A quarter of the tube's circle, from the point nearest to the axis down to the lowest.
>     ta = [s.e(s.circle(s.verts[vc[k]], neg(t(a)), u(a), small), vi[k], vb[k])
>           for k, a in ((0, a0), (1, a1))]
>     s.f(s.torus(c, Z, X, big, small), True,
>         [[(ei, True), (ta[1], True), (eb, False), (ta[0], False)]])
>     s.f(s.plane(c, Z, X), True, [[(ec, True), (li[1], True), (ei, False), (li[0], False)]])
>     s.f(s.cyl(c, Z, X, big), True, [[(eb, True), (lb[1], False), (ec, False), (lb[0], True)]])
>     s.f(s.plane(s.verts[vc[0]], neg(t(a0)), u(a0)), True,
>         [[(li[0], True), (ta[0], True), (lb[0], False)]])
>     s.f(s.plane(s.verts[vc[1]], t(a1), u(a1)), True,
>         [[(lb[1], True), (ta[1], False), (li[1], False)]])
>     return s
>
>
> def bracket_solid(name):
>     """A bent plate: two legs joined by a bend, one hole through each leg. Genus 2."""
>     t, rf, w, l1, l2 = 4.0, 3.0, 24.0, 40.0, 32.0
>     c = t + rf
>     big = 1000.0
>     hx, hy, rh1 = 26.0, 12.0, 4.0   # hole through the horizontal leg, along z
>     hz, hy2, rh2 = 21.0, 12.0, 3.5  # hole through the vertical leg, along x
>     axis_o = (c, 0.0, c)
>     profile = ('i', ('u', ('box', (0.0, 0.0, 0.0), (l1, w, t)), ('box', (0.0, 0.0, 0.0), (t, w, l2)),
>                      ('d', ('box', (0.0, 0.0, 0.0), (c, w, c)), ('cyl', axis_o, Y, rf, -big, big))),
>                ('u', ('half', (c, 0.0, 0.0), neg(X)), ('half', (0.0, 0.0, c), neg(Z)),
>                 ('cyl', axis_o, Y, c, -big, big)))
>     twin = ('d', ('d', profile, ('cyl', (hx, hy, 0.0), Z, rh1, -big, big)),
>             ('cyl', (0.0, hy2, hz), X, rh2, -big, big))
>     s = Solid(name, twin)
>     pts = [(c, 0.0), (l1, 0.0), (l1, t), (c, t), (t, c), (t, l2), (0.0, l2), (0.0, c)]
>     arcs = {3: (rf, False), 7: (c, True)}  # profile edge -> (radius, runs with its circle)
>     va = [s.v((x, 0.0, z)) for (x, z) in pts]
>     vb = [s.v((x, w, z)) for (x, z) in pts]
>     ea, eb = [], []
>     for k in range(8):
>         n = (k + 1) % 8
>         for (vs, ys, out) in ((va, 0.0, ea), (vb, w, eb)):
>             if k in arcs:
>                 r, same = arcs[k]
>                 out.append(s.e(s.circle((c, ys, c), neg(Y), X, r), vs[k], vs[n], same))
>             else:
>                 out.append(s.seg(vs[k], vs[n]))
>     ey = [s.seg(va[k], vb[k]) for k in range(8)]
>     lateral = []
>     for k in range(8):
>         n = (k + 1) % 8
>         loop = [(ey[k], True), (eb[k], True), (ey[n], False), (ea[k], False)]
>         if k in arcs:
>             r, convex = arcs[k]
>             lateral.append(s.f(s.cyl(axis_o, Y, X, r), convex, [loop]))
>         else:
>             d = unit(sub(s.verts[va[n]], s.verts[va[k]]))
>             lateral.append(s.f(s.plane(s.verts[va[k]], cross(Y, d), Y), True, [loop]))
>     s.f(s.plane((0.0, 0.0, 0.0), neg(Y), X), True, [[(ea[k], True) for k in range(8)]])
>     s.f(s.plane((0.0, w, 0.0), Y, X), True, [[(eb[k], False) for k in reversed(range(8))]])
>     # Hole 1: one cylindrical face with a seam.
>     h1b, h1t = s.v((hx + rh1, hy, 0.0)), s.v((hx + rh1, hy, t))
>     c1b = s.e(s.circle((hx, hy, 0.0), Z, X, rh1), h1b, h1b)
>     c1t = s.e(s.circle((hx, hy, t), Z, X, rh1), h1t, h1t)
>     seam = s.seg(h1b, h1t)
>     s.f(s.cyl((hx, hy, 0.0), Z, X, rh1), False,
>         [[(seam, True), (c1t, True), (seam, False), (c1b, False)]])
>     s.faces[lateral[0]][2].append([(c1b, True)])   # bottom of the horizontal leg, normal -z
>     s.faces[lateral[2]][2].append([(c1t, False)])  # its top, normal +z
>     s.bound_reversed.add((lateral[0], 1))
>     # Hole 2: two half cylinders.
>     a0, a1 = s.v((0.0, hy2 + rh2, hz)), s.v((0.0, hy2 - rh2, hz))
>     b0, b1 = s.v((t, hy2 + rh2, hz)), s.v((t, hy2 - rh2, hz))
>     ca = s.circle((0.0, hy2, hz), X, Y, rh2)
>     cb = s.circle((t, hy2, hz), X, Y, rh2)
>     a_up, a_dn = s.e(ca, a0, a1), s.e(ca, a1, a0)
>     b_up, b_dn = s.e(cb, b0, b1), s.e(cb, b1, b0)
>     q0, q1 = s.seg(a0, b0), s.seg(a1, b1)
>     hole2 = s.cyl((0.0, hy2, hz), X, Y, rh2)
>     s.f(hole2, False, [[(q0, True), (b_up, True), (q1, False), (a_up, False)]])
>     s.f(hole2, False, [[(q1, True), (b_dn, True), (q0, False), (a_dn, False)]])
>     s.faces[lateral[6]][2].append([(a_up, True), (a_dn, True)])    # outer side, normal -x
>     s.faces[lateral[4]][2].append([(b_dn, False), (b_up, False)])  # inner side, normal +x
>     return s
>
>
> def plate_features_solid(name, size, features):
>     """A plate from (0, 0, 0) to `size` with round features on its top, each about an axis along z.
>     What each feature is, is known here, which is what the recogniser of round features is tested
>     against (docs/specs/PHASE_1_5.md, #23). A feature is a tuple:
>       ('hole', x, y, r)                 a hole through the plate, its wall one face with a seam
>       ('hole2', x, y, r)                the same with its wall in two halves
>       ('blind', x, y, r, depth)         a hole with a flat floor
>       ('csk', x, y, r, r_top)           a through hole with a countersink of 90 degrees
>       ('cbore', x, y, r, r_big, depth)  a through hole with a counterbore
>       ('drill', x, y, r, depth, tip)    a hole that ends in a cone with its apex `tip` deeper
>       ('boss', x, y, r, h)              a round boss standing on the top
>       ('pin2', x, y, r, h)              the same with its wall in two halves
>     Its genus is the number of features that go through."""
>     lo, (length, width, t) = (0.0, 0.0, 0.0), size
>     s = box_solid(name, lo, size)
>     bottom, top = 4, 5  # box_solid makes its faces in this order: -x, +x, -y, +y, -z, +z
>     cuts, adds = [], []
>
>     def ring(c, r):
>         v = s.v(add(c, mul(X, r)))
>         return s.e(s.circle(c, Z, X, r), v, v), v
>
>     def wall(surf, material, below, above):
>         """One face between two rings, with a seam."""
>         (e0, v0), (e1, v1) = below, above
>         seam = s.seg(v0, v1)
>         if material:
>             s.f(surf, True, [[(e0, True), (seam, True), (e1, False), (seam, False)]])
>         else:
>             s.f(surf, False, [[(seam, True), (e1, True), (seam, False), (e0, False)]])
>
>     def halves(c0, c1, r):
>         """The two rings of a wall in two halves: each ring is two edges."""
>         a0, a1 = s.v(add(c0, mul(X, r))), s.v(sub(c0, mul(X, r)))
>         b0, b1 = s.v(add(c1, mul(X, r))), s.v(sub(c1, mul(X, r)))
>         ca, cb = s.circle(c0, Z, X, r), s.circle(c1, Z, X, r)
>         a_up, a_dn = s.e(ca, a0, a1), s.e(ca, a1, a0)
>         b_up, b_dn = s.e(cb, b0, b1), s.e(cb, b1, b0)
>         return a_up, a_dn, b_up, b_dn, s.seg(a0, b0), s.seg(a1, b1)
>
>     for f in features:
>         kind, x, y, r = f[0], f[1], f[2], f[3]
>         at = lambda z: (x, y, z)
>         if kind == 'hole':
>             below, above = ring(at(0.0), r), ring(at(t), r)
>             wall(s.cyl(at(0.0), Z, X, r), False, below, above)
>             s.faces[bottom][2].append([(below[0], True)])
>             s.faces[top][2].append([(above[0], False)])
>             cuts.append(('cyl', at(0.0), Z, r, -1.0, t + 1.0))
>         elif kind == 'hole2':
>             a_up, a_dn, b_up, b_dn, q0, q1 = halves(at(0.0), at(t), r)
>             surf = s.cyl(at(0.0), Z, X, r)
>             s.f(surf, False, [[(q0, True), (b_up, True), (q1, False), (a_up, False)]])
>             s.f(surf, False, [[(q1, True), (b_dn, True), (q0, False), (a_dn, False)]])
>             s.faces[bottom][2].append([(a_up, True), (a_dn, True)])
>             s.faces[top][2].append([(b_dn, False), (b_up, False)])
>             cuts.append(('cyl', at(0.0), Z, r, -1.0, t + 1.0))
>         elif kind == 'blind':
>             depth = f[4]
>             below, above = ring(at(t - depth), r), ring(at(t), r)
>             wall(s.cyl(at(t - depth), Z, X, r), False, below, above)
>             s.f(s.plane(at(t - depth), Z, X), True, [[(below[0], True)]])
>             s.faces[top][2].append([(above[0], False)])
>             cuts.append(('cyl', at(t - depth), Z, r, 0.0, depth + 1.0))
>         elif kind == 'csk':
>             r_top = f[4]
>             deep = r_top - r  # 90 degrees between the walls of the cone: it widens by its height
>             below, neck, above = ring(at(0.0), r), ring(at(t - deep), r), ring(at(t), r_top)
>             wall(s.cyl(at(0.0), Z, X, r), False, below, neck)
>             wall(s.cone(at(t - deep), Z, X, r, math.atan(1.0)), False, neck, above)
>             s.faces[bottom][2].append([(below[0], True)])
>             s.faces[top][2].append([(above[0], False)])
>             cuts.append(('cyl', at(0.0), Z, r, -1.0, t + 1.0))
>             cuts.append(('cone', at(t - deep), Z, r, 1.0, 0.0, deep + 1.0))
>         elif kind == 'cbore':
>             r_big, depth = f[4], f[5]
>             below, neck = ring(at(0.0), r), ring(at(t - depth), r)
>             step, above = ring(at(t - depth), r_big), ring(at(t), r_big)
>             wall(s.cyl(at(0.0), Z, X, r), False, below, neck)
>             s.f(s.plane(at(t - depth), Z, X), True, [[(step[0], True)], [(neck[0], False)]])
>             wall(s.cyl(at(t - depth), Z, X, r_big), False, step, above)
>             s.faces[bottom][2].append([(below[0], True)])
>             s.faces[top][2].append([(above[0], False)])
>             cuts.append(('cyl', at(0.0), Z, r, -1.0, t + 1.0))
>             cuts.append(('cyl', at(t - depth), Z, r_big, 0.0, depth + 1.0))
>         elif kind == 'drill':
>             depth, tip = f[4], f[5]
>             below, above = ring(at(t - depth), r), ring(at(t), r)
>             wall(s.cyl(at(t - depth), Z, X, r), False, below, above)
>             apex = s.v(at(t - depth - tip))
>             line = s.seg(below[1], apex)
>             # The cone widens upwards from its apex: its frame sits at the ring.
>             s.f(s.cone(at(t - depth), Z, X, r, math.atan(r / tip)), False,
>                 [[(line, False), (below[0], True), (line, True)]])
>             s.faces[top][2].append([(above[0], False)])
>             cuts.append(('cyl', at(t - depth), Z, r, 0.0, depth + 1.0))
>             cuts.append(('cone', at(t - depth), Z, r, r / tip, -tip, 0.0))
>         elif kind == 'boss':
>             h = f[4]
>             below, above = ring(at(t), r), ring(at(t + h), r)
>             wall(s.cyl(at(t), Z, X, r), True, below, above)
>             s.f(s.plane(at(t + h), Z, X), True, [[(above[0], True)]])
>             s.faces[top][2].append([(below[0], False)])
>             adds.append(('cyl', at(t), Z, r, -1.0, h))  # from inside the plate: no seam
>         elif kind == 'pin2':
>             h = f[4]
>             a_up, a_dn, b_up, b_dn, q0, q1 = halves(at(t), at(t + h), r)
>             surf = s.cyl(at(t), Z, X, r)
>             s.f(surf, True, [[(a_up, True), (q1, True), (b_up, False), (q0, False)]])
>             s.f(surf, True, [[(a_dn, True), (q0, True), (b_dn, False), (q1, False)]])
>             s.f(s.plane(at(t + h), Z, X), True, [[(b_up, True), (b_dn, True)]])
>             s.faces[top][2].append([(a_dn, False), (a_up, False)])
>             adds.append(('cyl', at(t), Z, r, -1.0, h))  # from inside the plate: no seam
>         else:
>             raise ValueError(kind)
>     body = ('u', ('box', lo, size)) + tuple(adds)
>     s.twin = ('d', body, ('u',) + tuple(cuts)) if cuts else body
>     return s
>
>
> # The features of plate_features.stp, in the order of its faces. tests/recognise_test.cpp holds the
> # same list: what the recogniser must find there.
> PLATE_FEATURES = [
>     ('hole', 12.0, 12.0, 3.0),
>     ('hole2', 30.0, 12.0, 4.0),
>     ('blind', 48.0, 12.0, 3.5, 6.0),
>     ('csk', 66.0, 12.0, 2.5, 5.0),
>     ('cbore', 12.0, 34.0, 2.75, 5.0, 4.0),
>     ('drill', 30.0, 34.0, 3.0, 5.0, 1.5),
>     ('boss', 48.0, 34.0, 4.0, 6.0),
>     ('pin2', 66.0, 34.0, 2.0, 8.0),
> ]
>
>
> def box_void_solid(name):
>     lo, hi, c, r = (0.0, 0.0, 0.0), (30.0, 30.0, 30.0), (15.0, 15.0, 15.0), 8.0
>     s = box_solid(name, lo, hi)
>     s.twin = ('d', ('box', lo, hi), ('sphere', c, r))
>     vs, vn = s.v(sub(c, mul(Z, r))), s.v(add(c, mul(Z, r)))
>     es = s.e(s.circle(c, neg(Y), X, r), vs, vn)
>     f = s.f(s.sphere(c, Z, X, r), False, [[(es, True), (es, False)]])
>     s.shells = [(list(range(6)), False), ([f], True)]
>     return s
>
>
> def overlapping_boxes_solid(name, lo, hi, by):
>     """A box and a copy of it moved by `by`, in one shell. The shell is closed and every edge has
>     two faces, so the reader sees a sound file, but the surface passes through itself: the C++
>     side reads it as one body (face_set.crossing). It has no twin."""
>     s = box_solid(name, lo, hi)
>     t = box_solid(name, add(lo, by), add(hi, by))
>     nv, nc, ns, ne = len(s.verts), len(s.curves), len(s.surfs), len(s.edges)
>     s.verts += t.verts
>     s.curves += t.curves
>     s.surfs += t.surfs
>     s.edges += [[c + nc, v0 + nv, v1 + nv, same] for (c, v0, v1, same) in t.edges]
>     s.faces += [[g + ns, same, [[(e + ne, fwd) for (e, fwd) in loop] for loop in loops]]
>                 for (g, same, loops) in t.faces]
>     s.twin = None
>     return s
>
>
> def sphere_cap_solid(name):
>     """The part of a ball above a plane: a face of a sphere bounded by one circle, with no seam."""
>     c, r, d = (3.0, -2.0, 1.0), 10.0, 6.0
>     rc = math.sqrt(r * r - d * d)  # 8
>     pc = add(c, mul(Z, d))
>     s = Solid(name, ('i', ('sphere', c, r), ('half', pc, neg(Z))))
>     v = s.v(add(pc, mul(X, rc)))
>     e = s.e(s.circle(pc, Z, X, rc), v, v)
>     s.f(s.sphere(c, Z, X, r), True, [[(e, True)]])
>     s.f(s.plane(pc, neg(Z), X), True, [[(e, False)]])
>     return s
>
>
> def wedge_solid(name):
>     """What a cylinder lying on a slab leaves beside the line where the two touch. Along that
>     line the slab's face and the cylinder's face fold onto each other: their outward normals are
>     opposite there, so the edge has no side of its own. Sizes 6, 8, 10, so every vertex is exact."""
>     r, w, x1 = 10.0, 20.0, 8.0
>     z1 = r - math.sqrt(r * r - x1 * x1)  # 4
>     axis_o = (0.0, 0.0, r)
>     s = Solid(name, ('d', ('box', (0.0, 0.0, 0.0), (x1, w, r)),
>                      ('cyl', axis_o, Y, r, -1000.0, 1000.0)))
>     a = [s.v((0.0, y, 0.0)) for y in (0.0, w)]
>     b = [s.v((x1, y, 0.0)) for y in (0.0, w)]
>     c = [s.v((x1, y, z1)) for y in (0.0, w)]
>     ab = [s.seg(a[k], b[k]) for k in (0, 1)]
>     bc = [s.seg(b[k], c[k]) for k in (0, 1)]
>     ac = [s.e(s.circle((0.0, y, r), neg(Y), X, r), a[k], c[k]) for k, y in ((0, 0.0), (1, w))]
>     aa, bb, cc = s.seg(a[0], a[1]), s.seg(b[0], b[1]), s.seg(c[0], c[1])
>     s.f(s.plane((0.0, 0.0, 0.0), neg(Z), X), True,
>         [[(aa, True), (ab[1], True), (bb, False), (ab[0], False)]])
>     s.f(s.plane((x1, 0.0, 0.0), X, Y), True,
>         [[(bb, True), (bc[1], True), (cc, False), (bc[0], False)]])
>     s.f(s.cyl(axis_o, Y, X, r), False, [[(ac[0], True), (cc, True), (ac[1], False), (aa, False)]])
>     s.f(s.plane((0.0, 0.0, 0.0), neg(Y), X), True, [[(ab[0], True), (bc[0], True), (ac[0], False)]])
>     s.f(s.plane((0.0, w, 0.0), Y, X), True, [[(ac[1], True), (bc[1], False), (ab[1], False)]])
>     return s
>
>
> def fitted_closed_spline(point, slope, n):
>     """A closed cubic B-spline curve through n points of a closed curve, with the curve's own
>     slopes there. `point(a)` and `slope(a)` give the curve and its derivative for a from 0 to 1.
>     Between the n points the result is close to the curve and not on it. Knots 0, 1, ... n."""
>     pts = []
>     for i in range(n):
>         a0, a1 = i / float(n), ((i + 1) % n) / float(n)
>         p0, p1 = point(a0), point(a1)
>         pts += [p0, add(p0, div(slope(a0), 3.0 * n)), sub(p1, div(slope(a1), 3.0 * n))]
>     pts.append(pts[0])
>     knots = [0.0] * 4 + [float(i) for i in range(1, n) for _ in range(3)] + [float(n)] * 4
>     return 3, pts, None, knots
>
>
> def circle_as_spline(c, r, elevate=0):
>     """The circle of radius r about c, level, as a closed B-spline curve with weights that starts
>     at +x: four quarter arcs of degree 2, each written `elevate` degrees higher than it needs.
>     Knots 0 to 4. Every form is the circle exactly."""
>     half = math.sqrt(0.5)
>     corners = [(1, 0), (1, 1), (0, 1), (-1, 1), (-1, 0), (-1, -1), (0, -1), (1, -1), (1, 0)]
>     pts = [add(c, (r * x, r * y, 0.0)) for (x, y) in corners]
>     wts = [1.0, half] * 4 + [1.0]
>     out_pts, out_wts = [pts[0]], [1.0]
>     for q in range(4):
>         # One arc as points times weights, and weights: raising the degree is linear in those.
>         hp = [(mul(pts[2 * q + j], wts[2 * q + j]), wts[2 * q + j]) for j in range(3)]
>         for _ in range(elevate):
>             m = float(len(hp))
>             hp = ([hp[0]] +
>                   [(add(mul(hp[i - 1][0], i / m), mul(hp[i][0], 1.0 - i / m)),
>                     hp[i - 1][1] * (i / m) + hp[i][1] * (1.0 - i / m)) for i in range(1, len(hp))] +
>                   [hp[-1]])
>         for (xyz, wt) in hp[1:]:
>             out_pts.append(div(xyz, wt))
>             out_wts.append(wt)
>     degree = 2 + elevate
>     knots = ([0.0] * (degree + 1) + [float(q) for q in (1, 2, 3) for _ in range(degree)] +
>              [4.0] * (degree + 1))
>     return degree, out_pts, out_wts, knots
>
>
> def cross_hole_solid(name, big, h, small, n=32):
>     """A cylinder about z, from -h to h, with a hole drilled through it along x. The two closed
>     curves where the hole meets the cylinder are no conics. The file gives each as a cubic
>     B-spline curve fitted to it, as CAD systems do: it lies within a few hundredths of a micron
>     of both faces, and not on them."""
>     o, bottom, top = (0.0, 0.0, 0.0), (0.0, 0.0, -h), (0.0, 0.0, h)
>     s = Solid(name, ('d', ('cyl', o, Z, big, -h, h), ('cyl', o, X, small, -1000.0, 1000.0)))
>     s.gap = 1e-4
>     # The seam of the big cylinder is on the side the hole does not reach.
>     vb, vt = s.v((0.0, big, -h)), s.v((0.0, big, h))
>     eb = s.e(s.circle(bottom, Z, Y, big), vb, vb)
>     et = s.e(s.circle(top, Z, Y, big), vt, vt)
>     es = s.seg(vb, vt)
>     rims = []
>     for side in (1.0, -1.0):
>         def point(a, side=side):
>             c, sn = math.cos(2 * PI * a), math.sin(2 * PI * a)
>             return (side * math.sqrt(big * big - small * small * c * c), small * c, small * sn)
>
>         def slope(a, side=side):
>             c, sn = math.cos(2 * PI * a), math.sin(2 * PI * a)
>             x = side * small * small * c * sn / math.sqrt(big * big - small * small * c * c)
>             return mul((x, -small * sn, small * c), 2 * PI)
>         # The edge starts at the top of the hole, a quarter of the way along its curve, and so
>         # passes the place where the curve starts.
>         v = s.v(point(0.25))
>         e = s.e(s.spline(*fitted_closed_spline(point, slope, n)), v, v)
>         s.ranges[e] = (0.25 * n, 1.25 * n)
>         rims.append((v, e))
>     (vp, ep), (vm, em) = rims
>     seam = s.seg(vm, vp)
>     s.f(s.plane(bottom, Z, X), False, [[(eb, False)]])
>     s.f(s.cyl(o, Z, Y, big), True,
>         [[(eb, True), (es, True), (et, False), (es, False)], [(ep, False)], [(em, True)]])
>     # The wall of the hole: material is outside it, so the face looks at the hole's axis.
>     s.f(s.cyl(o, X, Z, small), False, [[(seam, True), (ep, True), (seam, False), (em, False)]])
>     s.f(s.plane(top, Z, X), True, [[(et, True)]])
>     return s
>
>
> def cut_cone_solid(name, r0, height, d, zc):
>     """A cone, base radius r0 at z = 0 and apex at `height`, cut by two planes. The plane x = d
>     is parallel to the axis and meets the cone in a hyperbola. The other plane is parallel to the
>     cone's line on its -x side, passes the axis at height zc, meets the cone in a parabola and
>     takes the apex away. The two cuts do not meet."""
>     o = (0.0, 0.0, 0.0)
>     tan_a = r0 / height
>     slant = math.hypot(r0, height)
>     up = (r0 / slant, 0.0, height / slant)   # along the cone's line on its -x side, upwards
>     n = (-height / slant, 0.0, r0 / slant)   # the normal of the second plane, out of the solid
>     s = Solid(name, ('i', ('cone', o, neg(Z), r0, tan_a, -height, 0.0), ('half', (d, 0.0, 0.0), X),
>                      ('half', (0.0, 0.0, zc), n)))
>     yf = math.sqrt(r0 * r0 - d * d)
>     xq = -zc * r0 / height                   # where the second plane meets the base
>     yq = math.sqrt(r0 * r0 - xq * xq)
>     f1, f2 = s.v((d, yf, 0.0)), s.v((d, -yf, 0.0))
>     q1, q2 = s.v((xq, yq, 0.0)), s.v((xq, -yq, 0.0))
>     base = s.circle(o, Z, X, r0)
>     arc_a, arc_b = s.e(base, f1, q1), s.e(base, q2, f2)
>     chord_f, chord_q = s.seg(f2, f1), s.seg(q1, q2)
>     # The hyperbola has its centre at the apex's height and opens downwards.
>     hyp = s.e(s.hyperbola((d, 0.0, height), X, neg(Z), d / tan_a, d), f2, f1)
>     # The parabola has its vertex on the cone's line on the +x side and opens down that plane.
>     zv = 0.5 * (zc + height)
>     vertex = ((height - zv) * tan_a, 0.0, zv)
>     focal = yq * yq / (4.0 * dot(sub(s.verts[q1], vertex), neg(up)))
>     par = s.e(s.parabola(vertex, n, neg(up), focal), q1, q2)
>     s.f(s.plane(o, neg(Z), X), True,
>         [[(arc_b, False), (chord_q, False), (arc_a, False), (chord_f, False)]])
>     s.f(s.cone(o, neg(Z), X, r0, math.atan(tan_a)), True,
>         [[(arc_a, True), (par, True), (arc_b, True), (hyp, True)]])
>     s.f(s.plane((d, 0.0, 0.0), X, Y), True, [[(chord_f, True), (hyp, False)]])
>     s.f(s.plane((0.0, 0.0, zc), n, Y), True, [[(chord_q, True), (par, False)]])
>     return s
>
>
> def sphere_bands_solid(name, c, r, z0, z1, elevate=0, split=False):
>     """A ball in three faces of one sphere: below a level circle, between two, and above the
>     second. The upper circle is written as a B-spline curve. With `split` it is two edges that
>     meet in two vertices just before the place where the curve starts and ends: one edge is the
>     short stretch between them, and the other runs on past that place around the rest."""
>     s = Solid(name, ('sphere', c, r))
>     c0, c1 = add(c, mul(Z, z0)), add(c, mul(Z, z1))
>     r0, r1 = math.sqrt(r * r - z0 * z0), math.sqrt(r * r - z1 * z1)
>     v0 = s.v(add(c0, mul(X, r0)))
>     e0 = s.e(s.circle(c0, Z, X, r0), v0, v0)
>     data = circle_as_spline(c1, r1, elevate)
>     upper = s.spline(*data)
>     if split:
>         ta, tb = 4.0 - 3e-4, 4.0 - 1e-4
>         va, vb = s.v(spline_point(data, ta)), s.v(spline_point(data, tb))
>         short, rest = s.e(upper, va, vb), s.e(upper, vb, va)
>         s.ranges[short] = (ta, tb)
>         s.ranges[rest] = (tb, ta + 4.0)
>         along, back = [(short, True), (rest, True)], [(rest, False), (short, False)]
>     else:
>         v1 = s.v(add(c1, mul(X, r1)))
>         e1 = s.e(upper, v1, v1)
>         s.ranges[e1] = (0.0, 4.0)
>         along, back = [(e1, True)], [(e1, False)]
>     ball = s.sphere(c, Z, X, r)
>     s.f(ball, True, [[(e0, False)]])
>     s.f(ball, True, [[(e0, True)], back])
>     s.f(ball, True, [along])
>     return s
>
>
> # -------------------------------------------------------------------------------- STEP writing
> def real(x):
>     """A number as the exchange format writes a REAL: digits, a full stop, optional exponent."""
>     if x == 0.0:
>         return '0.'
>     r = repr(float(x))
>     if 'e' in r:
>         m, e = r.split('e')
>         return (m if '.' in m else m + '.') + 'E' + e
>     return r[:-1] if r.endswith('.0') else r
>
>
> def flag(b):
>     return '.T.' if b else '.F.'
>
>
> SCHEMAS = {
>     'AP203': ('CONFIG_CONTROL_DESIGN',
>               'configuration controlled 3D designs of mechanical parts and assemblies',
>               "'international standard','config_control_design',1994"),
>     'AP214': ('AUTOMOTIVE_DESIGN { 1 0 10303 214 1 1 1 1 }',
>               'core data for automotive mechanical design processes',
>               "'international standard','automotive_design',2000"),
>     'AP242': ('AP242_MANAGED_MODEL_BASED_3D_ENGINEERING_MIM_LF { 1 0 10303 442 1 1 4 }',
>               'managed model based 3d engineering',
>               "'international standard','ap242_managed_model_based_3d_engineering',2011"),
> }
>
>
> class Units:
>     def __init__(self, length='mm', angle='rad'):
>         self.length, self.angle = length, angle
>         self.len = {'mm': 1.0, 'inch': 25.4, 'm': 1000.0}[length]
>         self.ang = {'rad': 1.0, 'deg': 0.017453292519943295}[angle]
>
>
> class Writer:
>     """Collects the instances of one file. One instance per line, so lines are known."""
>
>     def __init__(self, title, ap='AP214'):
>         self.title, self.ap = title, ap
>         self.items = []
>         self.next = 10
>         self.head = ("ISO-10303-21;\nHEADER;\nFILE_DESCRIPTION(('fieldgeom test model: %s'),'2;1');\n"
>                      "FILE_NAME('%s','2026-12-03T00:00:00',('fieldgeom'),('fieldgeom'),"
>                      "'gen_step_fixtures.py 1','fieldgeom test generator','');\n"
>                      "FILE_SCHEMA(('%s'));\nENDSEC;\nDATA;\n" % (title, title, SCHEMAS[ap][0]))
>         app = self.add("APPLICATION_CONTEXT('%s')" % SCHEMAS[ap][1])
>         self.add("APPLICATION_PROTOCOL_DEFINITION(%s,#%d)" % (SCHEMAS[ap][2], app))
>         if ap == 'AP203':
>             self.pctx = self.add("MECHANICAL_CONTEXT('',#%d,'mechanical')" % app)
>             self.dctx = self.add("DESIGN_CONTEXT('',#%d,'design')" % app)
>         else:
>             self.pctx = self.add("PRODUCT_CONTEXT('',#%d,'mechanical')" % app)
>             self.dctx = self.add("PRODUCT_DEFINITION_CONTEXT('part definition',#%d,'design')" % app)
>
>     def add(self, text):
>         self.items.append([self.next, text])
>         self.next += 1
>         return self.next - 1
>
>     def reserve(self):
>         return self.add(None)
>
>     def set(self, i, text):
>         for item in self.items:
>             if item[0] == i:
>                 item[1] = text
>                 return
>         raise KeyError(i)
>
>     def line_of(self, i):
>         first = self.head.count('\n') + 1
>         for k, item in enumerate(self.items):
>             if item[0] == i:
>                 return first + k
>         raise KeyError(i)
>
>     def data_lines(self):
>         return ['#%d=%s;' % (i, t) for (i, t) in self.items]
>
>     def text(self):
>         return self.head + '\n'.join(self.data_lines()) + '\nENDSEC;\nEND-ISO-10303-21;\n'
>
>     # -- small entities
>     def point(self, p, scale=1.0):
>         return self.add("CARTESIAN_POINT('',(%s,%s,%s))" % tuple(real(c / scale) for c in p))
>
>     def direction(self, d):
>         return self.add("DIRECTION('',(%s,%s,%s))" % tuple(real(c) for c in d))
>
>     def placement(self, o, axis, ref, scale=1.0, omit=''):
>         p = self.point(o, scale)
>         a = '$' if omit == 'both' else '#%d' % self.direction(axis)
>         r = '$' if omit in ('both', 'ref') else '#%d' % self.direction(ref)
>         return self.add("AXIS2_PLACEMENT_3D('',#%d,%s,%s)" % (p, a, r))
>
>     def context(self, u, uncertainty=1e-6):
>         mm = "(LENGTH_UNIT()NAMED_UNIT(*)SI_UNIT(.MILLI.,.METRE.))"
>         if u.length == 'mm':
>             lu = self.add(mm)
>         elif u.length == 'm':
>             lu = self.add("(LENGTH_UNIT()NAMED_UNIT(*)SI_UNIT($,.METRE.))")
>         else:
>             base = self.add(mm)
>             dim = self.add("DIMENSIONAL_EXPONENTS(1.,0.,0.,0.,0.,0.,0.)")
>             m = self.add("LENGTH_MEASURE_WITH_UNIT(LENGTH_MEASURE(25.4),#%d)" % base)
>             lu = self.add("(CONVERSION_BASED_UNIT('INCH',#%d)LENGTH_UNIT()NAMED_UNIT(#%d))" % (m, dim))
>         rad = "(NAMED_UNIT(*)PLANE_ANGLE_UNIT()SI_UNIT($,.RADIAN.))"
>         if u.angle == 'rad':
>             au = self.add(rad)
>         else:
>             base = self.add(rad)
>             dim = self.add("DIMENSIONAL_EXPONENTS(0.,0.,0.,0.,0.,0.,0.)")
>             m = self.add("PLANE_ANGLE_MEASURE_WITH_UNIT(PLANE_ANGLE_MEASURE(%s),#%d)" %
>                          (real(u.ang), base))
>             au = self.add("(CONVERSION_BASED_UNIT('DEGREE',#%d)NAMED_UNIT(#%d)PLANE_ANGLE_UNIT())" %
>                           (m, dim))
>         sa = self.add("(NAMED_UNIT(*)SI_UNIT($,.STERADIAN.)SOLID_ANGLE_UNIT())")
>         unc = self.add("UNCERTAINTY_MEASURE_WITH_UNIT(LENGTH_MEASURE(%s),#%d,"
>                        "'distance_accuracy_value','confusion accuracy')" % (real(uncertainty), lu))
>         return self.add(
>             "(GEOMETRIC_REPRESENTATION_CONTEXT(3)GLOBAL_UNCERTAINTY_ASSIGNED_CONTEXT((#%d))"
>             "GLOBAL_UNIT_ASSIGNED_CONTEXT((#%d,#%d,#%d))"
>             "REPRESENTATION_CONTEXT('Context #1','3D Context with UNIT and UNCERTAINTY'))" %
>             (unc, lu, au, sa))
>
>     def product(self, name):
>         """PRODUCT ... PRODUCT_DEFINITION_SHAPE. Returns (product definition, its shape)."""
>         prod = self.add("PRODUCT('%s','%s','',(#%d))" % (name, name, self.pctx))
>         if self.ap == 'AP203':
>             form = self.add("PRODUCT_DEFINITION_FORMATION_WITH_SPECIFIED_SOURCE('','',#%d,"
>                             ".NOT_KNOWN.)" % prod)
>         else:
>             form = self.add("PRODUCT_DEFINITION_FORMATION('','',#%d)" % prod)
>         pd = self.add("PRODUCT_DEFINITION('design','',#%d,#%d)" % (form, self.dctx))
>         pds = self.add("PRODUCT_DEFINITION_SHAPE('','',#%d)" % pd)
>         self.add("PRODUCT_RELATED_PRODUCT_CATEGORY('part',$,(#%d))" % prod)
>         return pd, pds
>
>
> def scaled(v, k):
>     """What a reader holds after converting a written value: (v / k) * k."""
>     return (v / k) * k
>
>
> def write_spline(w, data, k, degree=None, weights=None, knots=None, points=True):
>     """Writes a B-spline curve. The keywords replace what the curve really has, for files that
>     state a curve wrongly."""
>     p, pts, wts, kn = data
>     p = p if degree is None else degree
>     wts = wts if weights is None else weights
>     kn = kn if knots is None else knots
>     refs = '(%s)' % ','.join('#%d' % w.point(q, k) for q in pts) if points else '$'
>     uniq, mult = [], []
>     for x in kn:
>         if uniq and uniq[-1] == x:
>             mult[-1] += 1
>         else:
>             uniq.append(x)
>             mult.append(1)
>     with_knots = "(%s),(%s),.UNSPECIFIED." % (','.join(str(m) for m in mult),
>                                               ','.join(real(x) for x in uniq))
>     if wts is None:
>         return w.add("B_SPLINE_CURVE_WITH_KNOTS('',%d,%s,.UNSPECIFIED.,.F.,.F.,%s)" %
>                      (p, refs, with_knots))
>     return w.add("(BOUNDED_CURVE()B_SPLINE_CURVE(%d,%s,.UNSPECIFIED.,.F.,.F.)"
>                  "B_SPLINE_CURVE_WITH_KNOTS(%s)CURVE()GEOMETRIC_REPRESENTATION_ITEM()"
>                  "RATIONAL_B_SPLINE_CURVE((%s))REPRESENTATION_ITEM(''))" %
>                  (p, refs, with_knots, ','.join(real(x) for x in wts)))
>
>
> def emit_solid(w, s, u):
>     """Writes one solid. Returns (its instance, what the tests expect of it)."""
>     k = u.len
>     conv = lambda p: tuple(scaled(c, k) for c in p)
>     xp = dict(vertices=[], curves=[], surfaces=[], edges=[], faces=[], shells=[])
>     # How far the solid reaches: the box of its vertices and of its edge curves, sampled finely
>     # (short of the true box by less than 3e-7 of the largest radius). None when a curve is
>     # written as something else, whose shape this script does not know.
>     inf = float('inf')
>     drawn = ('b_spline', 'hyperbola', 'parabola')  # a reader's box of these is a measurement
>     unknown = any(g.written or g.kind in drawn for g in s.curves)
>     box = None if unknown else [[inf] * 3, [-inf] * 3]
>     xp['box'] = box
>
>     def grow(b, p):
>         for i in range(3):
>             b[0][i] = min(b[0][i], p[i])
>             b[1][i] = max(b[1][i], p[i])
>
>     def frame_of(g):
>         axis = Z if g.omit == 'both' else g.axis
>         ref = X if g.omit in ('both', 'ref') else g.ref
>         return make_frame(conv(g.o), axis, ref)
>
>     def lengths(g):
>         if g.kind == 'cone':
>             return (scaled(g.params[0], k), scaled(g.params[1], u.ang))
>         return tuple(scaled(p, k) for p in g.params)
>
>     surf_ids = []
>     for g in s.surfs:
>         if g.written:
>             sid, kind = g.written(w, k)
>             xp['surfaces'].append((sid, kind, IDENT, (0.0, 0.0)))
>             surf_ids.append(sid)
>             continue
>         a2p = w.placement(g.o, g.axis, g.ref, k, g.omit)
>         if g.kind == 'plane':
>             sid = w.add("PLANE('',#%d)" % a2p)
>         elif g.kind == 'cylinder':
>             sid = w.add("CYLINDRICAL_SURFACE('',#%d,%s)" % (a2p, real(g.params[0] / k)))
>         elif g.kind == 'cone':
>             sid = w.add("CONICAL_SURFACE('',#%d,%s,%s)" %
>                         (a2p, real(g.params[0] / k), real(g.params[1] / u.ang)))
>         elif g.kind == 'sphere':
>             sid = w.add("SPHERICAL_SURFACE('',#%d,%s)" % (a2p, real(g.params[0] / k)))
>         else:
>             sid = w.add("TOROIDAL_SURFACE('',#%d,%s,%s)" %
>                         (a2p, real(g.params[0] / k), real(g.params[1] / k)))
>         xp['surfaces'].append((sid, g.kind, frame_of(g), (lengths(g) + (0.0, 0.0))[:2]))
>         surf_ids.append(sid)
>
>     curve_ids = []
>     for g in s.curves:
>         if g.written:
>             cid, kind = g.written(w, k)
>             xp['curves'].append((cid, kind, IDENT, (0.0, 0.0)))
>         elif g.kind == 'line':
>             p = w.point(g.o, k)
>             vec = w.add("VECTOR('',#%d,1.)" % w.direction(g.axis))
>             cid = w.add("LINE('',#%d,#%d)" % (p, vec))
>             x = div(g.axis, norm(g.axis))
>             xp['curves'].append((cid, 'line', (conv(g.o), x, (0.0,) * 3, (0.0,) * 3), (0.0, 0.0)))
>         elif g.kind == 'b_spline':
>             cid = write_spline(w, g.data, k)
>             xp['curves'].append((cid, 'b_spline', IDENT, (0.0, 0.0)))
>         else:
>             a2p = w.placement(g.o, g.axis, g.ref, k, g.omit)
>             if g.kind == 'circle':
>                 cid = w.add("CIRCLE('',#%d,%s)" % (a2p, real(g.params[0] / k)))
>             elif g.kind == 'parabola':
>                 cid = w.add("PARABOLA('',#%d,%s)" % (a2p, real(g.params[0] / k)))
>             else:
>                 cid = w.add("%s('',#%d,%s,%s)" % (g.kind.upper(), a2p, real(g.params[0] / k),
>                                                  real(g.params[1] / k)))
>             xp['curves'].append((cid, g.kind, frame_of(g), (lengths(g) + (0.0, 0.0))[:2]))
>         curve_ids.append(cid)
>
>     vert_ids = []
>     for p in s.verts:
>         vid = w.add("VERTEX_POINT('',#%d)" % w.point(p, k))
>         xp['vertices'].append((vid, conv(p)))
>         vert_ids.append(vid)
>
>     faces_of_edge = {}
>     for fi, (si, _, loops) in enumerate(s.faces):
>         for loop in loops:
>             if loop[0] != 'v':
>                 for (e, _) in loop:
>                     faces_of_edge.setdefault(e, []).append(surf_ids[si])
>
>     def pcurve(surface):
>         ctx = w.add("(GEOMETRIC_REPRESENTATION_CONTEXT(2)PARAMETRIC_REPRESENTATION_CONTEXT()"
>                     "REPRESENTATION_CONTEXT('2D SPACE',''))")
>         p2 = w.add("CARTESIAN_POINT('',(0.,0.))")
>         v2 = w.add("VECTOR('',#%d,1.)" % w.add("DIRECTION('',(1.,0.))"))
>         ln = w.add("LINE('',#%d,#%d)" % (p2, v2))
>         rep = w.add("DEFINITIONAL_REPRESENTATION('',(#%d),#%d)" % (ln, ctx))
>         return w.add("PCURVE('',#%d,#%d)" % (surface, rep))
>
>     edge_ids = []
>     for ei, (c, v0, v1, same) in enumerate(s.edges):
>         geom = curve_ids[c]
>         how = s.wrap.get(ei)
>         on = faces_of_edge.get(ei, surf_ids[:1])
>         if how == 'surface_curve':
>             geom = w.add("SURFACE_CURVE('',#%d,(#%d),.CURVE_3D.)" % (geom, pcurve(on[0])))
>         elif how == 'seam_curve':
>             geom = w.add("SEAM_CURVE('',#%d,(#%d,#%d),.CURVE_3D.)" %
>                          (geom, pcurve(on[0]), pcurve(on[0])))
>         elif how == 'intersection_curve':
>             geom = w.add("INTERSECTION_CURVE('',#%d,(#%d,#%d),.CURVE_3D.)" %
>                          (geom, on[0], on[-1]))
>         elif how == 'trimmed_curve':
>             geom = w.add("TRIMMED_CURVE('',#%d,(PARAMETER_VALUE(0.)),(PARAMETER_VALUE(1.)),.T.,"
>                          ".PARAMETER.)" % geom)
>         eid = w.add("EDGE_CURVE('',#%d,#%d,#%d,%s)" % (vert_ids[v0], vert_ids[v1], geom, flag(same)))
>         g = s.curves[c]
>         if g.written:
>             # A curve the reader holds as data only: the hook says where the edge runs on it.
>             t0, t1 = getattr(g.written, 'edge_range', (0.0, 0.0))
>         elif g.kind == 'b_spline':
>             t0, t1 = s.ranges[ei]  # the knots have no unit
>         else:
>             # The range a reader finds from the converted data, by the model's conventions.
>             gc = Geo(g.kind, conv(g.o), g.axis, g.ref, lengths(g))
>             if g.kind != 'line':
>                 gc.frame = frame_of(g)
>             t0, t1 = edge_range(gc, conv(s.verts[v0]), conv(s.verts[v1]), same, v0 == v1)
>             if box:
>                 steps = 1 if g.kind == 'line' else 4096
>                 for q in range(steps + 1):
>                     grow(box, curve_point(gc, t0 + (t1 - t0) * q / float(steps)))
>         if box:
>             grow(box, conv(s.verts[v0]))
>             grow(box, conv(s.verts[v1]))
>         xp['edges'].append((eid, curve_ids[c], vert_ids[v0], vert_ids[v1], t0, t1, same))
>         edge_ids.append(eid)
>
>     void_faces = set()
>     for faces, is_void in s.all_shells():
>         if is_void:
>             void_faces.update(faces)
>     face_ids = {}
>     for fi, (si, same, loops) in enumerate(s.faces):
>         in_void = fi in void_faces
>         bounds = []
>         for li, loop in enumerate(loops):
>             # A void's shell is written as the boundary of the solid that would fill the void.
>             other_way = ((fi, li) in s.bound_reversed) != in_void
>             written = reversed_loop(loop) if other_way else loop
>             if loop[0] == 'v':
>                 lp = w.add("VERTEX_LOOP('',#%d)" % vert_ids[loop[1]])
>             else:
>                 oes = [w.add("ORIENTED_EDGE('',*,*,#%d,%s)" % (edge_ids[e], flag(fwd)))
>                        for (e, fwd) in written]
>                 lp = w.add("EDGE_LOOP('',(%s))" % ','.join('#%d' % o for o in oes))
>             kind = 'FACE_OUTER_BOUND' if li == 0 else 'FACE_BOUND'
>             bounds.append(w.add("%s('',#%d,%s)" % (kind, lp, flag((fi, li) not in s.bound_reversed))))
>         surface = 99999 if s.dangling_face == fi else surf_ids[si]
>         fid = w.add("ADVANCED_FACE('',(%s),#%d,%s)" %
>                     (','.join('#%d' % b for b in bounds), surface, flag(same != in_void)))
>         face_ids[fi] = fid
>         xloops = [(vert_ids[l[1]], []) if l[0] == 'v' else
>                   (0, [(edge_ids[e], not fwd) for (e, fwd) in l]) for l in loops]
>         if box:
>             for l in loops:
>                 if l[0] == 'v':
>                     grow(box, conv(s.verts[l[1]]))
>         xp['faces'].append((fid, surf_ids[si], same, xloops))
>     if box:
>         for p in s.tips:
>             grow(box, conv(p))
>
>     shell_ids = []
>     for faces, is_void in s.all_shells():
>         cs = w.add("CLOSED_SHELL('',(%s))" % ','.join('#%d' % face_ids[f] for f in faces))
>         ref = w.add("ORIENTED_CLOSED_SHELL('',*,#%d,.F.)" % cs) if is_void else cs
>         shell_ids.append(ref)
>         xp['shells'].append((cs, is_void, shell_stats(s, faces), [face_ids[f] for f in faces]))
>     if len(shell_ids) == 1:
>         solid = w.add("MANIFOLD_SOLID_BREP('%s',#%d)" % (s.name, shell_ids[0]))
>     else:
>         solid = w.add("BREP_WITH_VOIDS('%s',#%d,(%s))" %
>                       (s.name, shell_ids[0], ','.join('#%d' % i for i in shell_ids[1:])))
>     xp['id'], xp['name'] = solid, s.name
>     xp['ids'] = dict(vertex=vert_ids, edge=edge_ids, face=face_ids, surface=surf_ids,
>                      curve=curve_ids, shell=[sh[0] for sh in xp['shells']])
>     return solid, xp
>
>
> class Shape:
>     """A product with a shape: its representation and what is placed in it."""
>
>     def __init__(self, w, name, u, solids=(), indirect=False, uncertainty=1e-6):
>         self.w, self.name, self.u = w, name, u
>         self.pd, self.pds = w.product(name)
>         self.ctx = w.context(u, uncertainty)
>         self.origin = w.placement((0.0, 0.0, 0.0), Z, X)
>         self.items = [self.origin]
>         self.rep = w.reserve()
>         w.add("SHAPE_DEFINITION_REPRESENTATION(#%d,#%d)" % (self.pds, self.rep))
>         self.solids = []
>         self.extra_absr_items = []
>         self.absr = None
>         self.indirect = indirect
>         self.stated = uncertainty * u.len
>         for s in solids:
>             self.solids.append(emit_solid(w, s, u))
>         if solids and indirect:
>             self.absr = w.reserve()
>             w.add("SHAPE_REPRESENTATION_RELATIONSHIP('','',#%d,#%d)" % (self.rep, self.absr))
>
>     def close(self):
>         w = self.w
>         solid_refs = [sid for (sid, _) in self.solids] + self.extra_absr_items
>         refs = lambda ids: ','.join('#%d' % i for i in ids)
>         if self.absr is not None:
>             w.set(self.rep, "SHAPE_REPRESENTATION('',(%s),#%d)" % (refs(self.items), self.ctx))
>             w.set(self.absr, "ADVANCED_BREP_SHAPE_REPRESENTATION('',(%s),#%d)" %
>                   (refs(solid_refs), self.ctx))
>         elif self.solids:
>             w.set(self.rep, "ADVANCED_BREP_SHAPE_REPRESENTATION('',(%s),#%d)" %
>                   (refs(self.items + solid_refs), self.ctx))
>         else:
>             w.set(self.rep, "SHAPE_REPRESENTATION('',(%s),#%d)" % (refs(self.items), self.ctx))
>
>     def expected_part(self, measured=-1.0):
>         return dict(name=self.name, length=self.u.len, angle=self.u.ang, stated=self.stated,
>                     measured=measured, solids=[xp for (_, xp) in self.solids])
>
>
> # ---------------------------------------------------------------------------- expected values
> def hx(v):
>     return float(v).hex()
>
>
> def cstr(s):
>     return '"' + s.replace('\\', '\\\\').replace('"', '\\"') + '"'
>
>
> def vec3(v):
>     return '{%s, %s, %s}' % tuple(hx(c) for c in v)
>
>
> def frame12(f):
>     return '{%s}' % ', '.join(hx(c) for part in f for c in part)
>
>
> def dump_geo(g):
>     gid, kind, f, params = g
>     return '{%d, "%s", %s, %s, %s, %s, {%s, %s}}' % (
>         gid, kind, vec3(f[0]), vec3(f[1]), vec3(f[2]), vec3(f[3]), hx(params[0]), hx(params[1]))
>
>
> def dump_part(p):
>     out = ['    {%s, %s, %s, %s, %s,' % (cstr(p['name']), hx(p['length']), hx(p['angle']),
>                                          hx(p['stated']), hx(p['measured']))]
>     solids = p['solids']
>     out.append('     {%s},' % ', '.join('{%d, %s}' % (i, vec3(v))
>                                         for xp in solids for (i, v) in xp['vertices']))
>     out.append('     {%s},' % ',\n      '.join(dump_geo(g) for xp in solids for g in xp['curves']))
>     out.append('     {%s},' % ',\n      '.join(dump_geo(g) for xp in solids for g in xp['surfaces']))
>     out.append('     {%s},' % ', '.join(
>         '{%d, %d, %d, %d, %s, %s, %s}' % (e[0], e[1], e[2], e[3], hx(e[4]), hx(e[5]),
>                                           'true' if e[6] else 'false')
>         for xp in solids for e in xp['edges']))
>     faces = []
>     for xp in solids:
>         for (fid, sid, same, loops) in xp['faces']:
>             ls = ', '.join('{%d, {%s}}' % (v, ', '.join(
>                 '{%d, %s}' % (e, 'true' if r else 'false') for (e, r) in ces)) for (v, ces) in loops)
>             faces.append('{%d, %d, %s, {%s}}' % (fid, sid, 'true' if same else 'false', ls))
>     out.append('     {%s},' % ',\n      '.join(faces))
>     sol = []
>     for xp in solids:
>         shells = []
>         for (cid, is_void, st, face_ids) in xp['shells']:
>             shells.append('{%d, %s, %s, %d, %d, %d, %d, %d, %d, %d, %d, %d, {%s}}' % (
>                 cid, 'true' if is_void else 'false', 'true' if st['closed'] else 'false',
>                 st['genus'], st['v'], st['e'], st['f'], st['l'], st['open_loops'], st['boundary'],
>                 st['nonmanifold'], st['misoriented'], ', '.join(str(i) for i in face_ids)))
>         box = xp['box'] or [(0.0,) * 3, (0.0,) * 3]
>         sol.append('{%d, %s, %s, %s, %s, {%s}}' % (
>             xp['id'], cstr(xp['name']), 'true' if xp['box'] else 'false', vec3(box[0]),
>             vec3(box[1]), ', '.join(shells)))
>     out.append('     {%s}},' % ', '.join(sol))
>     return '\n'.join(out)
>
>
> class Out:
>     def __init__(self, directory):
>         self.directory = directory
>         self.blocks = []
>         self.count = 0
>
>     def file(self, name, group, text, instances, parts=(), occurrences=(), diags=(),
>              exact_codes=True):
>         with open(os.path.join(self.directory, name), 'w', newline='\n', encoding='ascii') as f:
>             f.write(text)
>         b = ['  {%s, %s, %s, %d,' % (cstr(name), cstr(group), 'true' if exact_codes else 'false',
>                                      instances)]
>         b.append('   {')
>         b.extend(dump_part(p) for p in parts)
>         b.append('   },')
>         b.append('   {%s},' % ',\n    '.join('{%s, %s, %s}' % (cstr(path), cstr(part), frame12(f))
>                                              for (path, part, f) in occurrences))
>         b.append('   {%s}},' % ', '.join('{%s, %d, %d, %d}' % (cstr(c), i, ln, n)
>                                          for (c, i, ln, n) in diags))
>         self.blocks.append('\n'.join(b))
>         self.count += 1
>
>     def finish(self):
>         with open(os.path.join(self.directory, 'expected_models.inc'), 'w', newline='\n',
>                   encoding='ascii') as f:
>             f.write('// Written by tools/gen_step_fixtures.py. Do not edit: change the generator '
>                     'and run it again.\n// One entry per test file: what a correct reader holds '
>                     'after reading it. Numbers are\n// hexadecimal so that nothing is lost in '
>                     'writing them. Each entry is the argument of a\n// macro, so that the reader '
>                     'of this file can make one statement of each: as a single\n// initializer '
>                     'the table is more than MSVC compiles.\n')
>             for block in self.blocks:
>                 f.write('FG_EXPECTED_FILE(\n%s\n)\n' % block.rstrip(','))
>
>
> # ----------------------------------------------------------------------------- single-part files
> def single(out, fname, group, solids, u=None, ap='AP214', indirect=False, genus=0, check=True,
>            diags=(), measured=-1.0, exact_codes=True, extra=None, text_edit=None, parts=True,
>            uncertainty=1e-6, expected=None):
>     u = u or Units()
>     if check:
>         for s, g in zip(solids, genus if isinstance(genus, (list, tuple)) else [genus]):
>             check_solid(s, g)
>     w = Writer(fname[:-4], ap)
>     shape = Shape(w, fname[:-4], u, solids, indirect, uncertainty)
>     more = extra(w, shape) if extra else None
>     shape.close()
>     text = w.text()
>     instances = len(w.items)
>     if text_edit:
>         text, instances = text_edit(w, text)
>     d = diags(w, shape, more) if callable(diags) else list(diags)
>     xparts = [shape.expected_part(measured)] if parts else []
>     if expected:
>         xparts = expected(w, shape, more)
>     out.file(fname, group, text, instances, xparts, [], d, exact_codes)
>     return w, shape
>
>
> def point_line_distance(p, a, d):
>     v = sub(p, a)
>     return norm(sub(v, mul(d, dot(v, d))))
>
>
> def write_parts(out):
>     box = lambda name='box': box_solid(name, (0.0, 0.0, 0.0), (40.0, 30.5, 12.7))
>     single(out, 'box.stp', 'valid', [box()])
>     single(out, 'box_inch.stp', 'units', [box()], Units('inch', 'deg'))
>     single(out, 'box_metre.stp', 'units', [box()], Units('m'))
>
>     s = box()
>     for e, how in ((0, 'surface_curve'), (1, 'seam_curve'), (2, 'intersection_curve'),
>                    (3, 'trimmed_curve')):
>         s.wrap[e] = how
>     single(out, 'box_wrapped_curves.stp', 'valid', [s], indirect=True)
>
>     s = cylinder_solid('cylinder', (5.0, -3.0, 2.0), 7.5, 22.0, seam=True)
>     s.wrap[0], s.wrap[2] = 'surface_curve', 'seam_curve'
>     single(out, 'cylinder_seam.stp', 'valid', [s], ap='AP203', indirect=True)
>     single(out, 'cylinder_seamless.stp', 'valid',
>            [cylinder_solid('cylinder', (5.0, -3.0, 2.0), 7.5, 22.0, seam=False)])
>     single(out, 'cylinder_inch.stp', 'units',
>            [cylinder_solid('cylinder', (5.0, -3.0, 2.0), 7.5, 22.0, seam=True)], Units('inch'))
>     single(out, 'sphere_seam.stp', 'valid', [sphere_solid('sphere', (1.0, 2.0, 3.0), 12.5)],
>            ap='AP242')
>     single(out, 'sphere_vertex_loop.stp', 'valid',
>            [sphere_solid('sphere', (1.0, 2.0, 3.0), 12.5, vertex_loop=True)])
>     single(out, 'torus.stp', 'valid', [torus_solid('torus', (0.0, 0.0, 5.0), 20.0, 6.0)], genus=1)
>     frustum = lambda: frustum_solid('frustum', (0.0, 0.0, 0.0), 6.0, 11.0, 15.0)
>     single(out, 'cone_frustum.stp', 'valid', [frustum()])
>     single(out, 'cone_frustum_inch_deg.stp', 'units', [frustum()], Units('inch', 'deg'))
>     single(out, 'cone_apex.stp', 'valid', [cone_apex_solid('cone', (2.0, 3.0, 0.0), 9.0, 14.0)])
>     single(out, 'cone_bare_apex.stp', 'valid',
>            [cone_bare_apex_solid('cone', (2.0, 3.0, 0.0), 9.0, 14.0)])
>     single(out, 'cylinder_cut.stp', 'valid',
>            [cut_cylinder_solid('cut cylinder', (0.0, 0.0, 0.0), 8.0, 20.0, math.radians(25.0))])
>     single(out, 'cylinder_rounded.stp', 'valid',
>            [rounded_cylinder_solid('rounded cylinder', 10.0, 16.0, 3.0)])
>     single(out, 'bracket.stp', 'valid', [bracket_solid('bracket')], genus=2, indirect=True)
>     single(out, 'bracket_inch.stp', 'units', [bracket_solid('bracket')], Units('inch', 'deg'),
>            genus=2)
>     single(out, 'box_void.stp', 'valid', [box_void_solid('box with void')])
>     # Sound for the reader, but not the boundary of a solid: no twin to check it against.
>     single(out, 'box_overlapping.stp', 'valid',
>            [overlapping_boxes_solid('overlapping boxes', (0.0, 0.0, 0.0), (40.0, 30.5, 12.7),
>                                     (20.0, 10.0, 4.0))], check=False,
>            diags=lambda w, sh, m: [
>                ('brep.shell_in_pieces', sh.solids[0][1]['ids']['shell'][0], 0, 1)])
>     single(out, 'sphere_cap.stp', 'valid', [sphere_cap_solid('sphere cap')])
>     # Not checked here: the check steps 0.02 mm off every face, which is more than this solid is
>     # thick beside its fold. The C++ tests compare it with its twin instead.
>     single(out, 'wedge.stp', 'valid', [wedge_solid('wedge')], check=False)
>
>     # --- damaged copies of the box --------------------------------------------------------------
>     s = box()
>     s.shells = [([0, 1, 2, 3, 4], False)]
>     s.faces = s.faces[:5]
>     single(out, 'box_missing_face.stp', 'damaged', [s], check=False,
>            diags=lambda w, sh, m: [('brep.boundary_edge', 0, 0, 4),
>                                    ('brep.shell_not_closed', sh.solids[0][1]['ids']['shell'][0], 0, 1)])
>
>     s = box()
>     e, fwd = s.faces[2][2][0][1]
>     s.faces[2][2][0][1] = (e, not fwd)
>     single(out, 'box_reversed_edge.stp', 'damaged', [s], check=False,
>            diags=lambda w, sh, m: [
>                ('brep.open_loop', sh.solids[0][1]['ids']['face'][2], 0, 1),
>                ('brep.misoriented_edge', sh.solids[0][1]['ids']['edge'][e], 0, 1),
>                ('brep.shell_not_closed', sh.solids[0][1]['ids']['shell'][0], 0, 1)])
>
>     s = box()
>     shared = s.faces[5][2][0][0][0]  # an edge of the top face gets a third face: a fin
>     _, v0, v1, _ = s.edges[shared]
>     p0, p1 = s.verts[v0], s.verts[v1]
>     w0, w1 = s.v(add(p0, (0.0, 0.0, 5.0))), s.v(add(p1, (0.0, 0.0, 5.0)))
>     f1, f2, f3 = s.seg(v1, w1), s.seg(w1, w0), s.seg(w0, v0)
>     side = unit(cross(sub(p1, p0), Z))
>     s.f(s.plane(p0, side, unit(sub(p1, p0))), True,
>         [[(shared, True), (f1, True), (f2, True), (f3, True)]])
>     single(out, 'box_fin.stp', 'damaged', [s], check=False,
>            diags=lambda w, sh, m: [
>                ('brep.nonmanifold_edge', sh.solids[0][1]['ids']['edge'][shared], 0, 1),
>                ('brep.boundary_edge', 0, 0, 3),
>                ('brep.shell_not_closed', sh.solids[0][1]['ids']['shell'][0], 0, 1)])
>
>     s = box()
>     gone = s.faces[3][2][0].pop(1)[0]
>     single(out, 'box_open_loop.stp', 'damaged', [s], check=False,
>            diags=lambda w, sh, m: [
>                ('brep.open_loop', sh.solids[0][1]['ids']['face'][3], 0, 1),
>                ('brep.boundary_edge', sh.solids[0][1]['ids']['edge'][gone], 0, 1),
>                ('brep.shell_not_closed', sh.solids[0][1]['ids']['shell'][0], 0, 1)])
>
>     s = box()
>     s.dangling_face = 4
>     single(out, 'box_dangling_reference.stp', 'damaged', [s], check=False,
>            diags=lambda w, sh, m: [
>                ('step.undefined_references', 0, 0, 1),
>                ('step.dangling_reference', sh.solids[0][1]['ids']['face'][4],
>                 w.line_of(sh.solids[0][1]['ids']['face'][4]), 1)])
>
>     def truncate(w, text):
>         lines = text.split('\n')
>         keep = w.head.count('\n') + (len(w.items) * 3) // 5
>         cut = '\n'.join(lines[:keep]) + '\n' + lines[keep][:len(lines[keep]) // 2]
>         truncate.line = keep + 1
>         return cut, 0
>     single(out, 'box_truncated.stp', 'damaged', [box()], text_edit=truncate, parts=False,
>            exact_codes=False, diags=lambda w, sh, m: [('step.truncated', 0, truncate.line, 1)])
>
>     def unbalance(w, text):
>         # The point of the first vertex loses the bracket that closes its parameter list.
>         vid = unbalance.shape[0].solids[0][1]['ids']['vertex'][0]
>         pid = vid - 1
>         old = [l for l in text.split('\n') if l.startswith('#%d=' % pid)][0]
>         assert old.startswith('#%d=CARTESIAN_POINT(' % pid) and old.endswith('));')
>         unbalance.ids = (pid, vid)
>         return text.replace(old, old[:-2] + ';'), 0
>     unbalance.shape = []
>
>     def unbalanced_diags(w, sh, m):
>         unbalance.shape.append(sh)
>         pid = sh.solids[0][1]['ids']['vertex'][0] - 1
>         vid = pid + 1
>         return [('step.syntax', pid, w.line_of(pid), 1), ('step.undefined_references', 0, 0, 1),
>                 ('step.dangling_reference', vid, w.line_of(vid), 1), ('step.unusable', 0, 0, 3),
>                 ('step.incomplete_face', 0, 0, 3),
>                 ('brep.shell_not_closed', sh.solids[0][1]['ids']['shell'][0], 0, 1)]
>
>     # diags are computed before the text edit runs, so the edit can use the shape they recorded
>     def single_unbalanced():
>         u = Units()
>         w = Writer('box_unbalanced', 'AP214')
>         shape = Shape(w, 'box_unbalanced', u, [box()])
>         shape.close()
>         d = unbalanced_diags(w, shape, None)
>         text, _ = unbalance(w, w.text())
>         out.file('box_unbalanced.stp', 'damaged', text, 0, [], [], d, True)
>     single_unbalanced()
>
>     # --- freeform surfaces, and content the reader recognizes and cannot evaluate -----------------
>     s = box()
>     top = s.surfs[s.faces[5][0]]
>
>     def bspline_surface(w, k, g=top):
>         o, x, y, _ = g.frame
>         pts = [[w.point(add(o, add(mul(x, a), mul(y, b))), k) for b in (-50.0, 50.0)]
>                for a in (-50.0, 50.0)]
>         return w.add("B_SPLINE_SURFACE_WITH_KNOTS('',1,1,((#%d,#%d),(#%d,#%d)),.PLANE_SURF.,.F.,"
>                      ".F.,.F.,(2,2),(2,2),(0.,1.),(0.,1.),.UNSPECIFIED.)" %
>                      (pts[0][0], pts[0][1], pts[1][0], pts[1][1])), 'b_spline'
>     top.written = bspline_surface
>     edge0 = s.edges[0]
>     line0 = s.curves[edge0[0]]
>
>     def bspline_curve(w, k, a=s.verts[edge0[1]], b=s.verts[edge0[2]]):
>         return w.add("B_SPLINE_CURVE_WITH_KNOTS('',1,(#%d,#%d),.POLYLINE_FORM.,.F.,.F.,(2,2),"
>                      "(0.,1.),.UNSPECIFIED.)" % (w.point(a, k), w.point(b, k))), 'b_spline'
>     bspline_curve.edge_range = (0.0, 1.0)
>     line0.written = bspline_curve
>     edge3 = s.edges[3]
>
>     def rational_curve(w, k, a=s.verts[edge3[1]], b=s.verts[edge3[2]]):
>         # A quarter circle from a to b that leaves the box sideways: control points a, m, b with
>         # the weights 1, cos(45 degrees), 1. It does not lie on the box's faces, which a reader
>         # measures as a gap of several millimetres.
>         half = 0.5 * (b[0] - a[0])
>         m = (a[0] + half, a[1] + half, a[2])
>         return w.add("(BOUNDED_CURVE()B_SPLINE_CURVE(2,(#%d,#%d,#%d),.CIRCULAR_ARC.,.F.,.F.)"
>                      "B_SPLINE_CURVE_WITH_KNOTS((3,3),(0.,1.),.UNSPECIFIED.)CURVE()"
>                      "GEOMETRIC_REPRESENTATION_ITEM()RATIONAL_B_SPLINE_CURVE((1.,%s,1.))"
>                      "REPRESENTATION_ITEM(''))" %
>                      (w.point(a, k), w.point(m, k), w.point(b, k), real(math.sqrt(0.5)))), 'b_spline'
>     rational_curve.edge_range = (0.0, 1.0)
>     s.curves[edge3[0]].written = rational_curve
>     single(out, 'box_bspline.stp', 'unsupported', [s], check=False,
>            diags=lambda w, sh, m: [('brep.gap', sh.solids[0][0], 0, 1)])
>
>     # The bracket with the end face of its horizontal leg (the plane x = 40) written as a
>     # B-spline surface: one flat patch that covers the face with 1 mm to spare on every side.
>     s = bracket_solid('bracket')
>     end = s.faces[1][0]
>
>     def end_patch(w, k):
>         pts = [[w.point((40.0, y, z), k) for z in (-1.0, 5.0)] for y in (-1.0, 25.0)]
>         return w.add("B_SPLINE_SURFACE_WITH_KNOTS('',1,1,((#%d,#%d),(#%d,#%d)),.PLANE_SURF.,.F.,"
>                      ".F.,.F.,(2,2),(2,2),(0.,1.),(0.,1.),.UNSPECIFIED.)" %
>                      (pts[0][0], pts[0][1], pts[1][0], pts[1][1])), 'b_spline'
>     s.surfs[end].written = end_patch
>     single(out, 'bracket_bspline.stp', 'unsupported', [s], genus=2, indirect=True)
>
>     s1 = cylinder_solid('revolved', (0.0, 0.0, 0.0), 6.0, 10.0)
>     s2 = cylinder_solid('extruded', (30.0, 0.0, 0.0), 6.0, 10.0)
>
>     def revolution(w, k):
>         ln = w.add("LINE('',#%d,#%d)" % (w.point((6.0, 0.0, 0.0), k),
>                                         w.add("VECTOR('',#%d,1.)" % w.direction(Z))))
>         ax = w.add("AXIS1_PLACEMENT('',#%d,#%d)" % (w.point((0.0, 0.0, 0.0), k), w.direction(Z)))
>         return w.add("SURFACE_OF_REVOLUTION('',#%d,#%d)" % (ln, ax)), 'revolution'
>
>     def extrusion(w, k):
>         circ = w.add("CIRCLE('',#%d,%s)" % (w.placement((30.0, 0.0, 0.0), Z, X, k), real(6.0 / k)))
>         vec = w.add("VECTOR('',#%d,1.)" % w.direction(Z))
>         return w.add("SURFACE_OF_LINEAR_EXTRUSION('',#%d,#%d)" % (circ, vec)), 'extrusion'
>     s1.surfs[s1.faces[1][0]].written = revolution
>     s2.surfs[s2.faces[1][0]].written = extrusion
>     single(out, 'cylinder_swept.stp', 'unsupported', [s1, s2], check=False)
>
>     def open_shell(w, shape):
>         # Five faces of a second box as a surface model, tied to the same product.
>         _, xp = emit_solid(w, box_solid('open', (50.0, 0.0, 0.0), (60.0, 10.0, 10.0)), shape.u)
>         del w.items[-2:]  # its closed shell and its solid: only the faces are wanted here
>         faces = [xp['ids']['face'][f] for f in range(5)]
>         sh = w.add("OPEN_SHELL('',(%s))" % ','.join('#%d' % f for f in faces))
>         model = w.add("SHELL_BASED_SURFACE_MODEL('',(#%d))" % sh)
>         rep = w.add("MANIFOLD_SURFACE_SHAPE_REPRESENTATION('',(#%d),#%d)" % (model, shape.ctx))
>         w.add("SHAPE_REPRESENTATION_RELATIONSHIP('','',#%d,#%d)" % (shape.rep, rep))
>         return rep
>     single(out, 'box_open_shell.stp', 'unsupported', [box()], extra=open_shell,
>            diags=lambda w, sh, rep: [('step.unsupported_content', rep, w.line_of(rep), 1)])
>
>     def unknown(w, shape):
>         w.add("FLUX_CAPACITOR('x',#%d)" % shape.solids[0][0])
>         inside = w.add("QUANTUM_FOAM_SOLID('y')")
>         shape.extra_absr_items.append(inside)
>         return inside
>     single(out, 'box_unknown_type.stp', 'unsupported', [box()], extra=unknown,
>            diags=[('step.unknown_type', 0, 0, 2)])
>
>     # --- saved views: a part that a view shows is not a part placed in an assembly ---------------
>     def saved_views(w, shape):
>         # As CAD systems write them beside dimensions and notes: a draughting model whose items
>         # are a camera and a mapped item that shows the part's shape. In the first view the map
>         # starts at the camera, in the second at a placement. Neither is a placement of a part.
>         origin = w.placement((0.0, 0.0, 0.0), Z, X)
>         frame = w.add("PLANAR_BOX('view',100.,100.,#%d)" % origin)
>         volume = w.add("VIEW_VOLUME(.PARALLEL.,#%d,500.,0.,.F.,0.,.F.,.F.,#%d)"
>                        % (w.point((0.0, 0.0, 0.0)), frame))
>         for k, from_camera in enumerate((True, False)):
>             camera = w.add("CAMERA_MODEL_D3('view %d',#%d,#%d)" % (k + 1, origin, volume))
>             start = camera if from_camera else w.placement((5.0, 6.0, 7.0), X, Y)
>             source = w.add("REPRESENTATION_MAP(#%d,#%d)" % (start, shape.rep))
>             item = w.add("MAPPED_ITEM('',#%d,#%d)" % (source, w.placement((1.0, 2.0, 3.0), Z, X)))
>             w.add("(CHARACTERIZED_OBJECT(*,*)CHARACTERIZED_REPRESENTATION()DRAUGHTING_MODEL()"
>                   "REPRESENTATION('view %d',(#%d,#%d),#%d))" % (k + 1, camera, item, shape.ctx))
>     single(out, 'box_saved_view.stp', 'valid', [box()], ap='AP242', extra=saved_views)
>
>     # --- a solid that no representation lists, and a shape without units -------------------------
>     def no_part(xp, name=''):
>         return dict(name=name, length=1.0, angle=1.0, stated=-1.0, measured=-1.0, solids=[xp])
>     single(out, 'box_loose_solid.stp', 'damaged', [],
>            extra=lambda w, shape: emit_solid(w, box(), shape.u),
>            expected=lambda w, sh, more: [no_part(more[1])],
>            diags=lambda w, sh, more: [
>                ('step.solid_without_representation', more[0], w.line_of(more[0]), 1)])
>
>     def drop_context(w, text):
>         old = [l for l in text.split('\n') if 'ADVANCED_BREP_SHAPE_REPRESENTATION(' in l][0]
>         return text.replace(old, old[:old.rindex(',')] + ',$);'), len(w.items)
>     single(out, 'box_no_units.stp', 'damaged', [box()], text_edit=drop_context,
>            expected=lambda w, sh, more: [no_part(sh.solids[0][1], sh.name)],
>            diags=lambda w, sh, more: [('step.no_units', sh.rep, w.line_of(sh.rep), 1)])
>
>     # --- a vertex moved off its curves by a known amount ----------------------------------------
>     for fname, u, delta in (('box_displaced_vertex.stp', Units(), (0.0, 0.006, 0.008)),
>                             ('box_inch_displaced_vertex.stp', Units('inch'),
>                              (0.0, 0.0006 * 25.4, 0.0008 * 25.4))):
>         s = box()
>         moved = 7
>         s.verts[moved] = add(s.verts[moved], delta)
>         k = u.len
>         conv = lambda p: tuple(scaled(c, k) for c in p)
>         gap = 0.0
>         for (c, v0, v1, _) in s.edges:
>             if moved in (v0, v1):
>                 g = s.curves[c]
>                 gap = max(gap, point_line_distance(conv(s.verts[moved]), conv(g.o), g.frame[1]))
>         single(out, fname, 'tolerance', [s], u, check=False, measured=gap,
>                diags=lambda w, sh, m: [('brep.gap', sh.solids[0][0], 0, 1)])
>
>     # --- edges on B-spline curves, a hyperbola and a parabola -----------------------------------
>     # The fitted curves miss their faces by less than the tenth of a micron this file states.
>     single(out, 'cylinder_cross_hole.stp', 'fitted',
>            [cross_hole_solid('cross hole', 8.0, 10.0, 3.0)], genus=1, uncertainty=1e-4)
>     single(out, 'cone_two_cuts.stp', 'valid', [cut_cone_solid('cut cone', 12.0, 15.0, 5.0, 9.0)])
>     # Round features whose kinds are known: what the recogniser is tested against.
>     single(out, 'plate_features.stp', 'valid',
>            [plate_features_solid('plate with features', (78.0, 46.0, 10.0), PLATE_FEATURES)],
>            genus=4)
>     bands = lambda elevate=0, split=False: sphere_bands_solid('bands', (1.0, -2.0, 3.0), 12.0, -4.0,
>                                                               5.0, elevate, split)
>     single(out, 'sphere_bands.stp', 'valid', [bands()], ap='AP242')
>     # Two vertices just before the place where the closed curve starts: each is nearest to the
>     # curve just before its end, and one of the two edges runs on past that place.
>     single(out, 'sphere_bands_split_at_seam.stp', 'valid', [bands(split=True)])
>     # A torus face bounded in both of its angles, away from the places a fixed probe would try.
>     single(out, 'torus_piece.stp', 'valid',
>            [torus_piece_solid('torus piece', (2.0, -1.0, 4.0), 14.0, 4.0, 0.3, 0.85)])
>
>     # --- the same ball with its upper circle written so that it cannot be evaluated --------------
>     curve_of = lambda sh: sh.solids[0][1]['ids']['curve'][1]
>     one_at_curve = lambda code: (lambda w, sh, m: [(code, curve_of(sh), w.line_of(curve_of(sh)), 1)])
>     # Degree 18: a curve a reader can draw, above the degree that is evaluated.
>     single(out, 'sphere_bands_degree_18.stp', 'refused', [bands(16)],
>            diags=one_at_curve('step.unsupported_curve'))
>     _, _, good_weights, _ = circle_as_spline((0.0, 0.0, 0.0), 1.0)
>     for fname, code, wrong in (
>             ('sphere_bands_negative_weight.stp', 'step.invalid_geometry',
>              dict(weights=[-w if i == 3 else w for i, w in enumerate(good_weights)])),
>             ('sphere_bands_decreasing_knots.stp', 'step.invalid_geometry',
>              dict(knots=[0.0, 0.0, 0.0, 1.0, 1.0, 3.0, 3.0, 2.0, 2.0, 4.0, 4.0, 4.0])),
>             ('sphere_bands_no_points.stp', 'step.invalid_instance', dict(points=False))):
>         s = bands()
>         g = s.curves[1]
>         g.written = lambda w, k, data=g.data, wrong=wrong: (write_spline(w, data, k, **wrong),
>                                                             'b_spline')
>         single(out, fname, 'refused', [s], check=False, diags=one_at_curve(code))
>
>
> # ------------------------------------------------------------------------------------ assemblies
> def write_assembly(out, fname, mechanism, swapped=False, cycle=False):
>     w = Writer(fname[:-4])
>     mm, inch = Units(), Units('inch', 'deg')
>     plate_s = box_solid('plate', (0.0, 0.0, 0.0), (80.0, 60.0, 8.0))
>     bolt_s = cylinder_solid('bolt', (0.0, 0.0, 0.0), 4.0, 20.0)
>     pin_s = frustum_solid('pin', (0.0, 0.0, 0.0), 1.5, 2.5, 12.0)
>     for s in (plate_s, bolt_s, pin_s):
>         check_solid(s, 0)
>     plate = Shape(w, 'plate', mm, [plate_s], indirect=True)
>     bolt = Shape(w, 'bolt', inch, [bolt_s], indirect=False)
>     pin = Shape(w, 'pin', mm, [pin_s], indirect=True)
>     pin_set = Shape(w, 'pin_set', mm)
>     root = Shape(w, 'plate_assembly', mm)
>     tree = {}
>     count = [0]
>
>     def place(parent, child, name, o, axis, ref, child_frame=None, geometric_only=False):
>         """One occurrence: `child` in `parent`, its frame `child_frame` put onto (o, axis, ref)."""
>         count[0] += 1
>         if child_frame:
>             item_c = w.placement(child_frame[0], child_frame[1], child_frame[2], child.u.len)
>             child.items.append(item_c)
>             fc = make_frame(tuple(scaled(c, child.u.len) for c in child_frame[0]), child_frame[1],
>                             child_frame[2])
>         else:
>             item_c, fc = child.origin, IDENT
>         item_p = w.placement(o, axis, ref, parent.u.len)
>         fp = make_frame(tuple(scaled(c, parent.u.len) for c in o), axis, ref)
>         # An occurrence is named by its usage where there is one, else by its mapped item.
>         named = name + '_usage' if mechanism == 'mapped' and not geometric_only else name
>         if parent is not child:
>             tree.setdefault(parent.name, []).append((named, child, compose(fp, inverse(fc))))
>         if mechanism == 'nauo':
>             parent.items.append(item_p)
>             nauo = w.add("NEXT_ASSEMBLY_USAGE_OCCURRENCE('%d','%s','',#%d,#%d,$)" %
>                          (count[0], name, parent.pd, child.pd))
>             pds = w.add("PRODUCT_DEFINITION_SHAPE('Placement','Placement of an item',#%d)" % nauo)
>             first, second = (item_c, child.rep), (item_p, parent.rep)
>             if swapped and name == 'bolt_2':
>                 first, second = second, first
>             idt = w.add("ITEM_DEFINED_TRANSFORMATION('','',#%d,#%d)" % (first[0], second[0]))
>             rr = w.add("(REPRESENTATION_RELATIONSHIP('','',#%d,#%d)"
>                        "REPRESENTATION_RELATIONSHIP_WITH_TRANSFORMATION(#%d)"
>                        "SHAPE_REPRESENTATION_RELATIONSHIP())" % (first[1], second[1], idt))
>             w.add("CONTEXT_DEPENDENT_SHAPE_REPRESENTATION(#%d,#%d)" % (rr, pds))
>         else:
>             # The bolt's solid is mapped directly, the other shapes through their representation.
>             mapped = child.rep
>             rmap = w.add("REPRESENTATION_MAP(#%d,#%d)" % (item_c, mapped))
>             mi = w.add("MAPPED_ITEM('%s',#%d,#%d)" % (name, rmap, item_p))
>             parent.items.append(mi)
>             if not geometric_only:
>                 nauo = w.add("NEXT_ASSEMBLY_USAGE_OCCURRENCE('%d','%s','',#%d,#%d,$)" %
>                              (count[0], name + '_usage', parent.pd, child.pd))
>                 pds = w.add("PRODUCT_DEFINITION_SHAPE('Placement','Placement of an item',#%d)" %
>                             nauo)
>                 sr = w.add("SHAPE_REPRESENTATION('',(#%d),#%d)" % (mi, parent.ctx))
>                 w.add("SHAPE_DEFINITION_REPRESENTATION(#%d,#%d)" % (pds, sr))
>
>     c30, s30 = math.cos(math.radians(30.0)), math.sin(math.radians(30.0))
>     place(root, plate, 'plate_1', (0.0, 0.0, 0.0), Z, X)
>     place(root, bolt, 'bolt_1', (10.0, 10.0, 8.0), Z, X)
>     place(root, bolt, 'bolt_2', (70.0, 10.0, 8.0), Z, X, child_frame=((0.0, 0.0, 2.54), Z, Y))
>     place(root, bolt, 'bolt_3', (70.0, 50.0, 0.0), neg(Z), X)
>     place(root, bolt, 'bolt_4', (10.0, 50.0, 8.0), Z, (c30, s30, 0.0))
>     place(root, pin_set, 'pinset_1', (40.0, 30.0, 8.0), Z, Y)
>     place(root, pin_set, 'pinset_2', (40.0, 30.0, 0.0), neg(Z), X)
>     place(pin_set, pin, 'pin_1', (-5.0, 0.0, 0.0), Z, X, geometric_only=True)
>     place(pin_set, pin, 'pin_2', (5.0, 0.0, 0.0), X, Z, geometric_only=True)
>     if cycle:
>         place(pin_set, pin_set, 'pinset_in_itself', (0.0, 0.0, 30.0), Z, X)
>     for sh in (plate, bolt, pin, pin_set, root):
>         sh.close()
>
>     occurrences = []
>
>     def expand(shape, path, to_root):
>         occurrences.append((path, shape.name if shape.solids else '', to_root))
>         for (name, child, t) in tree.get(shape.name, []):
>             expand(child, path + '/' + name, compose(to_root, t))
>     expand(root, root.name, IDENT)
>     parts = [sh.expected_part() for sh in (plate, bolt, pin)]
>     diags = [('step.placement_order', 0, 0, 1)] if swapped else []
>     if cycle:
>         diags.append(('step.assembly_cycle', 0, 0, 1))
>     out.file(fname, 'assembly', w.text(), len(w.items), parts, occurrences, diags)
>
>
> def main(argv):
>     if len(argv) != 2:
>         sys.exit('usage: gen_step_fixtures.py <output directory>')
>     os.makedirs(argv[1], exist_ok=True)
>     out = Out(argv[1])
>     write_parts(out)
>     write_assembly(out, 'assembly_nauo.stp', 'nauo')
>     write_assembly(out, 'assembly_mapped.stp', 'mapped')
>     write_assembly(out, 'assembly_swapped.stp', 'nauo', swapped=True)
>     write_assembly(out, 'assembly_cycle.stp', 'nauo', cycle=True)
>     out.finish()
>     print('%d files written to %s' % (out.count, argv[1]))
>
>
> if __name__ == '__main__':
>     main(sys.argv)
> ```
<!-- context:end -->

## Connections
- [[E14 the table of what the test files must read as is one statement for each file; as one initializer it ran MSVC out of heap space (C1060) at the 51st file]] - `rationale_for` [INFERRED]
- [[Geo]] - `contains` [EXTRACTED]
- [[Out]] - `contains` [EXTRACTED]
- [[P1.4 test-file generator and the 38 generated models]] - `implements` [INFERRED]
- [[Shape_3]] - `contains` [EXTRACTED]
- [[Solid_3]] - `contains` [EXTRACTED]
- [[T10 test STEP files are generated by our own Python script and committed under testsdatastep]] - `rationale_for` [INFERRED]
- [[Test files from our own Python script box, cylinder, sphere, torus, cone, bracket, assembly, unit variants, damaged copies]] - `references` [INFERRED]
- [[Trying it fg inspect and fg view on a generated test model; exit codes 0, 2 and 1]] - `references` [INFERRED]
- [[Units_1]] - `contains` [EXTRACTED]
- [[Writer_1]] - `contains` [EXTRACTED]
- [[Writes the STEP test files of testsdatastep and the values the C++ tests…]] - `rationale_for` [EXTRACTED]
- [[add()_3]] - `contains` [EXTRACTED]
- [[box_solid()]] - `contains` [EXTRACTED]
- [[box_void_solid()]] - `contains` [EXTRACTED]
- [[bracket_solid()]] - `contains` [EXTRACTED]
- [[check_solid()]] - `contains` [EXTRACTED]
- [[circle_as_spline()]] - `contains` [EXTRACTED]
- [[compose()_1]] - `contains` [EXTRACTED]
- [[cone_apex_solid()]] - `contains` [EXTRACTED]
- [[cone_bare_apex_solid()]] - `contains` [EXTRACTED]
- [[cross()_6]] - `contains` [EXTRACTED]
- [[cross_hole_solid()]] - `contains` [EXTRACTED]
- [[cstr()]] - `contains` [EXTRACTED]
- [[curve_param()]] - `contains` [EXTRACTED]
- [[curve_point()]] - `contains` [EXTRACTED]
- [[curve_tangent()]] - `contains` [EXTRACTED]
- [[cut_cone_solid()]] - `contains` [EXTRACTED]
- [[cut_cylinder_solid()]] - `contains` [EXTRACTED]
- [[cylinder_solid()]] - `contains` [EXTRACTED]
- [[div()]] - `contains` [EXTRACTED]
- [[dot()_7]] - `contains` [EXTRACTED]
- [[dump_geo()]] - `contains` [EXTRACTED]
- [[dump_part()]] - `contains` [EXTRACTED]
- [[edge_range()]] - `contains` [EXTRACTED]
- [[emit_solid()]] - `contains` [EXTRACTED]
- [[fitted_closed_spline()]] - `contains` [EXTRACTED]
- [[flag()]] - `contains` [EXTRACTED]
- [[frame12()]] - `contains` [EXTRACTED]
- [[frustum_solid()]] - `contains` [EXTRACTED]
- [[hx()]] - `contains` [EXTRACTED]
- [[inverse()_1]] - `contains` [EXTRACTED]
- [[main()_6]] - `contains` [EXTRACTED]
- [[make_frame()_1]] - `contains` [EXTRACTED]
- [[math]] - `imports` [EXTRACTED]
- [[mul()]] - `contains` [EXTRACTED]
- [[neg()]] - `contains` [EXTRACTED]
- [[norm()_4]] - `contains` [EXTRACTED]
- [[os]] - `imports` [EXTRACTED]
- [[overlapping_boxes_solid()]] - `contains` [EXTRACTED]
- [[plate_features_solid()]] - `contains` [EXTRACTED]
- [[point_line_distance()]] - `contains` [EXTRACTED]
- [[real()]] - `contains` [EXTRACTED]
- [[reversed_loop()]] - `contains` [EXTRACTED]
- [[rotate()_1]] - `contains` [EXTRACTED]
- [[rounded_cylinder_solid()]] - `contains` [EXTRACTED]
- [[scaled()]] - `contains` [EXTRACTED]
- [[shell_stats()]] - `contains` [EXTRACTED]
- [[single()]] - `contains` [EXTRACTED]
- [[sphere_bands_solid()]] - `contains` [EXTRACTED]
- [[sphere_cap_solid()]] - `contains` [EXTRACTED]
- [[sphere_solid()]] - `contains` [EXTRACTED]
- [[spline_geo()]] - `contains` [EXTRACTED]
- [[spline_point()]] - `contains` [EXTRACTED]
- [[sub()_1]] - `contains` [EXTRACTED]
- [[surf_project()]] - `contains` [EXTRACTED]
- [[sys]] - `imports` [EXTRACTED]
- [[to_world()_2]] - `contains` [EXTRACTED]
- [[torus_piece_solid()]] - `contains` [EXTRACTED]
- [[torus_solid()]] - `contains` [EXTRACTED]
- [[tw()]] - `contains` [EXTRACTED]
- [[unit()_13]] - `contains` [EXTRACTED]
- [[vec3()]] - `contains` [EXTRACTED]
- [[wedge_solid()]] - `contains` [EXTRACTED]
- [[write_assembly()]] - `contains` [EXTRACTED]
- [[write_parts()]] - `contains` [EXTRACTED]
- [[write_spline()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_317