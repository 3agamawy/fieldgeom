---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Fixture Solid Builders"
location: "L554"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# A bent plate: two legs joined by a bend, one hole through each leg. Genus 2.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:554-578](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:554)

```python
    """A bent plate: two legs joined by a bend, one hole through each leg. Genus 2."""
    t, rf, w, l1, l2 = 4.0, 3.0, 24.0, 40.0, 32.0
    c = t + rf
    big = 1000.0
    hx, hy, rh1 = 26.0, 12.0, 4.0   # hole through the horizontal leg, along z
    hz, hy2, rh2 = 21.0, 12.0, 3.5  # hole through the vertical leg, along x
    axis_o = (c, 0.0, c)
    profile = ('i', ('u', ('box', (0.0, 0.0, 0.0), (l1, w, t)), ('box', (0.0, 0.0, 0.0), (t, w, l2)),
                     ('d', ('box', (0.0, 0.0, 0.0), (c, w, c)), ('cyl', axis_o, Y, rf, -big, big))),
               ('u', ('half', (c, 0.0, 0.0), neg(X)), ('half', (0.0, 0.0, c), neg(Z)),
                ('cyl', axis_o, Y, c, -big, big)))
    twin = ('d', ('d', profile, ('cyl', (hx, hy, 0.0), Z, rh1, -big, big)),
            ('cyl', (0.0, hy2, hz), X, rh2, -big, big))
    s = Solid(name, twin)
    pts = [(c, 0.0), (l1, 0.0), (l1, t), (c, t), (t, c), (t, l2), (0.0, l2), (0.0, c)]
    arcs = {3: (rf, False), 7: (c, True)}  # profile edge -> (radius, runs with its circle)
    va = [s.v((x, 0.0, z)) for (x, z) in pts]
    vb = [s.v((x, w, z)) for (x, z) in pts]
    ea, eb = [], []
    for k in range(8):
        n = (k + 1) % 8
        for (vs, ys, out) in ((va, 0.0, ea), (vb, w, eb)):
            if k in arcs:
                r, same = arcs[k]
                out.append(s.e(s.circle((c, ys, c), neg(Y), X, r), vs[k], vs[n], same))
```
<!-- context:end -->

## Connections
- [[bracket_solid()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Fixture_Solid_Builders