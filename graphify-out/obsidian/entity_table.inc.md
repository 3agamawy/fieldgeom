---
source_file: "src/step/entity_table.inc"
type: "code"
community: "Community 109"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# entity_table.inc

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/step/entity_table.inc](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/entity_table.inc) · 301 lines

Recent commits:

- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-06 · `4be2b1e89` · step, brep: read hyperbolas and parabolas, read B-spline edge curves as known geometry
- 2026-12-03 · `9f2e69ce4` · P1.0: verify format sources, add checked entity table

Opening comment:

```cpp
// The STEP entity types the reader understands. Included by src/step/schema.cpp.
//
// FG_ENTITY(NAME, "supertypes", "own explicit attributes in order")
//   A "?" after an attribute marks it as optional in at least one of the schemas. Supertypes
//   come first when a file writes an instance in one pair of parentheses, in the order given
//   here, each one once. In a complex instance every record carries only its own attributes.
//
// These names and orders are facts about the format. They were extracted from the public EXPRESS
// schema files of AP203, AP203 edition 2, AP214 edition 3 and AP242 with tools/express_attrs.py,
// which also checks this file against those schemas ("check" mode). Do not edit a line without
// running that check. See docs/DECISIONS.md, P6 and P7.
//
// FG_CLASS(pattern, role, "label")
//   What happens to an instance of a type that nothing the reader uses refers to. The first
//   matching line wins. A pattern may begin or end with "*". Roles:
//     Deferred     B-spline geometry of a form that is not read; a face on it is bound-only
//     Unsupported  geometry that is not read
//     Ignored      not geometry: presentation, annotation, administration, property values
```

> [!abstract]- Full source (301 lines)
> ```cpp
> // The STEP entity types the reader understands. Included by src/step/schema.cpp.
> //
> // FG_ENTITY(NAME, "supertypes", "own explicit attributes in order")
> //   A "?" after an attribute marks it as optional in at least one of the schemas. Supertypes
> //   come first when a file writes an instance in one pair of parentheses, in the order given
> //   here, each one once. In a complex instance every record carries only its own attributes.
> //
> // These names and orders are facts about the format. They were extracted from the public EXPRESS
> // schema files of AP203, AP203 edition 2, AP214 edition 3 and AP242 with tools/express_attrs.py,
> // which also checks this file against those schemas ("check" mode). Do not edit a line without
> // running that check. See docs/DECISIONS.md, P6 and P7.
> //
> // FG_CLASS(pattern, role, "label")
> //   What happens to an instance of a type that nothing the reader uses refers to. The first
> //   matching line wins. A pattern may begin or end with "*". Roles:
> //     Deferred     B-spline geometry of a form that is not read; a face on it is bound-only
> //     Unsupported  geometry that is not read
> //     Ignored      not geometry: presentation, annotation, administration, property values
>
> // --- representation items -----------------------------------------------------------------
> FG_ENTITY(REPRESENTATION_ITEM, "", "name")
> FG_ENTITY(GEOMETRIC_REPRESENTATION_ITEM, "REPRESENTATION_ITEM", "")
> FG_ENTITY(TOPOLOGICAL_REPRESENTATION_ITEM, "REPRESENTATION_ITEM", "")
>
> // --- points, directions, placements -------------------------------------------------------
> FG_ENTITY(POINT, "GEOMETRIC_REPRESENTATION_ITEM", "")
> FG_ENTITY(CARTESIAN_POINT, "POINT", "coordinates")
> FG_ENTITY(DIRECTION, "GEOMETRIC_REPRESENTATION_ITEM", "direction_ratios")
> FG_ENTITY(VECTOR, "GEOMETRIC_REPRESENTATION_ITEM", "orientation magnitude")
> FG_ENTITY(PLACEMENT, "GEOMETRIC_REPRESENTATION_ITEM", "location")
> FG_ENTITY(AXIS1_PLACEMENT, "PLACEMENT", "axis?")
> FG_ENTITY(AXIS2_PLACEMENT_2D, "PLACEMENT", "ref_direction?")
> FG_ENTITY(AXIS2_PLACEMENT_3D, "PLACEMENT", "axis? ref_direction?")
>
> // --- curves -------------------------------------------------------------------------------
> FG_ENTITY(CURVE, "GEOMETRIC_REPRESENTATION_ITEM", "")
> FG_ENTITY(LINE, "CURVE", "pnt dir")
> FG_ENTITY(CONIC, "CURVE", "position")
> FG_ENTITY(CIRCLE, "CONIC", "radius")
> FG_ENTITY(ELLIPSE, "CONIC", "semi_axis_1 semi_axis_2")
> FG_ENTITY(HYPERBOLA, "CONIC", "semi_axis semi_imag_axis")
> FG_ENTITY(PARABOLA, "CONIC", "focal_dist")
> FG_ENTITY(BOUNDED_CURVE, "CURVE", "")
> FG_ENTITY(POLYLINE, "BOUNDED_CURVE", "points")
> FG_ENTITY(B_SPLINE_CURVE, "BOUNDED_CURVE",
>           "degree control_points_list curve_form closed_curve self_intersect")
> FG_ENTITY(B_SPLINE_CURVE_WITH_KNOTS, "B_SPLINE_CURVE", "knot_multiplicities knots knot_spec")
> FG_ENTITY(UNIFORM_CURVE, "B_SPLINE_CURVE", "")
> FG_ENTITY(QUASI_UNIFORM_CURVE, "B_SPLINE_CURVE", "")
> FG_ENTITY(BEZIER_CURVE, "B_SPLINE_CURVE", "")
> FG_ENTITY(RATIONAL_B_SPLINE_CURVE, "B_SPLINE_CURVE", "weights_data")
> FG_ENTITY(TRIMMED_CURVE, "BOUNDED_CURVE",
>           "basis_curve trim_1 trim_2 sense_agreement master_representation")
> FG_ENTITY(COMPOSITE_CURVE, "BOUNDED_CURVE", "segments self_intersect")
> FG_ENTITY(PCURVE, "CURVE", "basis_surface reference_to_curve")
> FG_ENTITY(SURFACE_CURVE, "CURVE", "curve_3d associated_geometry master_representation")
> FG_ENTITY(INTERSECTION_CURVE, "SURFACE_CURVE", "")
> FG_ENTITY(SEAM_CURVE, "SURFACE_CURVE", "")
> FG_ENTITY(BOUNDED_SURFACE_CURVE, "SURFACE_CURVE BOUNDED_CURVE", "")
> FG_ENTITY(BOUNDED_PCURVE, "PCURVE BOUNDED_CURVE", "")
> FG_ENTITY(OFFSET_CURVE_3D, "CURVE", "basis_curve distance self_intersect ref_direction")
>
> // --- surfaces -----------------------------------------------------------------------------
> FG_ENTITY(SURFACE, "GEOMETRIC_REPRESENTATION_ITEM", "")
> FG_ENTITY(ELEMENTARY_SURFACE, "SURFACE", "position")
> FG_ENTITY(PLANE, "ELEMENTARY_SURFACE", "")
> FG_ENTITY(CYLINDRICAL_SURFACE, "ELEMENTARY_SURFACE", "radius")
> FG_ENTITY(CONICAL_SURFACE, "ELEMENTARY_SURFACE", "radius semi_angle")
> FG_ENTITY(SPHERICAL_SURFACE, "ELEMENTARY_SURFACE", "radius")
> FG_ENTITY(TOROIDAL_SURFACE, "ELEMENTARY_SURFACE", "major_radius minor_radius")
> FG_ENTITY(DEGENERATE_TOROIDAL_SURFACE, "TOROIDAL_SURFACE", "select_outer")
> FG_ENTITY(SWEPT_SURFACE, "SURFACE", "swept_curve")
> FG_ENTITY(SURFACE_OF_LINEAR_EXTRUSION, "SWEPT_SURFACE", "extrusion_axis")
> FG_ENTITY(SURFACE_OF_REVOLUTION, "SWEPT_SURFACE", "axis_position")
> FG_ENTITY(BOUNDED_SURFACE, "SURFACE", "")
> FG_ENTITY(B_SPLINE_SURFACE, "BOUNDED_SURFACE",
>           "u_degree v_degree control_points_list surface_form u_closed v_closed self_intersect")
> FG_ENTITY(B_SPLINE_SURFACE_WITH_KNOTS, "B_SPLINE_SURFACE",
>           "u_multiplicities v_multiplicities u_knots v_knots knot_spec")
> FG_ENTITY(UNIFORM_SURFACE, "B_SPLINE_SURFACE", "")
> FG_ENTITY(QUASI_UNIFORM_SURFACE, "B_SPLINE_SURFACE", "")
> FG_ENTITY(BEZIER_SURFACE, "B_SPLINE_SURFACE", "")
> FG_ENTITY(RATIONAL_B_SPLINE_SURFACE, "B_SPLINE_SURFACE", "weights_data")
> FG_ENTITY(RECTANGULAR_TRIMMED_SURFACE, "BOUNDED_SURFACE",
>           "basis_surface u1 u2 v1 v2 usense vsense")
> FG_ENTITY(CURVE_BOUNDED_SURFACE, "BOUNDED_SURFACE", "basis_surface boundaries implicit_outer")
> FG_ENTITY(OFFSET_SURFACE, "SURFACE", "basis_surface distance self_intersect")
>
> // --- topology -----------------------------------------------------------------------------
> FG_ENTITY(VERTEX, "TOPOLOGICAL_REPRESENTATION_ITEM", "")
> FG_ENTITY(VERTEX_POINT, "VERTEX GEOMETRIC_REPRESENTATION_ITEM", "vertex_geometry")
> FG_ENTITY(EDGE, "TOPOLOGICAL_REPRESENTATION_ITEM", "edge_start edge_end")
> FG_ENTITY(EDGE_CURVE, "EDGE GEOMETRIC_REPRESENTATION_ITEM", "edge_geometry same_sense")
> FG_ENTITY(ORIENTED_EDGE, "EDGE", "edge_element orientation")
> FG_ENTITY(PATH, "TOPOLOGICAL_REPRESENTATION_ITEM", "edge_list")
> FG_ENTITY(LOOP, "TOPOLOGICAL_REPRESENTATION_ITEM", "")
> FG_ENTITY(VERTEX_LOOP, "LOOP", "loop_vertex")
> FG_ENTITY(EDGE_LOOP, "LOOP PATH", "")
> FG_ENTITY(POLY_LOOP, "LOOP GEOMETRIC_REPRESENTATION_ITEM", "polygon")
> FG_ENTITY(FACE_BOUND, "TOPOLOGICAL_REPRESENTATION_ITEM", "bound orientation")
> FG_ENTITY(FACE_OUTER_BOUND, "FACE_BOUND", "")
> FG_ENTITY(FACE, "TOPOLOGICAL_REPRESENTATION_ITEM", "bounds")
> FG_ENTITY(FACE_SURFACE, "FACE GEOMETRIC_REPRESENTATION_ITEM", "face_geometry same_sense")
> FG_ENTITY(ADVANCED_FACE, "FACE_SURFACE", "")
> FG_ENTITY(ORIENTED_FACE, "FACE", "face_element orientation")
> FG_ENTITY(CONNECTED_FACE_SET, "TOPOLOGICAL_REPRESENTATION_ITEM", "cfs_faces")
> FG_ENTITY(CLOSED_SHELL, "CONNECTED_FACE_SET", "")
> FG_ENTITY(OPEN_SHELL, "CONNECTED_FACE_SET", "")
> FG_ENTITY(ORIENTED_CLOSED_SHELL, "CLOSED_SHELL", "closed_shell_element orientation")
> FG_ENTITY(ORIENTED_OPEN_SHELL, "OPEN_SHELL", "open_shell_element orientation")
> FG_ENTITY(SOLID_MODEL, "GEOMETRIC_REPRESENTATION_ITEM", "")
> FG_ENTITY(MANIFOLD_SOLID_BREP, "SOLID_MODEL", "outer")
> FG_ENTITY(BREP_WITH_VOIDS, "MANIFOLD_SOLID_BREP", "voids")
> FG_ENTITY(FACETED_BREP, "MANIFOLD_SOLID_BREP", "")
> FG_ENTITY(SHELL_BASED_SURFACE_MODEL, "GEOMETRIC_REPRESENTATION_ITEM", "sbsm_boundary")
> FG_ENTITY(GEOMETRIC_SET, "GEOMETRIC_REPRESENTATION_ITEM", "elements")
> FG_ENTITY(GEOMETRIC_CURVE_SET, "GEOMETRIC_SET", "")
>
> // --- representations and their contexts ---------------------------------------------------
> FG_ENTITY(REPRESENTATION, "", "name items context_of_items")
> FG_ENTITY(SHAPE_REPRESENTATION, "REPRESENTATION", "")
> FG_ENTITY(ADVANCED_BREP_SHAPE_REPRESENTATION, "SHAPE_REPRESENTATION", "")
> FG_ENTITY(FACETED_BREP_SHAPE_REPRESENTATION, "SHAPE_REPRESENTATION", "")
> FG_ENTITY(MANIFOLD_SURFACE_SHAPE_REPRESENTATION, "SHAPE_REPRESENTATION", "")
> FG_ENTITY(GEOMETRICALLY_BOUNDED_SURFACE_SHAPE_REPRESENTATION, "SHAPE_REPRESENTATION", "")
> FG_ENTITY(GEOMETRICALLY_BOUNDED_WIREFRAME_SHAPE_REPRESENTATION, "SHAPE_REPRESENTATION", "")
> FG_ENTITY(EDGE_BASED_WIREFRAME_SHAPE_REPRESENTATION, "SHAPE_REPRESENTATION", "")
> FG_ENTITY(SHELL_BASED_WIREFRAME_SHAPE_REPRESENTATION, "SHAPE_REPRESENTATION", "")
> FG_ENTITY(TESSELLATED_SHAPE_REPRESENTATION, "SHAPE_REPRESENTATION", "")
> FG_ENTITY(DEFINITIONAL_REPRESENTATION, "REPRESENTATION", "")
> FG_ENTITY(REPRESENTATION_CONTEXT, "", "context_identifier context_type")
> FG_ENTITY(GEOMETRIC_REPRESENTATION_CONTEXT, "REPRESENTATION_CONTEXT",
>           "coordinate_space_dimension")
> FG_ENTITY(GLOBAL_UNIT_ASSIGNED_CONTEXT, "REPRESENTATION_CONTEXT", "units")
> FG_ENTITY(GLOBAL_UNCERTAINTY_ASSIGNED_CONTEXT, "REPRESENTATION_CONTEXT", "uncertainty")
> FG_ENTITY(PARAMETRIC_REPRESENTATION_CONTEXT, "REPRESENTATION_CONTEXT", "")
> FG_ENTITY(REPRESENTATION_MAP, "", "mapping_origin mapped_representation")
> FG_ENTITY(MAPPED_ITEM, "REPRESENTATION_ITEM", "mapping_source mapping_target")
> FG_ENTITY(REPRESENTATION_RELATIONSHIP, "", "name description? rep_1 rep_2")
> FG_ENTITY(REPRESENTATION_RELATIONSHIP_WITH_TRANSFORMATION, "REPRESENTATION_RELATIONSHIP",
>           "transformation_operator")
> FG_ENTITY(SHAPE_REPRESENTATION_RELATIONSHIP, "REPRESENTATION_RELATIONSHIP", "")
> FG_ENTITY(ITEM_DEFINED_TRANSFORMATION, "", "name description? transform_item_1 transform_item_2")
> FG_ENTITY(FUNCTIONALLY_DEFINED_TRANSFORMATION, "", "name description?")
> FG_ENTITY(CARTESIAN_TRANSFORMATION_OPERATOR,
>           "GEOMETRIC_REPRESENTATION_ITEM FUNCTIONALLY_DEFINED_TRANSFORMATION",
>           "axis1? axis2? local_origin scale?")
> FG_ENTITY(CARTESIAN_TRANSFORMATION_OPERATOR_3D, "CARTESIAN_TRANSFORMATION_OPERATOR", "axis3?")
>
> // --- units --------------------------------------------------------------------------------
> FG_ENTITY(NAMED_UNIT, "", "dimensions")
> FG_ENTITY(SI_UNIT, "NAMED_UNIT", "prefix? name")
> FG_ENTITY(CONVERSION_BASED_UNIT, "NAMED_UNIT", "name conversion_factor")
> FG_ENTITY(CONTEXT_DEPENDENT_UNIT, "NAMED_UNIT", "name")
> FG_ENTITY(LENGTH_UNIT, "NAMED_UNIT", "")
> FG_ENTITY(PLANE_ANGLE_UNIT, "NAMED_UNIT", "")
> FG_ENTITY(SOLID_ANGLE_UNIT, "NAMED_UNIT", "")
> FG_ENTITY(MEASURE_WITH_UNIT, "", "value_component unit_component")
> FG_ENTITY(LENGTH_MEASURE_WITH_UNIT, "MEASURE_WITH_UNIT", "")
> FG_ENTITY(PLANE_ANGLE_MEASURE_WITH_UNIT, "MEASURE_WITH_UNIT", "")
> FG_ENTITY(UNCERTAINTY_MEASURE_WITH_UNIT, "MEASURE_WITH_UNIT", "name description?")
> FG_ENTITY(DIMENSIONAL_EXPONENTS, "",
>           "length_exponent mass_exponent time_exponent electric_current_exponent thermodynamic_temperature_exponent amount_of_substance_exponent luminous_intensity_exponent")
>
> // --- product structure --------------------------------------------------------------------
> FG_ENTITY(PRODUCT, "", "id name description? frame_of_reference")
> FG_ENTITY(PRODUCT_DEFINITION_FORMATION, "", "id description? of_product")
> FG_ENTITY(PRODUCT_DEFINITION_FORMATION_WITH_SPECIFIED_SOURCE, "PRODUCT_DEFINITION_FORMATION",
>           "make_or_buy")
> FG_ENTITY(PRODUCT_DEFINITION, "", "id description? formation frame_of_reference")
> FG_ENTITY(PRODUCT_DEFINITION_WITH_ASSOCIATED_DOCUMENTS, "PRODUCT_DEFINITION",
>           "documentation_ids")
> FG_ENTITY(PROPERTY_DEFINITION, "", "name description? definition")
> FG_ENTITY(PRODUCT_DEFINITION_SHAPE, "PROPERTY_DEFINITION", "")
> FG_ENTITY(PROPERTY_DEFINITION_REPRESENTATION, "", "definition used_representation")
> FG_ENTITY(SHAPE_DEFINITION_REPRESENTATION, "PROPERTY_DEFINITION_REPRESENTATION", "")
> FG_ENTITY(PRODUCT_DEFINITION_RELATIONSHIP, "",
>           "id name description? relating_product_definition related_product_definition")
> FG_ENTITY(PRODUCT_DEFINITION_USAGE, "PRODUCT_DEFINITION_RELATIONSHIP", "")
> FG_ENTITY(ASSEMBLY_COMPONENT_USAGE, "PRODUCT_DEFINITION_USAGE", "reference_designator?")
> FG_ENTITY(NEXT_ASSEMBLY_USAGE_OCCURRENCE, "ASSEMBLY_COMPONENT_USAGE", "")
> FG_ENTITY(CONTEXT_DEPENDENT_SHAPE_REPRESENTATION, "",
>           "representation_relation represented_product_relation")
>
> // --- what happens to instances that nothing refers to -------------------------------------
> // B-spline curves are read. Each is named here, before the patterns below would catch it.
> FG_CLASS("B_SPLINE_CURVE", Known, "")
> FG_CLASS("B_SPLINE_CURVE_WITH_KNOTS", Known, "")
> FG_CLASS("RATIONAL_B_SPLINE_CURVE", Known, "")
> FG_CLASS("BEZIER_CURVE", Known, "")
> FG_CLASS("UNIFORM_CURVE", Known, "")
> FG_CLASS("QUASI_UNIFORM_CURVE", Known, "")
> // So are B-spline surfaces.
> FG_CLASS("B_SPLINE_SURFACE", Known, "")
> FG_CLASS("B_SPLINE_SURFACE_WITH_KNOTS", Known, "")
> FG_CLASS("RATIONAL_B_SPLINE_SURFACE", Known, "")
> FG_CLASS("BEZIER_SURFACE", Known, "")
> FG_CLASS("UNIFORM_SURFACE", Known, "")
> FG_CLASS("QUASI_UNIFORM_SURFACE", Known, "")
> // Relatives of them that no part is known to use.
> FG_CLASS("B_SPLINE_*", Deferred, "B-spline geometry that is not read")
> FG_CLASS("RATIONAL_B_SPLINE_*", Deferred, "B-spline geometry that is not read")
> FG_CLASS("BEZIER_*", Deferred, "B-spline geometry that is not read")
> FG_CLASS("QUASI_UNIFORM_*", Deferred, "B-spline geometry that is not read")
> // Geometry that is not read.
> FG_CLASS("DEGENERATE_TOROIDAL_SURFACE", Unsupported, "self-intersecting torus")
> FG_CLASS("OFFSET_*", Unsupported, "offset curve or surface")
> FG_CLASS("POLYLINE", Unsupported, "polyline")
> FG_CLASS("COMPOSITE_CURVE*", Unsupported, "composite curve")
> FG_CLASS("RECTANGULAR_TRIMMED_SURFACE", Unsupported, "trimmed surface")
> FG_CLASS("CURVE_BOUNDED_SURFACE", Unsupported, "trimmed surface")
> FG_CLASS("POLY_LOOP", Unsupported, "polygonal loop")
> FG_CLASS("FACETED_BREP*", Unsupported, "faceted solid")
> FG_CLASS("OPEN_SHELL", Unsupported, "open shell")
> FG_CLASS("ORIENTED_OPEN_SHELL", Unsupported, "open shell")
> FG_CLASS("ORIENTED_FACE", Unsupported, "oriented face")
> FG_CLASS("SHELL_BASED_SURFACE_MODEL", Unsupported, "surface model")
> FG_CLASS("MANIFOLD_SURFACE_SHAPE_REPRESENTATION", Unsupported, "surface model")
> FG_CLASS("GEOMETRICALLY_BOUNDED_*", Unsupported, "wireframe or surface model")
> FG_CLASS("EDGE_BASED_WIREFRAME_*", Unsupported, "wireframe model")
> FG_CLASS("SHELL_BASED_WIREFRAME_*", Unsupported, "wireframe model")
> FG_CLASS("GEOMETRIC_SET", Unsupported, "set of points, curves or surfaces")
> FG_CLASS("GEOMETRIC_CURVE_SET", Unsupported, "set of points and curves")
> FG_CLASS("TESSELLATED_ANNOTATION_OCCURRENCE", Ignored, "annotation")
> FG_CLASS("TESSELLATED_*", Unsupported, "tessellated geometry")
> FG_CLASS("*TRIANGULATED*", Unsupported, "tessellated geometry")
> FG_CLASS("COORDINATES_LIST", Unsupported, "tessellated geometry")
> FG_CLASS("REPOSITIONED_TESSELLATED_ITEM", Unsupported, "tessellated geometry")
> FG_CLASS("CONSTRUCTIVE_GEOMETRY_REPRESENTATION*", Unsupported, "supplemental geometry")
> // Presentation.
> FG_CLASS("*STYLED_ITEM", Ignored, "presentation")
> FG_CLASS("*_STYLE*", Ignored, "presentation")
> FG_CLASS("COLOUR*", Ignored, "presentation")
> FG_CLASS("*_COLOUR", Ignored, "presentation")
> FG_CLASS("PRE_DEFINED_*", Ignored, "presentation")
> FG_CLASS("DRAUGHTING_PRE_DEFINED_*", Ignored, "presentation")
> FG_CLASS("PRESENTATION_*", Ignored, "presentation")
> FG_CLASS("MECHANICAL_DESIGN_GEOMETRIC_PRESENTATION_*", Ignored, "presentation")
> FG_CLASS("MECHANICAL_DESIGN_AND_DRAUGHTING_RELATIONSHIP", Ignored, "presentation")
> FG_CLASS("INVISIBILITY", Ignored, "presentation")
> FG_CLASS("CAMERA_*", Ignored, "presentation")
> FG_CLASS("VIEW_VOLUME", Ignored, "presentation")
> FG_CLASS("PLANAR_BOX", Ignored, "presentation")
> FG_CLASS("*MODEL_GEOMETRIC_VIEW", Ignored, "presentation")
> // Annotation: dimensions, tolerances, datums and their display.
> FG_CLASS("ANNOTATION_*", Ignored, "annotation")
> FG_CLASS("DRAUGHTING_*", Ignored, "annotation")
> FG_CLASS("*_TOLERANCE*", Ignored, "annotation")
> FG_CLASS("TOLERANCE_*", Ignored, "annotation")
> FG_CLASS("DATUM*", Ignored, "annotation")
> FG_CLASS("*_DATUM_*", Ignored, "annotation")
> FG_CLASS("DIMENSIONAL_*", Ignored, "annotation")
> FG_CLASS("*_DIMENSIONAL_LOCATION", Ignored, "annotation")
> FG_CLASS("ANGULAR_*", Ignored, "annotation")
> FG_CLASS("SHAPE_DIMENSION_REPRESENTATION", Ignored, "annotation")
> FG_CLASS("SHAPE_REPRESENTATION_WITH_PARAMETERS", Ignored, "annotation")
> FG_CLASS("LIMITS_AND_FITS", Ignored, "annotation")
> FG_CLASS("MEASURE_QUALIFICATION", Ignored, "annotation")
> FG_CLASS("*_QUALIFIER", Ignored, "annotation")
> FG_CLASS("PROJECTED_ZONE_DEFINITION", Ignored, "annotation")
> FG_CLASS("*SHAPE_ASPECT*", Ignored, "annotation")
> FG_CLASS("CENTRE_OF_SYMMETRY", Ignored, "annotation")
> FG_CLASS("GEOMETRIC_ITEM_SPECIFIC_USAGE", Ignored, "annotation")
> FG_CLASS("ITEM_IDENTIFIED_REPRESENTATION_USAGE", Ignored, "annotation")
> FG_CLASS("APLL_POINT*", Ignored, "annotation")
> FG_CLASS("*LEADER*", Ignored, "annotation")
> FG_CLASS("*TERMINATOR*", Ignored, "annotation")
> FG_CLASS("TEXT_*", Ignored, "annotation")
> FG_CLASS("COMPOSITE_TEXT", Ignored, "annotation")
> FG_CLASS("*SYMBOL*", Ignored, "annotation")
> // Property values, among them validation properties.
> FG_CLASS("*_REPRESENTATION_ITEM", Ignored, "property value")
> FG_CLASS("GENERAL_PROPERTY*", Ignored, "property value")
> FG_CLASS("CHARACTERIZED_*", Ignored, "property value")
> FG_CLASS("DERIVED_UNIT*", Ignored, "property value")
> FG_CLASS("MASS_*", Ignored, "property value")
> FG_CLASS("AREA_*", Ignored, "property value")
> FG_CLASS("VOLUME_*", Ignored, "property value")
> // Administration.
> FG_CLASS("APPLICATION_*", Ignored, "administrative data")
> FG_CLASS("PRODUCT_CONTEXT", Ignored, "administrative data")
> FG_CLASS("PRODUCT_DEFINITION_CONTEXT*", Ignored, "administrative data")
> FG_CLASS("PRODUCT_RELATED_PRODUCT_CATEGORY", Ignored, "administrative data")
> FG_CLASS("PRODUCT_CATEGORY*", Ignored, "administrative data")
> FG_CLASS("DESIGN_CONTEXT", Ignored, "administrative data")
> FG_CLASS("MECHANICAL_CONTEXT", Ignored, "administrative data")
> FG_CLASS("PERSON*", Ignored, "administrative data")
> FG_CLASS("ORGANIZATION*", Ignored, "administrative data")
> FG_CLASS("APPROVAL*", Ignored, "administrative data")
> FG_CLASS("CC_DESIGN_*", Ignored, "administrative data")
> FG_CLASS("DATE_*", Ignored, "administrative data")
> FG_CLASS("CALENDAR_DATE", Ignored, "administrative data")
> FG_CLASS("LOCAL_TIME", Ignored, "administrative data")
> FG_CLASS("COORDINATED_UNIVERSAL_TIME_OFFSET", Ignored, "administrative data")
> FG_CLASS("SECURITY_CLASSIFICATION*", Ignored, "administrative data")
> FG_CLASS("DOCUMENT*", Ignored, "administrative data")
> FG_CLASS("APPLIED_*", Ignored, "administrative data")
> FG_CLASS("OBJECT_ROLE", Ignored, "administrative data")
> FG_CLASS("ROLE_ASSOCIATION", Ignored, "administrative data")
> FG_CLASS("*_ATTRIBUTE", Ignored, "administrative data")
> FG_CLASS("MAKE_FROM_USAGE_OPTION", Ignored, "administrative data")
> ```
<!-- context:end -->

## Connections
- [[Layer 2 what the entities mean, a table of entity types and attribute orders]] - `implements` [INFERRED]
- [[Process P6 entity names and attribute orders come from the public EXPRESS schema files (AP203, AP203e2, AP214e3, AP242)]] - `rationale_for` [EXTRACTED]
- [[schema.cpp]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_109