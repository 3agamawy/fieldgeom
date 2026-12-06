---
source_file: "docs/specs/P1.md"
type: "document"
community: "Assembly Representation Mapping"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# specs/P1.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/specs/P1.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P1.md) · 177 lines

Recent commits:

- 2026-12-03 · `9f2e69ce` · P1.0: verify format sources, add checked entity table
- 2026-12-03 · `1d566507` · Update tasks, decisions and open questions for GATE 0
- 2026-12-03 · `22a93d70` · Add the P1 and P2 specs and keep the M1 spec as C1

### Full text

#### P1 specification: STEP reader

**Status: taken as approved at GATE 0 on 2026-12-03** (`docs/DECISIONS.md`, U15). In progress. The
pass criteria are in section 7, each with a plain-language explanation.

**Sign convention: NEGATIVE inside (union = min). Units: millimetres.**

##### 1. Goal

Read a STEP file into neutral B-rep data, check it, and say exactly what is in it and what could
not be used. Our own code, read-only. No distance is computed in P1. That is P2.

What you can do when P1 is done: run `fg inspect part.step` on any STEP file and get a report of
its units, its parts and assembly structure, every face and edge by kind, whether each solid is a
valid closed shell, the tolerance the file really has, and a list of everything unsupported.

##### 2. What gets built

| Module | In P1 |
|---|---|
| core | vectors, frames, rigid transforms, ids, diagnostics, the progress and cancellation context |
| brep | the data model of architecture section 4.1, topology validation, tolerance measurement |
| io | importer interface, byte sources, import result, entity census |
| step | the reader, in the three layers below |
| api | a minimal engine facade: create an engine, register importers, run an import as a job with progress and cancel |
| cli | `fg inspect <file> [--json]` |
| tools | a Python generator for the test STEP files (test fixture only, not a product feature) |

###### 2.1 Layer 1: the exchange file (ISO 10303-21)

Reads the text of the file into a table of instances, each with its id, its type name or names, its
parameters, and its line number.

- The whole token set: instance names (`#12`), keywords, integers, reals, strings with their
  escape sequences, enumerations (`.T.`), binary literals, omitted (`$`) and derived (`*`)
  parameters, typed parameters, nested lists, comments.
- Simple instances and complex instances (several types in one pair of parentheses).
- The header: file description, file name with the name of the system that wrote the file, and the
  schema.
- References to instances defined later in the file.
- Sections of the newer edition of the format that hold no geometry (anchors, references,
  signatures) are recognized and reported, not interpreted.

The file is untrusted input. A damaged or hostile file must produce diagnostics, never a crash, a
hang or unbounded memory use. After a syntax error the reader skips to the end of that instance,
reports it with its line number, and continues, so one bad line does not lose the file. Instances
that depended on the bad one are reported as unusable.

###### 2.2 Layer 2: what the entities mean

A table, written by us, of the entity types the reader understands and the order of their
attributes. Entity names and attribute orders are facts about the format. They are taken from
public schema documentation and public EXPRESS schema files, not from the text of the standard.

| Group | Entities | Treatment |
|---|---|---|
| Units and context | representation contexts with their unit and uncertainty assignments, SI units with prefixes, conversion-based units (inch, degree), measures with units | read. Lengths converted to mm, angles to radians. Each shape keeps its own context, because one file can mix units |
| Product structure | product, product definition, shape definition, shape representation, advanced B-rep shape representation, assembly usage occurrence, context-dependent shape representation, transformations between placements, mapped items | read into the assembly tree. Both ways of expressing an assembly are supported |
| Topology | manifold solid, solid with voids, closed shell, oriented closed shell, advanced face, face bounds, edge loop, vertex loop, oriented edge, edge curve, vertex point | read |
| Surfaces, exact kinds | plane, cylindrical, conical, spherical, toroidal | read |
| Curves, exact kinds | line, circle, ellipse, and the wrappers that carry one of them (surface curve, seam curve, intersection curve, trimmed curve) | read. Curves given only in a surface's parameter space are noted, not used |
| Recognized, for P5 | B-spline curves and surfaces in all their forms, surface of revolution, surface of linear extrusion | counted and reported with the face they belong to. The face is marked bound-only |
| Recognized, unsupported | degenerate torus, offset surface, parabola, hyperbola, polyline, composite curve, open shells and surface models, wireframe and tessellated geometry | counted and reported with their effect |
| Recognized, ignored by design | colours, layers, annotations and other presentation data | counted, listed once per type at "info" level |
| Anything else | every other type name | counted. Reported as a warning if something we read refers to it |

###### 2.3 Layer 3: building and checking the B-rep

- Resolve references and build one `brep::Model` per part, in mm, in the part's own frame.
- Compute each edge's range on its curve from its two vertices, including closed edges.
- Apply the orientation flags of faces, edges and shells.
- **Topology checks per shell:** every loop closes; every edge is used exactly twice, once in each
  direction; the Euler characteristic gives a whole, non-negative number of handles (genus).
- **Geometry checks:** radii are positive, directions are non-zero, placements can be made
  orthogonal, and how far they were from orthogonal.
- **Measured tolerance per solid:** the largest gap between a vertex and the ends of its edge
  curves, and between each edge curve and each of its two surfaces. Reported next to the
  uncertainty the file states.
- Build the assembly tree with the transform of every occurrence from the root.

###### 2.4 The inspection tool

`fg inspect <file>` prints, and with `--json` writes in a fixed machine-readable form:

- the schema, the writing system and its version as the file states them, the units, the stated
  and measured tolerance;
- parts, solids and the assembly tree;
- faces by surface kind and edges by curve kind, per solid and in total;
- per solid: closed or not, genus, counts of vertices, edges, faces and loops;
- the census: every entity type in the file, how many, and how it was treated;
- every diagnostic: severity, code, entity id, type, line, message and effect.

The JSON form is what the tests compare against, and later what the UI shows.

##### 3. Sources for the format

The ISO standards are paywalled and their text is not copied. First task of P1: confirm that each
source below is available and may be used as intended, and record the result in
`docs/DECISIONS.md`. Whatever cannot be obtained goes into `docs/OPEN_QUESTIONS.md`.

| Source | Used for | Status |
|---|---|---|
| EXPRESS long-form schema files of AP203, AP203 edition 2, AP214 edition 3 and AP242, as shipped in the STEPcode repository | entity names, attribute order | **verified 2026-12-03.** The reader's entity table is checked against all four by `tools/express_attrs.py` |
| A publicly hosted committee draft of the exchange-file format, third edition | the syntax | read for facts on 2026-12-03. No text is copied |
| PDM Schema Usage Guide, release 4.3, from the implementor forum | how assemblies and placements are written | read on 2026-12-03 |
| NIST PMI test cases: 33 STEP files (AP203 and AP242, several CAD systems) | real exporter output | downloaded 2026-12-03. NIST states they "can be used without any restrictions". Kept in `samples/`, never committed |
| Test-round files of the implementor forum found in the STEPcode repository (OpenCascade, I-DEAS, CoCreate, CATIA V5) | real exporter output, one assembly | downloaded 2026-12-03. No terms stated: local reading tests only |
| Your files in `samples/step/` | the files that matter | **the folder is empty today** |

##### 4. Test files

Written by a small Python script of ours, independently of the C++ reader, and committed under
`tests/data/step/`. A script is used in place of typing them by hand so that unit variants and
deliberately damaged copies are exact. Each model also has an exact description as a Boolean
expression of primitives, which P2 uses as the independent reference.

| Model | Exercises |
|---|---|
| Box | planes, lines |
| Cylinder, in two topological forms (with a seam edge, and with two edge loops and no seam) | cylindrical surface, circles, closed edges |
| Sphere, in two forms (seam edge, vertex loop) | spherical surface, degenerate topology |
| Torus | toroidal surface, genus 1 |
| Cone frustum, and a full cone with its apex | conical surface, apex |
| Cylinder cut by an inclined plane | ellipse edge |
| Cylinder with a rounded rim | torus patch bounded by coordinate circles, tangent edges |
| Bracket: an L of two plates, a hole through each, a rounded inner corner | the brief's "bracket of known geometry": concave and convex cylinders, tangent edges, genus 2 |
| Plate with four bolts and a sub-assembly | both assembly mechanisms, a shared part, nested transforms |
| Unit variants of the box and the cylinder | mm, inch, metre; degrees and radians |
| Damaged copies | a missing face, a reversed edge, an edge used three times, an open loop, a dangling reference, a truncated file, unbalanced parentheses |
| Unsupported content | a B-spline surface face, a B-spline edge, a surface of revolution, an extrusion surface, an open shell, an invented entity type |
| Displaced vertex | a vertex moved off its curve by a known amount |

**An honest limit.** These files prove that the reader agrees with my reading of the format. Only
files written by real CAD systems prove that it agrees with those systems. The public test files
cover part of that. Your own files cover the rest.

##### 5. Not in P1

Distance evaluation, the face hierarchy, sign (P2). Evaluating B-spline geometry (P5). Display
(P4). Matching faces between two exports of the same part (not before P6). Writing STEP (not
planned).

##### 6. Decisions inside this spec that you may want to change

| Decision | Alternative | What changes |
|---|---|---|
| After a syntax error the reader reports it and continues | reject the whole file | continuing lets a mostly good file load. Rejecting is stricter and simpler |
| An outer shell that is inside out is reported and read as the bounded solid (decided in P2, when sign exists) | refuse the solid | refusing is purer. Reading it with a warning is more useful on real files |
| Test files are generated by a script and committed | typed by hand | none for you. Generated files can be regenerated and varied exactly |
| Presentation data (colours, layers) is ignored | read colours now | colours would be useful in the viewer. They can be added in P4 without changing the reader's structure |

##### 7. Proposed pass criteria

**What is being decided:** whether these twelve checks are the right definition of "the STEP reader
works". **If you say yes,** P1 is built until all of them pass and the P1 report shows each with its
measured result. **If you say no,** tell me which to add, drop or tighten, and P1 is built against
the changed list.

| # | Criterion | In plain language | Pass |
|---|---|---|---|
| 1 | Exchange-file parsing | every kind of token and instance the format allows is read correctly | each syntax test file gives exactly the expected instance table |
| 2 | Damaged input | broken files are reported, not crashed on | each damaged file gives the expected diagnostic with the right line number. 10,000 randomly corrupted copies of valid files cause no crash and no hang |
| 3 | Geometry | the surfaces, curves and points read are the ones the file states | for every test model: counts by kind as expected, and every coordinate and parameter within one unit in the last place of the expected value |
| 4 | Units | the same part in mm, inches and metres is the same part | the three models agree within rounding of the conversion |
| 5 | Topology checks | a valid solid is recognized as valid and a broken one as broken | every valid model: closed, oriented, expected genus (0, 1 or 2). Every damaged model: the expected defect is reported |
| 6 | Assemblies | parts land where the file puts them | the occurrence tree and every occurrence's transform as expected, for both assembly mechanisms |
| 7 | Nothing skipped silently | every entity is either used, ignored by a stated rule, or reported | for every test file: instances in the file = used + ignored by design + reported. Each unsupported entity is reported with its id and its effect, and the rest of the file still loads |
| 8 | Measured tolerance | the reader finds the real gap in a file | the displaced-vertex files report the constructed displacement within rounding |
| 9 | Inspection tool | the report is right and stable | `fg inspect --json` equals the stored expected report for every test file |
| 10 | Determinism | the same file always gives the same result | byte-identical reports across runs, thread counts, and the two compilers |
| 11 | Build | clean on both compilers | MSVC and clang-cl build without warnings and pass every test |
| 12 | Real files | it survives real exporter output | every file in `samples/` loads without crash or hang, criterion 7 holds for it, and its report is attached. **If no real file is available, the P1 report says so in its first line and P1 is reported as "passed on synthetic files only"** |

Reported without a gate: reading time and peak memory for the largest file available.

The P1 report will state every measured number and every seed, and list what could not be
verified.
<!-- context:end -->

## Connections
- [[Layer 1 the exchange file (ISO 10303-21) read into a table of instances]] - `references` [EXTRACTED]
- [[Layer 2 what the entities mean, a table of entity types and attribute orders]] - `references` [EXTRACTED]
- [[Layer 3 building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)]] - `references` [EXTRACTED]
- [[Not in P1 distance, sign, B-spline evaluation, display, face matching, writing STEP]] - `references` [EXTRACTED]
- [[P1 goal read a STEP file into neutral B-rep data, check it, and say exactly what is in it]] - `references` [EXTRACTED]
- [[P1 pass criteria (twelve checks)]] - `references` [EXTRACTED]
- [[P1 STEP reader (own, read-only)]] - `references` [EXTRACTED]
- [[Repository layout]] - `references` [EXTRACTED]
- [[Sources for the format public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files]] - `references` [EXTRACTED]
- [[Test files from our own Python script box, cylinder, sphere, torus, cone, bracket, assembly, unit variants, damaged copies]] - `references` [EXTRACTED]
- [[The inspection tool fg inspect file --json]] - `references` [EXTRACTED]
- [[U15 GATE 0 passed on 2026-12-03; approved covers ARCHITECTURE and the P1 and P2 pass criteria]] - `references` [EXTRACTED]
- [[reportsP1]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Assembly_Representation_Mapping