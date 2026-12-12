---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 307"
location: "L1599"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_307
---

# write_parts()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1599](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1599)

```python
def write_parts(out):
    box = lambda name='box': box_solid(name, (0.0, 0.0, 0.0), (40.0, 30.5, 12.7))
    single(out, 'box.stp', 'valid', [box()])
    single(out, 'box_inch.stp', 'units', [box()], Units('inch', 'deg'))
    single(out, 'box_metre.stp', 'units', [box()], Units('m'))

    s = box()
    for e, how in ((0, 'surface_curve'), (1, 'seam_curve'), (2, 'intersection_curve'),
                   (3, 'trimmed_curve')):
        s.wrap[e] = how
    single(out, 'box_wrapped_curves.stp', 'valid', [s], indirect=True)

    s = cylinder_solid('cylinder', (5.0, -3.0, 2.0), 7.5, 22.0, seam=True)
    s.wrap[0], s.wrap[2] = 'surface_curve', 'seam_curve'
    single(out, 'cylinder_seam.stp', 'valid', [s], ap='AP203', indirect=True)
    single(out, 'cylinder_seamless.stp', 'valid',
           [cylinder_solid('cylinder', (5.0, -3.0, 2.0), 7.5, 22.0, seam=False)])
    single(out, 'cylinder_inch.stp', 'units',
           [cylinder_solid('cylinder', (5.0, -3.0, 2.0), 7.5, 22.0, seam=True)], Units('inch'))
    single(out, 'sphere_seam.stp', 'valid', [sphere_solid('sphere', (1.0, 2.0, 3.0), 12.5)],
           ap='AP242')
    single(out, 'sphere_vertex_loop.stp', 'valid',
           [sphere_solid('sphere', (1.0, 2.0, 3.0), 12.5, vertex_loop=True)])
    single(out, 'torus.stp', 'valid', [torus_solid('torus', (0.0, 0.0, 5.0), 20.0, 6.0)], genus=1)
    frustum = lambda: frustum_solid('frustum', (0.0, 0.0, 0.0), 6.0, 11.0, 15.0)
    single(out, 'cone_frustum.stp', 'valid', [frustum()])
    single(out, 'cone_frustum_inch_deg.stp', 'units', [frustum()], Units('inch', 'deg'))
    single(out, 'cone_apex.stp', 'valid', [cone_apex_solid('cone', (2.0, 3.0, 0.0), 9.0, 14.0)])
    single(out, 'cone_bare_apex.stp', 'valid',
           [cone_bare_apex_solid('cone', (2.0, 3.0, 0.0), 9.0, 14.0)])
    single(out, 'cylinder_cut.stp', 'valid',
           [cut_cylinder_solid('cut cylinder', (0.0, 0.0, 0.0), 8.0, 20.0, math.radians(25.0))])
    single(out, 'cylinder_rounded.stp', 'valid',
           [rounded_cylinder_solid('rounded cylinder', 10.0, 16.0, 3.0)])
    single(out, 'bracket.stp', 'valid', [bracket_solid('bracket')], genus=2, indirect=True)
    single(out, 'bracket_inch.stp', 'units', [bracket_solid('bracket')], Units('inch', 'deg'),
           genus=2)
    single(out, 'box_void.stp', 'valid', [box_void_solid('box with void')])
    # Sound for the reader, but not the boundary of a solid: no twin to check it against.
    single(out, 'box_overlapping.stp', 'valid',
           [overlapping_boxes_solid('overlapping boxes', (0.0, 0.0, 0.0), (40.0, 30.5, 12.7),
                                    (20.0, 10.0, 4.0))], check=False,
           diags=lambda w, sh, m: [
               ('brep.shell_in_pieces', sh.solids[0][1]['ids']['shell'][0], 0, 1)])
    single(out, 'sphere_cap.stp', 'valid', [sphere_cap_solid('sphere cap')])
    # Not checked here: the check steps 0.02 mm off every face, which is more than this solid is
    # thick beside its fold. The C++ tests compare it with its twin instead.
    single(out, 'wedge.stp', 'valid', [wedge_solid('wedge')], check=False)

    # --- damaged copies of the box --------------------------------------------------------------
    s = box()
    s.shells = [([0, 1, 2, 3, 4], False)]
    s.faces = s.faces[:5]
    single(out, 'box_missing_face.stp', 'damaged', [s], check=False,
           diags=lambda w, sh, m: [('brep.boundary_edge', 0, 0, 4),
                                   ('brep.shell_not_closed', sh.solids[0][1]['ids']['shell'][0], 0, 1)])

    s = box()
    e, fwd = s.faces[2][2][0][1]
    s.faces[2][2][0][1] = (e, not fwd)
    single(out, 'box_reversed_edge.stp', 'damaged', [s], check=False,
           diags=lambda w, sh, m: [
               ('brep.open_loop', sh.solids[0][1]['ids']['face'][2], 0, 1),
               ('brep.misoriented_edge', sh.solids[0][1]['ids']['edge'][e], 0, 1),
               ('brep.shell_not_closed', sh.solids[0][1]['ids']['shell'][0], 0, 1)])

    s = box()
    shared = s.faces[5][2][0][0][0]  # an edge of the top face gets a third face: a fin
    _, v0, v1, _ = s.edges[shared]
    p0, p1 = s.verts[v0], s.verts[v1]
    w0, w1 = s.v(add(p0, (0.0, 0.0, 5.0))), s.v(add(p1, (0.0, 0.0, 5.0)))
    f1, f2, f3 = s.seg(v1, w1), s.seg(w1, w0), s.seg(w0, v0)
    side = unit(cross(sub(p1, p0), Z))
    s.f(s.plane(p0, side, unit(sub(p1, p0))), True,
        [[(shared, True), (f1, True), (f2, True), (f3, True)]])
    single(out, 'box_fin.stp', 'damaged', [s], check=False,
           diags=lambda w, sh, m: [
               ('brep.nonmanifold_edge', sh.solids[0][1]['ids']['edge'][shared], 0, 1),
               ('brep.boundary_edge', 0, 0, 3),
               ('brep.shell_not_closed', sh.solids[0][1]['ids']['shell'][0], 0, 1)])
```
*… 233 more lines: [tools/gen_step_fixtures.py:1599-1911](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1599)*
<!-- context:end -->

## Connections
- [[Units_1]] - `calls` [EXTRACTED]
- [[add()_3]] - `calls` [EXTRACTED]
- [[box_solid()]] - `calls` [EXTRACTED]
- [[box_void_solid()]] - `calls` [EXTRACTED]
- [[bracket_solid()]] - `calls` [EXTRACTED]
- [[bspline_curve()]] - `indirect_call` [INFERRED]
- [[bspline_surface()]] - `indirect_call` [INFERRED]
- [[circle_as_spline()]] - `calls` [EXTRACTED]
- [[cone_apex_solid()]] - `calls` [EXTRACTED]
- [[cone_bare_apex_solid()]] - `calls` [EXTRACTED]
- [[cross()_6]] - `calls` [EXTRACTED]
- [[cross_hole_solid()]] - `calls` [EXTRACTED]
- [[cut_cone_solid()]] - `calls` [EXTRACTED]
- [[cut_cylinder_solid()]] - `calls` [EXTRACTED]
- [[cylinder_solid()]] - `calls` [EXTRACTED]
- [[drop_context()]] - `indirect_call` [INFERRED]
- [[emit_solid()]] - `calls` [EXTRACTED]
- [[end_patch()]] - `indirect_call` [INFERRED]
- [[extrusion()]] - `indirect_call` [INFERRED]
- [[frustum_solid()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[main()_8]] - `calls` [EXTRACTED]
- [[math]] - `calls` [EXTRACTED]
- [[no_part()]] - `contains` [EXTRACTED]
- [[open_shell()]] - `indirect_call` [INFERRED]
- [[overlapping_boxes_solid()]] - `calls` [EXTRACTED]
- [[plate_features_solid()]] - `calls` [EXTRACTED]
- [[point_line_distance()]] - `calls` [EXTRACTED]
- [[rational_curve()]] - `indirect_call` [INFERRED]
- [[revolution()]] - `indirect_call` [INFERRED]
- [[rounded_cylinder_solid()]] - `calls` [EXTRACTED]
- [[saved_views()]] - `indirect_call` [INFERRED]
- [[scaled()]] - `calls` [EXTRACTED]
- [[single()]] - `calls` [EXTRACTED]
- [[single_unbalanced()]] - `contains` [EXTRACTED]
- [[sphere_bands_solid()]] - `calls` [EXTRACTED]
- [[sphere_cap_solid()]] - `calls` [EXTRACTED]
- [[sphere_solid()]] - `calls` [EXTRACTED]
- [[sub()_1]] - `calls` [EXTRACTED]
- [[torus_piece_solid()]] - `calls` [EXTRACTED]
- [[torus_solid()]] - `calls` [EXTRACTED]
- [[truncate()]] - `indirect_call` [INFERRED]
- [[unbalance()]] - `contains` [EXTRACTED]
- [[unbalanced_diags()]] - `contains` [EXTRACTED]
- [[unit()_13]] - `calls` [EXTRACTED]
- [[unknown()]] - `indirect_call` [INFERRED]
- [[wedge_solid()]] - `calls` [EXTRACTED]
- [[write_spline()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_307