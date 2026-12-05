---
source_file: "src/step/reader.cpp"
type: "code"
community: "Entity Schema Table"
location: "L13"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Entity_Schema_Table
---

# Attrs::Attrs()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Attrs::Attrs` · in [[reader.cpp]] · [src/step/reader.cpp:13](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:13)

```cpp
Attrs::Attrs() {
  const Schema& s = Schema::get();
  item_name = s.attr(Ent::REPRESENTATION_ITEM, "name");
  coordinates = s.attr(Ent::CARTESIAN_POINT, "coordinates");
  direction_ratios = s.attr(Ent::DIRECTION, "direction_ratios");
  vector_orientation = s.attr(Ent::VECTOR, "orientation");
  location = s.attr(Ent::PLACEMENT, "location");
  axis = s.attr(Ent::AXIS2_PLACEMENT_3D, "axis");
  ref_direction = s.attr(Ent::AXIS2_PLACEMENT_3D, "ref_direction");
  line_pnt = s.attr(Ent::LINE, "pnt");
  line_dir = s.attr(Ent::LINE, "dir");
  conic_position = s.attr(Ent::CONIC, "position");
  circle_radius = s.attr(Ent::CIRCLE, "radius");
  semi_axis_1 = s.attr(Ent::ELLIPSE, "semi_axis_1");
  semi_axis_2 = s.attr(Ent::ELLIPSE, "semi_axis_2");
  basis_curve = s.attr(Ent::TRIMMED_CURVE, "basis_curve");
  curve_3d = s.attr(Ent::SURFACE_CURVE, "curve_3d");
  spline_degree = s.attr(Ent::B_SPLINE_CURVE, "degree");
  control_points_list = s.attr(Ent::B_SPLINE_CURVE, "control_points_list");
  knot_multiplicities = s.attr(Ent::B_SPLINE_CURVE_WITH_KNOTS, "knot_multiplicities");
  spline_knots = s.attr(Ent::B_SPLINE_CURVE_WITH_KNOTS, "knots");
  weights_data = s.attr(Ent::RATIONAL_B_SPLINE_CURVE, "weights_data");
  surface_position = s.attr(Ent::ELEMENTARY_SURFACE, "position");
  cylinder_radius = s.attr(Ent::CYLINDRICAL_SURFACE, "radius");
  cone_radius = s.attr(Ent::CONICAL_SURFACE, "radius");
  cone_semi_angle = s.attr(Ent::CONICAL_SURFACE, "semi_angle");
  sphere_radius = s.attr(Ent::SPHERICAL_SURFACE, "radius");
  major_radius = s.attr(Ent::TOROIDAL_SURFACE, "major_radius");
  minor_radius = s.attr(Ent::TOROIDAL_SURFACE, "minor_radius");
  vertex_geometry = s.attr(Ent::VERTEX_POINT, "vertex_geometry");
  edge_start = s.attr(Ent::EDGE, "edge_start");
  edge_end = s.attr(Ent::EDGE, "edge_end");
  edge_geometry = s.attr(Ent::EDGE_CURVE, "edge_geometry");
  edge_same_sense = s.attr(Ent::EDGE_CURVE, "same_sense");
  edge_element = s.attr(Ent::ORIENTED_EDGE, "edge_element");
  edge_orientation = s.attr(Ent::ORIENTED_EDGE, "orientation");
  edge_list = s.attr(Ent::PATH, "edge_list");
  loop_vertex = s.attr(Ent::VERTEX_LOOP, "loop_vertex");
  bound = s.attr(Ent::FACE_BOUND, "bound");
  bound_orientation = s.attr(Ent::FACE_BOUND, "orientation");
  face_bounds = s.attr(Ent::FACE, "bounds");
  face_geometry = s.attr(Ent::FACE_SURFACE, "face_geometry");
  face_same_sense = s.attr(Ent::FACE_SURFACE, "same_sense");
  cfs_faces = s.attr(Ent::CONNECTED_FACE_SET, "cfs_faces");
  closed_shell_element = s.attr(Ent::ORIENTED_CLOSED_SHELL, "closed_shell_element");
  shell_orientation = s.attr(Ent::ORIENTED_CLOSED_SHELL, "orientation");
  outer = s.attr(Ent::MANIFOLD_SOLID_BREP, "outer");
  voids = s.attr(Ent::BREP_WITH_VOIDS, "voids");
  rep_name = s.attr(Ent::REPRESENTATION, "name");
  rep_items = s.attr(Ent::REPRESENTATION, "items");
  context_of_items = s.attr(Ent::REPRESENTATION, "context_of_items");
  units = s.attr(Ent::GLOBAL_UNIT_ASSIGNED_CONTEXT, "units");
  uncertainty = s.attr(Ent::GLOBAL_UNCERTAINTY_ASSIGNED_CONTEXT, "uncertainty");
  dimensions = s.attr(Ent::NAMED_UNIT, "dimensions");
  si_prefix = s.attr(Ent::SI_UNIT, "prefix");
  si_name = s.attr(Ent::SI_UNIT, "name");
  unit_name = s.attr(Ent::CONVERSION_BASED_UNIT, "name");
  conversion_factor = s.attr(Ent::CONVERSION_BASED_UNIT, "conversion_factor");
  value_component = s.attr(Ent::MEASURE_WITH_UNIT, "value_component");
  unit_component = s.attr(Ent::MEASURE_WITH_UNIT, "unit_component");
  mapping_origin = s.attr(Ent::REPRESENTATION_MAP, "mapping_origin");
  mapped_representation = s.attr(Ent::REPRESENTATION_MAP, "mapped_representation");
  mapping_source = s.attr(Ent::MAPPED_ITEM, "mapping_source");
  mapping_target = s.attr(Ent::MAPPED_ITEM, "mapping_target");
  rep_1 = s.attr(Ent::REPRESENTATION_RELATIONSHIP, "rep_1");
  rep_2 = s.attr(Ent::REPRESENTATION_RELATIONSHIP, "rep_2");
  transformation_operator =
      s.attr(Ent::REPRESENTATION_RELATIONSHIP_WITH_TRANSFORMATION, "transformation_operator");
  transform_item_1 = s.attr(Ent::ITEM_DEFINED_TRANSFORMATION, "transform_item_1");
  transform_item_2 = s.attr(Ent::ITEM_DEFINED_TRANSFORMATION, "transform_item_2");
  product_id = s.attr(Ent::PRODUCT, "id");
  product_name = s.attr(Ent::PRODUCT, "name");
  of_product = s.attr(Ent::PRODUCT_DEFINITION_FORMATION, "of_product");
  formation = s.attr(Ent::PRODUCT_DEFINITION, "formation");
  property_definition = s.attr(Ent::PROPERTY_DEFINITION, "definition");
  representation_definition = s.attr(Ent::PROPERTY_DEFINITION_REPRESENTATION, "definition");
  used_representation = s.attr(Ent::PROPERTY_DEFINITION_REPRESENTATION, "used_representation");
  usage_id = s.attr(Ent::PRODUCT_DEFINITION_RELATIONSHIP, "id");
  usage_name = s.attr(Ent::PRODUCT_DEFINITION_RELATIONSHIP, "name");
  relating = s.attr(Ent::PRODUCT_DEFINITION_RELATIONSHIP, "relating_product_definition");
```
*… 6 more lines: [src/step/reader.cpp:13-98](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:13)*
<!-- context:end -->

## Connections
- [[dot-attr()]] - `calls` [INFERRED]
- [[dot-get()_1]] - `calls` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Entity_Schema_Table