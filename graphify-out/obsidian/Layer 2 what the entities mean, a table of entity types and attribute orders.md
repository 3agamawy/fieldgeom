---
source_file: "docs/specs/P1.md"
type: "concept"
community: "Format Sources and Process"
location: "L49"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Format_Sources_and_Process
---

# Layer 2: what the entities mean, a table of entity types and attribute orders

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP1|docs/specs/P1.md]] › P1 specification: STEP reader › 2. What gets built
> **2.2 Layer 2: what the entities mean**
>
> A table, written by us, of the entity types the reader understands and the order of their
> attributes. Entity names and attribute orders are facts about the format. They are taken from
> public schema documentation and public EXPRESS schema files, not from the text of the standard.
>
> | Group | Entities | Treatment |
> |---|---|---|
> | Units and context | representation contexts with their unit and uncertainty assignments, SI units with prefixes, conversion-based units (inch, degree), measures with units | read. Lengths converted to mm, angles to radians. Each shape keeps its own context, because one file can mix units |
> | Product structure | product, product definition, shape definition, shape representation, advanced B-rep shape representation, assembly usage occurrence, context-dependent shape representation, transformations between placements, mapped items | read into the assembly tree. Both ways of expressing an assembly are supported |
> | Topology | manifold solid, solid with voids, closed shell, oriented closed shell, advanced face, face bounds, edge loop, vertex loop, oriented edge, edge curve, vertex point | read |
> | Surfaces, exact kinds | plane, cylindrical, conical, spherical, toroidal | read |
> | Curves, exact kinds | line, circle, ellipse, and the wrappers that carry one of them (surface curve, seam curve, intersection curve, trimmed curve) | read. Curves given only in a surface's parameter space are noted, not used |
> | Recognized, for P5 | B-spline curves and surfaces in all their forms, surface of revolution, surface of linear extrusion | counted and reported with the face they belong to. The face is marked bound-only |
> | Recognized, unsupported | degenerate torus, offset surface, parabola, hyperbola, polyline, composite curve, open shells and surface models, wireframe and tessellated geometry | counted and reported with their effect |
> | Recognized, ignored by design | colours, layers, annotations and other presentation data | counted, listed once per type at "info" level |
> | Anything else | every other type name | counted. Reported as a warning if something we read refers to it |
>

Open in VS Code: [docs/specs/P1.md:49](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P1.md:49)

Groups it belongs to:

- The three layers of the STEP reader: exchange file, entity meaning, B-rep building and checking: with [[Layer 1 the exchange file (ISO 10303-21) read into a table of instances]], [[Layer 3 building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)]]
<!-- context:end -->

## Connections
- [[Entity groups and their treatment read, recognized for P5, unsupported, ignored by design]] - `references` [EXTRACTED]
- [[Process P6 entity names and attribute orders come from the public EXPRESS schema files (AP203, AP203e2, AP214e3, AP242)]] - `references` [INFERRED]
- [[Schema]] - `implements` [INFERRED]
- [[entity_table.inc]] - `implements` [INFERRED]
- [[specsP1]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Format_Sources_and_Process