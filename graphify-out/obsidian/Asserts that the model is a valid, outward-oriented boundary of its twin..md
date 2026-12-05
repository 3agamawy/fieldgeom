---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Fixture Generator Geometry"
location: "L336"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# Asserts that the model is a valid, outward-oriented boundary of its twin.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:336-360](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:336)

```python
    """Asserts that the model is a valid, outward-oriented boundary of its twin."""
    tol = 1e-9
    for (c, v0, v1, same) in s.edges:
        g = s.curves[c]
        t0, t1 = edge_range(g, s.verts[v0], s.verts[v1], same, v0 == v1)
        assert norm(sub(curve_point(g, t0), s.verts[v0])) < tol, (s.name, 'edge start')
        assert norm(sub(curve_point(g, t1), s.verts[v1])) < tol, (s.name, 'edge end')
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
```
<!-- context:end -->

## Connections
- [[check_solid()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Fixture_Generator_Geometry