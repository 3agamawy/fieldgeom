---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 1"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_1
---

# Attrs

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Attrs` · in [[reader_impl.h]] · [src/step/reader_impl.h:36](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:36)

```cpp
// The attributes the reader uses, looked up once by name in the entity table.
struct Attrs {
  Attr item_name, coordinates, direction_ratios, vector_orientation, location, axis, ref_direction;
  Attr line_pnt, line_dir, conic_position, circle_radius, semi_axis_1, semi_axis_2;
  Attr semi_axis, semi_imag_axis, focal_dist;
  Attr basis_curve, curve_3d;
  Attr spline_degree, control_points_list, knot_multiplicities, spline_knots, weights_data;
  Attr surface_u_degree, surface_v_degree, surface_points, surface_weights;
  Attr u_multiplicities, v_multiplicities, u_knots, v_knots;
  Attr swept_curve, extrusion_axis, axis_position, axis1, trimmed_sense;
  Attr surface_position, cylinder_radius, cone_radius, cone_semi_angle, sphere_radius;
  Attr major_radius, minor_radius;
  Attr vertex_geometry, edge_start, edge_end, edge_geometry, edge_same_sense;
  Attr edge_element, edge_orientation, edge_list, loop_vertex, bound, bound_orientation;
  Attr face_bounds, face_geometry, face_same_sense;
  Attr cfs_faces, closed_shell_element, shell_orientation, outer, voids;
  Attr rep_name, rep_items, context_of_items, units, uncertainty;
  Attr dimensions, si_prefix, si_name, unit_name, conversion_factor;
  Attr value_component, unit_component;
  Attr mapping_origin, mapped_representation, mapping_source, mapping_target;
  Attr rep_1, rep_2, transformation_operator, transform_item_1, transform_item_2;
  Attr product_id, product_name, of_product, formation;
  Attr property_definition, representation_definition, used_representation;
  Attr usage_id, usage_name, relating, related;
  Attr representation_relation, represented_product_relation;
  Attrs();
};
```
<!-- context:end -->

## Connections
- [[Attr]] - `references` [EXTRACTED]
- [[Reader]] - `references` [EXTRACTED]
- [[axis]] - `defines` [EXTRACTED]
- [[axis1]] - `defines` [EXTRACTED]
- [[axis_position]] - `defines` [EXTRACTED]
- [[basis_curve]] - `defines` [EXTRACTED]
- [[bound]] - `defines` [EXTRACTED]
- [[bound_orientation]] - `defines` [EXTRACTED]
- [[cfs_faces]] - `defines` [EXTRACTED]
- [[circle_radius]] - `defines` [EXTRACTED]
- [[closed_shell_element]] - `defines` [EXTRACTED]
- [[cone_radius]] - `defines` [EXTRACTED]
- [[cone_semi_angle]] - `defines` [EXTRACTED]
- [[conic_position]] - `defines` [EXTRACTED]
- [[context_of_items]] - `defines` [EXTRACTED]
- [[control_points_list]] - `defines` [EXTRACTED]
- [[conversion_factor]] - `defines` [EXTRACTED]
- [[coordinates]] - `defines` [EXTRACTED]
- [[curve_3d]] - `defines` [EXTRACTED]
- [[cylinder_radius]] - `defines` [EXTRACTED]
- [[dimensions]] - `defines` [EXTRACTED]
- [[direction_ratios]] - `defines` [EXTRACTED]
- [[edge_element]] - `defines` [EXTRACTED]
- [[edge_end]] - `defines` [EXTRACTED]
- [[edge_geometry]] - `defines` [EXTRACTED]
- [[edge_list]] - `defines` [EXTRACTED]
- [[edge_orientation]] - `defines` [EXTRACTED]
- [[edge_same_sense]] - `defines` [EXTRACTED]
- [[edge_start]] - `defines` [EXTRACTED]
- [[extrusion_axis]] - `defines` [EXTRACTED]
- [[face_bounds]] - `defines` [EXTRACTED]
- [[face_geometry]] - `defines` [EXTRACTED]
- [[face_same_sense]] - `defines` [EXTRACTED]
- [[focal_dist]] - `defines` [EXTRACTED]
- [[formation]] - `defines` [EXTRACTED]
- [[item_name]] - `defines` [EXTRACTED]
- [[knot_multiplicities]] - `defines` [EXTRACTED]
- [[line_dir]] - `defines` [EXTRACTED]
- [[line_pnt]] - `defines` [EXTRACTED]
- [[location]] - `defines` [EXTRACTED]
- [[loop_vertex]] - `defines` [EXTRACTED]
- [[major_radius]] - `defines` [EXTRACTED]
- [[mapped_representation]] - `defines` [EXTRACTED]
- [[mapping_origin]] - `defines` [EXTRACTED]
- [[mapping_source]] - `defines` [EXTRACTED]
- [[mapping_target]] - `defines` [EXTRACTED]
- [[minor_radius]] - `defines` [EXTRACTED]
- [[of_product]] - `defines` [EXTRACTED]
- [[outer]] - `defines` [EXTRACTED]
- [[product_id]] - `defines` [EXTRACTED]
- [[product_name]] - `defines` [EXTRACTED]
- [[property_definition]] - `defines` [EXTRACTED]
- [[reader_impl.h]] - `contains` [EXTRACTED]
- [[ref_direction]] - `defines` [EXTRACTED]
- [[related]] - `defines` [EXTRACTED]
- [[relating]] - `defines` [EXTRACTED]
- [[rep_1]] - `defines` [EXTRACTED]
- [[rep_2]] - `defines` [EXTRACTED]
- [[rep_items]] - `defines` [EXTRACTED]
- [[rep_name]] - `defines` [EXTRACTED]
- [[representation_definition]] - `defines` [EXTRACTED]
- [[representation_relation]] - `defines` [EXTRACTED]
- [[represented_product_relation]] - `defines` [EXTRACTED]
- [[semi_axis]] - `defines` [EXTRACTED]
- [[semi_axis_1]] - `defines` [EXTRACTED]
- [[semi_axis_2]] - `defines` [EXTRACTED]
- [[semi_imag_axis]] - `defines` [EXTRACTED]
- [[shell_orientation]] - `defines` [EXTRACTED]
- [[si_name]] - `defines` [EXTRACTED]
- [[si_prefix]] - `defines` [EXTRACTED]
- [[sphere_radius]] - `defines` [EXTRACTED]
- [[spline_degree]] - `defines` [EXTRACTED]
- [[spline_knots]] - `defines` [EXTRACTED]
- [[surface_points]] - `defines` [EXTRACTED]
- [[surface_position]] - `defines` [EXTRACTED]
- [[surface_u_degree]] - `defines` [EXTRACTED]
- [[surface_v_degree]] - `defines` [EXTRACTED]
- [[surface_weights]] - `defines` [EXTRACTED]
- [[swept_curve]] - `defines` [EXTRACTED]
- [[transform_item_1]] - `defines` [EXTRACTED]
- [[transform_item_2]] - `defines` [EXTRACTED]
- [[transformation_operator]] - `defines` [EXTRACTED]
- [[trimmed_sense]] - `defines` [EXTRACTED]
- [[u_knots]] - `defines` [EXTRACTED]
- [[u_multiplicities]] - `defines` [EXTRACTED]
- [[uncertainty]] - `defines` [EXTRACTED]
- [[unit_component]] - `defines` [EXTRACTED]
- [[unit_name]] - `defines` [EXTRACTED]
- [[units_2]] - `defines` [EXTRACTED]
- [[usage_id]] - `defines` [EXTRACTED]
- [[usage_name]] - `defines` [EXTRACTED]
- [[used_representation]] - `defines` [EXTRACTED]
- [[v_knots]] - `defines` [EXTRACTED]
- [[v_multiplicities]] - `defines` [EXTRACTED]
- [[value_component]] - `defines` [EXTRACTED]
- [[vector_orientation]] - `defines` [EXTRACTED]
- [[vertex_geometry]] - `defines` [EXTRACTED]
- [[voids]] - `defines` [EXTRACTED]
- [[weights_data]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_1