# Architecture

**Status: taken as approved at GATE 0 on 2026-12-03.** You answered "approved" while the GATE 0
documents were being finished. What I take that to cover is recorded in `docs/DECISIONS.md` (U15)
and asked back in `docs/OPEN_QUESTIONS.md` (A4). This version replaces the one written for the
first brief. Sections 4, 12, 13 and 14 are new. The others are revised for the STEP-first plan.

**Sign convention: NEGATIVE inside (union = min). Units: millimetres.** This line appears at the top
of every API file.

Where a statement below comes from a paper, the paper is named and its entry is in
`docs/refs/READING_LIST.md`. Where a statement is my own derivation it says so, and it is not relied
on until the tests named next to it pass. No performance or accuracy number in this document has
been measured by us. Figures quoted from a paper or a price list name their source.

The steps of the plan are named as in [ROADMAP.md](ROADMAP.md), which holds them all in one
sequence. The brief's steps are P1 to P6 (Phase 1), C1 to C4 and gate G1 (Phase 2), M4 to M7
(Phase 3) and Q1 to Q5 (Phase 4). The 22 steps that the user added on 2026-12-10 are named by
number, #1 to #22. They are planned, not built. Where a section below is touched by one, a short
paragraph marked "Planned" says so, and section 17 lists the approaches that were ruled out with
them.

## 1. The design in one page

A part imported from STEP, a shape built from primitives, a tool, a swept move and a piece of stock
are all the same kind of object: a **field**, a function `f(p)` whose value is negative inside the
solid and zero on its surface. Fields are built as a **graph** of leaves and operations. The graph
is the model. Everything else is derived from it and can be thrown away and rebuilt.

```
 browser UI          Python           CLI               clients: no geometry code of their own
     | HTTP             | in-process     | in-process
 +---v-----+            |                |
 | service |            |                |
 +---+-----+            |                |
 +---v------------------v----------------v---+
 |  engine API: projects, commands, jobs     |          one versioned facade (section 12)
 +---+---------------------------------------+
     |
 importers --> project --> graph --compile--> program --> evaluator (CPU float64 reference, later CUDA)
 (STEP, STL)               (the model)        (flat tape)      |
                                                               +-- spatial cache (what matters where)
                                                               +-- queries (probe, closest point, casts,
                                                                   slices, mesh, mass properties)
```

The positions that need your approval, each explained in the section named.

Kept from the first version, which you have not approved yet either:

1. **Distance quality is tracked per side.** Each node declares, separately for outside and inside,
   whether its value is the EXACT distance, a LOWER BOUND on it, or UNKNOWN (section 3.2).
2. **A result is upgraded from "bound-only" to "certified" by a witness check**, and only then
   (section 6.2).
3. **The tape is made of whole leaves, not arithmetic.** One instruction evaluates one primitive,
   one imported solid or one sweep, so identity, closest points and tight ranges stay attached
   (section 5).
4. **Culling is value-preserving.** Something is dropped from a region only when bounds prove it
   can never be the winner there, so results with and without the cache are identical
   (sections 4.7 and 7.2).
5. **The CPU reference evaluates enclosures.** Every value is computed with outward-rounded
   interval arithmetic, so the error bound it reports is rigorous (section 6.4).
6. **Identity is a triple** (node, face, instance) built from ids that are never reused
   (section 9).
7. **Three things sit behind interfaces from the start**: the spatial structure, the sweep method
   and the compute backend (sections 7, 8, 11).

New in this version:

8. **An imported solid is one leaf, a "face set".** Its value is the exact distance to the nearest
   point of its faces, found directly on the trimmed analytic surfaces. It is not converted to a
   Boolean expression and not tessellated (section 4).
9. **The sign comes from the nearest face, edge or vertex**, using the topology that STEP states
   explicitly. A second, independent method checks it in the tests and takes over at the few
   features where the first cannot decide (section 4.4).
10. **The tolerance of the file is measured on import and is part of every error bound**
    (section 4.5).
11. **A face the engine cannot evaluate exactly yet is kept as a "bound-only" face. Nothing is
    dropped.** Results that could depend on such a face say so (section 4.6).
12. **One engine facade with three faces (C++, Python, HTTP service).** Every change to a project
    is a command, and undo is a walk back through immutable revisions (section 12).
13. **Web stack:** a small C++ service in front of the engine, and a browser UI in TypeScript with
    React and three.js. All proposed dependencies are permissively licensed (section 13).
14. **Where the GPU runs for customers stays open.** Four options are laid out and the engine does
    not depend on the choice (section 13.5).

## 2. Layers and modules

| Layer | Module | Namespace | Contents | Depends on |
|---|---|---|---|---|
| kernel | core | `fg` | vectors, boxes, rigid transforms, `Interval`, ids, status enums, seeded RNG, diagnostics, the progress and cancellation context | nothing |
| kernel | graph | `fg::graph` | nodes, parameters, editing, validation, distance-class inference, serialization, diff; from step 2c the feature records, the commands and their history | core |
| kernel | prim | `fg::prim` | one kernel per primitive: value, range, gradient, closest point | core |
| kernel | brep (new) | `fg::brep` | neutral B-rep data, topology validation, the face-set kernel: closest point on trimmed faces, in-trim test, sign, face hierarchy | core, prim |
| kernel | sweep (new, Phase 2, milestone 1) | `fg::sweep` | the shape of a tool as round stages in `(r, z)` with interval numbers (`profile.h`), straight moves, the method for them behind `SweepMethod`, and the swept solid of a tool along its moves as a field (`sweep.h`). Since milestone 2 the index of the moves, a tree of rounded boxes (`move_index.h`), and the float32 path of a cut: one kernel that the processor and the GPU both compile (`kernel32.h`) and the lists it reads (`packed.h`). Planned: arcs (C3), general motion (M4) | core |
| kernel | compile | `fg::compile` | lowering a graph to a program (tape), pruned sub-programs | graph, prim, brep, sweep |
| kernel | boundary (new, 2026-12-07) | `fg::boundary` | the faces, edges and corners of a part designed here, worked out from its program as a read-only `brep` solid with exact distances (`DECISIONS.md`, U33 and G32) | compile |
| kernel | eval | `fg::eval` | evaluator interface, CPU reference backend, certificates; since Phase 2 the limits of memory and time as a layer over any evaluator (`budget.h`, step #33) | compile |
| kernel | cache | `fg::cache` | spatial index interface and implementations | eval |
| kernel | query | `fg::query` | probe, closest point, casts, slices, clearance, deviation, mass properties; since Phase 1.5 the curvature of the one face that wins at a point (`curvature.h`, step #10); since Phase 2 the certified height search of C1 (`highest_point`) | cache |
| kernel | feature (new, step 2c) | `fg::feature` | the state of every feature and the coverage of the surfaces, worked out from the field. The feature records themselves are in graph. Since Phase 1.5 also the round features of an imported part, read by the side the material is on (`recognise.h`, step #23), and their edits as field operations: a plug joined on and a cutter taken away (`edit.h`, step #24) | eval |
| kernel | view (new, Phase 1.5) | `fg::view` | the two new ways to form the surface (step #8): the cells of one fixed grid that may hold surface (`cells.h`), the direct view with a ray a pixel, which takes a cut plane with the camera (`direct.h`), and the kept surface points with their refill after an edit (`witness.h`). A point stands for a flat piece of the surface: the disc of its footprint, cut at up to two lines where its face ends. The triangles of `mesh` are untouched by it | query |
| kernel | mesh (first version in step 3, for display) | `fg::mesh` | feature-preserving extraction; since Phase 1.5 also a mesh for export with its sharp edges where two records meet, and the creases of a shape (`export.h`, steps #12 and #10), beside the display mesh | query, view |
| kernel | scan (new, Phase 1.5) | `fg::scan` | a scan against a part: deviations by status, and how much of every face the scan covers (step #9) | eval, io |
| kernel | dfm (new, Phase 1.5) | `fg::dfm` | the questions a milled part is judged by, as geometry only: clearance and interference of two bodies, wall thickness, corner radius against a tool, reach from a direction (step #11) | query, view, mesh |
| kernel | gpu (P3) | `fg::gpu` | CUDA backend; since Phase 2, milestone 2, also the float32 kernel of a cut on the GPU (`sweep_engine.h`) | compile, eval, cache interfaces, sweep |
| import | io (new, P1) | `fg::io` | importer and exporter interfaces, byte sources and sinks, import results, entity census | core, brep |
| import | step (new, P1) | `fg::step` | ISO 10303-21 parser, mapping of AP203, AP214 and AP242 entities to B-rep data, units, assembly tree | core, brep, io |
| product | project (new) | `fg::project` | project model, commands, revisions, stored resources | graph, brep, io |
| product | process (new, Phase 2, milestone 1; the name is held since step #6) | `fg::process` | built: the stock, a starting shape minus what the tools swept, with a state after every move and what an answer may claim (`stock.h`, step #31), and the frames of a setup from machine zero to a tilted work frame (`frames.h`, step #32), and since milestone 2 the float32 path of a cut as an evaluator, so the limits of memory and time go around it (`float32.h`). Planned: what a machine is told about a cut: feeds, spindle speeds, materials, cutting force (step #17) | the kernel modules |
| product | motion (planned, Phase 2; the name is held since step #6) | `fg::motion` | a toolpath in time: velocity, acceleration, jerk and the distance along the path | process, the kernel modules |
| product | api (new) | `fg::api` | engine facade, job system, importer and exporter registry; since Phase 1.5 `api::Document`, the open model with its history and one state number that goes up with every edit (`document.h`, steps #24 to #27), and the checks of steps #9 to #11 as requests (`checks.h`) | all of the above |
| client | service (new, P4) | `fg_service` executable | HTTP and event stream over the facade | api |
| client | bindings (P2) | Python `fieldgeom` | ctypes and NumPy over a small C interface to the facade (`DECISIONS.md`, G34). Since step #20, first part, also `fieldgeom.shapes`: plain Python that writes a design as a shape file, with no call into the engine (G64) | api |
| client | cli (P1) | `fg` executable | inspect a STEP file, run test cases and benchmarks | api |
| client | web (new, P4) | `web/`, TypeScript | browser UI | the service protocol only |

Rules:

- A module may use only the modules named in its "Depends on" cell, and what those depend on.
- `graph` is pure data and knows nothing about how leaves are evaluated.
- `step` knows nothing about fields and `brep` knows nothing about STEP. The reader produces neutral
  B-rep data. A second CAD format later is a second importer, not a change to the kernel.
- Clients contain no geometry code. Anything a client needs computed, it asks the engine for. That
  is what keeps every UI, including the Phase 1 viewer, replaceable.
- The field is geometry alone (step #6). No kernel or import module includes `process` or
  `motion`, and none holds one of their terms: a feed, a spindle speed, a velocity, an
  acceleration, a jerk. The build check refuses both, and a test plants each fault and sees it
  refused (`tools/check_layering.cmake`). The shape of a tool and the places it takes are geometry
  and stay in the kernel (`sweep`, `brep/brick_score.h`). What the machine does in time is not.
  An answer holds a distance, its bound, a direction, a status and a provenance record, and the
  record is never read back by an evaluator: two designs that differ only in their ids give the
  same numbers bit for bit (`tests/field_apart_test.cpp`).
- Nothing of second order runs through the tree on the GPU (step #10). A curvature is asked of
  the one face that wins at a point, on the processor. The build check refuses a Hessian, a
  second derivative or a curvature in the GPU's code, and a curvature header outside `query`,
  `mesh`, `dfm` and `api` (`tools/check_layering.cmake`).

## 3. Field graph

### 3.1 Nodes, parameters and ids

```cpp
namespace fg::graph {

struct NodeId     { std::uint64_t v; };   // assigned at creation, never reused, serialized
struct ParamId    { std::uint64_t v; };
struct ResourceId { std::array<std::uint8_t, 32> hash; };   // content hash of an immutable blob
using Scalar = std::variant<double, ParamId>;   // a literal or a named parameter (expressions: M7)

enum class Kind {
  Plane, Sphere, Box, Cylinder, Capsule, Cone, Torus,      // primitives
  Profile2D, Revolve,                                       // revolved 2D profile (tools)
  FaceSet,                                                  // one imported solid (section 4)
  Transform, Scale,                                         // rigid; uniform scale
  Union, Intersection, Difference, Complement, Offset,      // hard Booleans and offsets
  Sweep,                                                    // tool + motion (Phase 2)
  // reserved for M7: Extrude, SmoothUnion, RUnion, Shell, Pattern, Redistance, Warp
};

struct Node {
  NodeId id;
  Kind kind;
  std::string name;               // optional, user-facing
  std::vector<NodeId> inputs;
  std::vector<Scalar> args;
  std::vector<ResourceId> resources;   // FaceSet: the imported solid's data
  bool suppressed = false;        // reserved for feature history (M7)
};

class Graph {                     // a value: an edit returns a new version, old versions stay valid
 public:
  NodeId add(Kind, std::span<const NodeId> inputs, std::span<const Scalar> args,
             std::string_view name = {});
  ParamId add_param(std::string_view name, double value);
  Graph with_param(ParamId, double value) const;     // parameter edit
  Graph with_node(const Node&) const;                // structural edit, id preserved
  const Node& node(NodeId) const;
  DistanceClass classify(NodeId) const;              // section 3.2
  std::vector<Diagnostic> validate(NodeId root) const;
};

std::string to_canonical_json(const Graph&);         // deterministic, versioned (section 14)
GraphDiff diff(const Graph& before, const Graph& after);   // by stable id

}  // namespace fg::graph
```

The graph is a directed acyclic graph, so a sub-shape can be used more than once. An assembly is a
union of `Transform` nodes over shared `FaceSet` nodes. All state is in the `Graph` value. There is
no global registry.

Large imported data is not stored inside the graph. A `FaceSet` node names its data by content
hash, and the project keeps the blob (section 12.4). The graph stays small and readable as text, and
two revisions that use the same solid share one copy.

### 3.2 Distance classes

```cpp
enum class DistanceKind : std::uint8_t { Exact, LowerBound, Unknown };
struct DistanceClass {
  DistanceKind outside, inside;
  double lipschitz;     // the field changes by at most this much per mm; 1 for Exact and LowerBound
  bool complete;        // false when part of the boundary is known only by a bounding volume (4.6)
};
```

Definitions, for a node with field `f`, solid `S = {f <= 0}` and true signed distance `d`:

- **EXACT** on a side: `f = d` there.
- **LOWER BOUND** on a side: `f` has the sign of `d` and `|f| <= |d|`. The surface is where it
  should be. Distances away from it may be underestimated, never overestimated.
- **UNKNOWN**: only the sign is meaningful. If the node declares a finite `lipschitz` value `L`,
  then `f / L` is a LOWER BOUND, so the node can still be culled and ray cast.

Composition rules ("weaker" picks the weaker of two kinds; E, L, U abbreviate the kinds):

| Node | Outside | Inside | Why |
|---|---|---|---|
| The seven primitives, revolved exact profile | E | E | closed-form distance |
| Imported face set: valid closed shell, every face of a kind the kernel evaluates exactly | E | E | distance to the nearest boundary point, sign from the solid (section 4) |
| Imported face set with bound-only faces or a failed shell check | L | L, `complete` = false | the magnitude is still a lower bound. The sign is certified only where the per-query result says so (section 4.6) |
| Rigid transform of A | A.outside | A.inside | isometry |
| Uniform scale of A by `s` | A.outside | A.inside | the value is multiplied by `s` (Hart 1996) |
| Complement of A | A.inside | A.outside | sign flip swaps the sides |
| Union (min) of A, B, including an assembly of instances | weaker(A.out, B.out) | L at best | distance to a union is the smaller distance; inside, min only gives the deeper penetration |
| Intersection (max) of A, B | L at best | weaker(A.in, B.in) | mirror image of union |
| Difference A - B | L at best | weaker(A.in, B.out) | it is A intersected with the complement of B |
| Offset growing A by r | A.outside | L at best | exact only beyond the offset surface (Bálint 2019, confirmed independently) |
| Offset shrinking A by r | L at best | A.inside | mirror image |
| Sweep of an exact tool (Phase 2) | E | L | minimum over the motion of exact distances; inside it is the deepest penetration |
| Smooth union (M7) | L | L | the kernel must be shown to keep the rate of change at most 1 |
| R-function Boolean (M7) | U | U | `lipschitz` = (2 + sqrt 2) x the larger child value (my derivation, to be tested) |
| Warp, non-uniform scale (M7) | U | U | `lipschitz` declared by the node, or infinite |
| Redistance of A (M7) | E | E | recomputes the true distance by a certified closest-point search, at a cost |

"L at best" means L if the children are at least L, otherwise U.

Consequences that matter immediately:

- **An imported solid is EXACT on both sides**, like a primitive and unlike a Boolean expression of
  primitives. That is the reason for importing it as one leaf (section 4).
- **An offset of a field that is only a lower bound on the relevant side produces the wrong
  shape**, not just wrong distances. `validate` rejects it and names the fix (a `Redistance` node,
  or restructuring). The same rule covers shells and offset-based fillets in M7. `validate` also
  rejects a node with `complete` = false as the input of any operation that needs a true shape,
  and names the faces responsible.
- **Stock = base - union of sweeps (Phase 2) has an EXACT inside and a LOWER BOUND outside.** "How
  much material is left at this point" is exact with no extra work. "How far is this point in the
  air from the material" is a bound near cusps and is exact wherever the witness check succeeds.

The table is covered by the P2 property tests: declared-EXACT sides are compared with brute-force
distances, declared-LOWER-BOUND sides are attacked with counterexample searches, and a known crease
case checks that the classifier does not claim EXACT where it is not. Hart 1996 and Barbier 2025,
read in the second pass, agree with the rules for union, intersection, complement and difference.
The per-side tracking is my own derivation.

## 4. Imported B-rep: the face-set leaf

### 4.1 What is imported, and what is deliberately not built

The STEP reader (P1) turns a file into neutral, read-only B-rep data. The engine never modifies a
B-rep. There are no B-rep Booleans, no healing and no fillets. The data is used to answer three
questions only: where is the closest point of this face, is this surface point inside the face's
boundary, and which faces meet at this edge or vertex.

```cpp
namespace fg::brep {

struct SourceRef { std::uint64_t entity_id; std::string_view entity_type; };   // "#1234", "ADVANCED_FACE"

enum class SurfaceKind : std::uint8_t { Plane, Cylinder, Cone, Sphere, Torus,      // exact in P2
                                        BSpline, Revolution, Extrusion,            // 4.10
                                        Unsupported };
enum class CurveKind : std::uint8_t { Line, Circle, Ellipse,                       // exact in P2
                                      BSpline,                                     // part 2d
                                      Unsupported };

struct Surface { SurfaceKind kind; Frame3 frame; std::array<double, 4> params; SourceRef source; };
struct Curve   { CurveKind kind; Frame3 frame; std::array<double, 2> params; SourceRef source; };
struct Vertex  { Vec3 point; SourceRef source; };
struct Edge    { std::uint32_t curve, v0, v1; double t0, t1; bool same_sense; SourceRef source; };
struct CoEdge  { std::uint32_t edge; bool reversed; };       // one use of an edge by a face
struct Loop    { std::vector<CoEdge> coedges; };              // STEP orients it with the face on its left
struct Face    { std::uint32_t surface; bool same_sense; std::vector<Loop> loops;
                 std::string name; SourceRef source; };
struct Shell   { std::vector<std::uint32_t> faces; bool closed; bool is_void; };
struct Solid   { std::vector<Shell> shells; std::string name; SourceRef source; };

struct Model {                      // one part, in millimetres, in its own frame
  std::vector<Surface> surfaces;  std::vector<Curve> curves;  std::vector<Vertex> vertices;
  std::vector<Edge> edges;        std::vector<Face> faces;    std::vector<Solid> solids;
};

class FaceSet;                      // one solid prepared for evaluation: checked topology, per-edge and
                                    // per-vertex sign data, face hierarchy, measured tolerance

}  // namespace fg::brep
```

Every item keeps the id and type of the STEP entity it came from, so a diagnostic or a picked face
can always be traced to a line of the file.

### 4.2 Distance to one trimmed face

The unsigned distance from a point `p` to the solid's boundary is the smallest distance to any of
its faces. One face `F` is a region of a surface `S`, bounded by loops of edges. The closest point
of `F` is either in the interior of the face or on its boundary. If it is in the interior, the line
from it to `p` is perpendicular to `S` there. Such a point is called a foot point. So:

```
distance(p, F) = the smaller of
    |p - q|  for each foot point q of S that lies inside F          (interior term)
    distance from p to each boundary edge of F                      (boundary term)
```

The foot points of the five analytic surfaces have closed forms:

| Surface | Foot points for a general `p` | Special positions of `p` |
|---|---|---|
| Plane | 1 | none |
| Sphere | 2 (near side and far side) | at the centre: every point |
| Cylinder | 2 (near side and far side, at the height of `p`) | on the axis: a whole circle |
| Cone | up to 2 (one per straight line of the cone in the plane through `p` and the axis), and the apex | on the axis: whole circles |
| Torus (ring) | 4 (two on each circular cross-section in the plane through `p` and the axis) | on the axis: whole circles. On the centre line of the tube: a whole cross-section circle |

Only some of these can be closest points, but all are tested. An extra candidate that passes the
in-trim test of section 4.3 is a real point of the face, so it can never make the result too small.

At a special position the foot points form a connected family, all at the same distance. One
representative is tested. If it is outside the face while another member is inside, the family
crosses the boundary of the face, and the crossing point is at the same distance and is found by
the boundary term. (My own argument.)

The boundary term needs the closest point on each edge curve:

| Edge curve | Method |
|---|---|
| Line segment | closed form |
| Circular arc | closed form: the nearest point of the full circle if it lies on the arc, otherwise the nearer end. Exact, because the distance grows steadily with the angle away from the nearest point |
| Elliptical arc | the stationary points are the roots of a quartic. They are isolated with interval arithmetic inside the arc's range, and the width of each isolating interval is added to the error bound |
| B-spline curve, hyperbola, parabola (part 2d) | the stretch of the edge is cut into Bezier pieces with boxes for control points (`brep/bezier.h`). The stationary points of the distance on a piece are roots of a polynomial, enclosed with interval arithmetic by subdivision. The width of each enclosure is added to the error bound |
| Other curves | the face is bound-only (section 4.6) |

Both terms use points that are really on the face, so the result is never below the true distance.
The true closest point is always among the candidates, so it is never above it either, apart from
rounding and the two terms that sections 4.3 and 4.5 add to the error bound. This is my own
derivation. The tests in section 4.11 are what make it usable.

### 4.3 Is a surface point inside the face?

A foot point lies on the whole surface. Whether it lies inside the face is decided on the surface,
by following a curve of the surface from the point and looking at where it crosses the boundary.
The answer is one of three: inside, outside, or undecided. Comparisons are made on intervals, and
an undecided point is known to be within a tiny, computed distance of the boundary.
The curves used are the surface's own coordinate curves. Each is a line or a circle lying in a
plane, and "where does this plane cut that edge" has a closed-form answer for line, circle and
ellipse edges.

| Surface | Path from the point | Decision |
|---|---|---|
| Plane | a straight ray in the plane | an odd number of crossings means inside |
| Cylinder, cone | the straight line of the surface through the point (away from the apex for a cone) | an odd number of crossings means inside, because the face is bounded and the line is not |
| Sphere | an arc of a great circle from the point to a place whose side is known. There is no far end to count from | the known places are found once, when the solid is prepared. An odd number of crossings on the way means the point is on the other side from the known place (as built in step 2; the first design read the side off the direction of the first edge crossed) |
| Torus (P2: faces bounded by the torus's own coordinate circles) | none needed | the face is a rectangle in the torus's two angles, so the test is two interval checks |

The classic failure of such tests is a path that passes through a vertex or runs along an edge.
Three rules prevent it:

- The position of a vertex on the surface is computed once and shared by the edges that meet
  there, and spans are half-open. The two edges at a vertex therefore can never both claim a
  crossing, or both miss it.
- An edge that lies along the path is not a crossing.
- A path that touches the boundary without crossing it changes the count by two or by zero. Either
  leaves the answer unchanged.

**Why small errors here are harmless (my own argument).** Suppose the test can be wrong only for
points within a distance `delta` of the face's boundary. A foot point wrongly accepted is then
within `delta` of a real boundary point, so the result is at most `delta` too small. A foot point
wrongly rejected is within `delta` of a boundary point that the boundary term does find, so the
result is at most `delta` too large. So `delta` is added to the error bound, and no decision near
the boundary has to be exact. `delta` is the computed width of the undecided band, plus the file's
tolerance where the boundary itself is uncertain (section 4.5).

Bao 2025 treats the same question in the surface's parameter domain with winding numbers, unrolling
cylinders and tori onto the plane. A slow winding-number computation of that kind is the
independent method the P2 tests compare this one with.

What P2 supports: on planes, cylinders, cones and spheres, any loops whose edges are lines, circles
and ellipses. On tori, faces bounded by the torus's own coordinate circles, which is the usual
fillet patch. Anything else is not guessed at. The face becomes bound-only and is listed.

**A cone face that holds its apex with nothing there.** Some exporters write the side of a cone
with the base circle as its only boundary: the face runs to the tip, and no vertex or edge marks
it. Plane, cylinder and cone faces otherwise stay within the hull of their edges, and this is the
one exception. At the apex every straight line of the cone starts, so the in-trim test follows one
of three fixed ones and takes the first that can be decided. The check against real files found
this case (fixture `cone_bare_apex.stp`).

**The box of a face** (`plans/VIEWER_FIXES.md`, item 1) is the box of its edges: of the stretch
each edge covers, never of its whole curve, since a short edge on a long ellipse was found to give
a box metres tall. A cylinder or a cone face is also cut down to the band of its surface between
its lowest and highest boundary point. The box takes in the apex of a cone only when the apex may
belong to the face. That is decided once, when the solid is prepared: when the boundary keeps well
clear of the apex and lies on one half of the cone, the apex belongs to the face exactly when the
boundary goes around the axis an odd number of times, counted on pieces of the edges that each turn
less than half a turn about the axis. The same answer serves the in-trim test for every point of
the surface nearer to the apex than half that clearance (fixture `cone_two_cuts.stp`, whose cut
takes the apex away). Otherwise the apex is taken in unless the in-trim test says for certain that
it is outside. The box is grown by the solid's gap and the rounding of frames, as the slack is
(section 4.5), and the box that `fg inspect` reports also adds the apex when the face's loops go
around the axis an odd number of times. Spheres and tori still get the box of the whole surface.

**As built in part 2d: edges on B-spline curves, hyperbolas and parabolas** (`DECISIONS.md`, E1 to
E12). Where a path's plane cuts such an edge is again a root of a polynomial on each Bezier piece.
A crossing is counted only when it is certain: one simple root, strictly inside a piece. A place
that is not certain is settled by the two ends of the stretch, whose sides of the plane give the
parity of all crossings, or the path answers undecided and another path is tried. Two things
changed with these edges:

- **Sphere and torus: the known places** come from the boundary point nearest to a probe. The
  probe is on the left or the right of the edge there, and that says inside or outside. On a torus
  this is used only closer to the boundary than 0.9 of the smaller of the tube's radius and the
  hole's, where a ball touches the torus in one place only. (My own argument.) The probes on a
  torus are twelve fixed places and a short step to either side of the middle of every edge, so
  that a small patch is found wherever it lies.
- **Torus: any boundary.** When the face is no rectangle in the two angles, three rings are used:
  circles round the axis at three fixed tube angles. A point is carried along its tube circle to a
  ring and along the ring to a known place, and its side changes with every crossing on the way.

So what is supported now: on all five surfaces, any loops whose edges are lines, circles, ellipses,
B-spline curves up to degree 16, hyperbolas and parabolas.

### 4.4 Sign

For a closed, consistently oriented shell, the sign at `p` follows from its closest point `q`
alone. Bærentzen and Aanæs 2005 prove this for triangle meshes:

| The closest point is | Normal used |
|---|---|
| inside a face | the face's outward normal at `q` |
| on an edge | the sum of the outward normals of the two faces that share the edge, at `q` |
| at a vertex | the sum of the outward normals of the faces around the vertex, each weighted by the angle of that face's corner there |
| the apex of a cone | the cone's axis, pointing out of the solid (the limit of the vertex rule) |

`p` is outside when `(p - q) . normal > 0`. STEP states which faces share each edge and vertex, so
nothing has to be searched for or inferred.

Why this carries over from triangles to curved faces (my own argument, to be tested): whether `p`
is inside depends only on the tangent planes of the faces at `q`, because the straight segment from
`q` to `p` meets no other part of the boundary. The curved faces can therefore be replaced by their
tangent planes at `q`, which is the triangle case.

Where the rule cannot decide: an edge or vertex where two faces fold back onto each other, so that
their normals cancel. Such features are found at import and marked. For a closest point on one of
them the leaf uses the fallback.

**Fallback and independent check.** Counting boundary crossings along straight rays from `p`. The
kernel already has what it needs for that (ray against plane, cylinder, cone, sphere and torus,
followed by the in-trim test). It is used in three places: at the marked features, as a
second opinion in the tests, and in the P6 report on real files. If real files show gaps that ray
counting cannot tolerate, the generalized winding number is the replacement (Jacobson 2013;
Spainhour and Weiss 2025 for curved faces). It is not the primary method because it is global,
approximate and slow: one accelerated example in Spainhour 2026 takes about two seconds for 125,000
points on 14 CPU threads.

As built: six fixed directions are tried in turn, and a ray is given up when it touches a surface,
when the in-trim test cannot decide, or when it crosses a face's surface within `4 x tau` of that
face's edges (section 4.5), on the face or just beside it. In a file with gaps two faces may
disagree about where their common edge runs, so a ray that close to it may go through both or
through neither. When all six are given up there is no answer from rays. What is not covered: a
ray that runs almost along a face of a file with large gaps can cross the surface farther from the
edge than `4 x tau` and still pass through the gap (`OPEN_QUESTIONS.md`).

**The walk (since the freeform faces, 4.10).** A ray is also given up when it may meet a freeform
face, because such a face has no ray test. The leaf then walks from `p` along a straight line: every
step is 0.9 times the distance that is certainly clear of the surface, so no step can cross it and
every place on the way has the same side as `p`. The walk ends at the first place whose side is
certain from its nearest face. When no direction ends at such a place, the side stays open.

**Checks at import.** A shell is accepted as closed and oriented when every edge is used exactly
twice, once in each direction. The Euler characteristic is computed and reported. Whether the
normals point outward is checked by evaluating the sign at a point outside the bounding box. An
outer shell that turns out to be inside out is reported and read as the bounded solid. Void shells
of a solid with cavities are expected to face the other way.

### 4.5 The tolerance of the file, and the error bound

A STEP file describes each boundary curve three times: as vertex points, as an edge curve, and as
the edges of the two surfaces that meet there. The three agree only to the tolerance of the system
that wrote the file. The file therefore defines the solid only up to that tolerance, and no reader
can do better.

- The importer **measures** the tolerance of each solid: the largest gap between a vertex and the
  ends of its edge curves, and between an edge curve and each of its two surfaces. For analytic
  pairs these gaps are bounded in closed form. The measured value `tau` is compared with the
  uncertainty the file itself states, and a disagreement is reported.
- `tau` is stored with the leaf. Every sample's `error_bound` includes `2 x tau`: once because the
  file's edge curves may be that far off the surface, and once because two neighbouring faces may
  disagree by that much about where their common boundary runs. This is my own derivation
  (`docs/specs/P2.md`, section 3), checked by tests that perturb a file by a known amount.
- The bound is relative to the file as stated: each face is its surface trimmed by its own edge
  curves. If a file's curves are wrong in a way that still lies on its surfaces, no reader can
  know.
- Within about `tau` of the boundary the sign is not certified. The result contract already says
  this: a sign is promised only when `abs(value) > error_bound`.
- A solid whose measured tolerance is unusually large loads anyway, with a warning and a
  correspondingly large bound.

### 4.6 Faces that cannot be evaluated exactly yet

A face is **exact-kind** when its surface, every one of its edge curves and its loop structure are
of kinds the kernel evaluates exactly. In P2 that means the surfaces and curves of sections 4.2 and
4.3. Every other face is kept as a **bound-only face**: a certified bounding volume that contains
the face, and nothing else. For a B-spline surface the volume comes from its control points. For an
analytic surface with a B-spline edge it comes from the surface's own extent and the edge's control
points.

For a query at `p`, let `u` be the distance to the nearest exact-kind face and `l` the smallest
distance from `p` to the bounding volume of any bound-only face.

- If `l > u`, no bound-only face can be the nearest one. The result is the normal certified one.
- Otherwise the magnitude returned is the smaller of `u` and `l`, which is still a lower bound on
  the true distance. The sign cannot be certified, so the status is `unknown` and the error bound
  is infinite.

So a model with a few unsupported faces loads, is exact and certified everywhere those faces
cannot matter, and says "unknown" in the regions near them. The API reports every such face with
its STEP entity id and type, and the UI lists them and can show the affected regions. Nothing is
dropped and nothing is guessed.

As built in step 2: the volume of a bound-only face is one box. For a B-spline surface it is the
box of its control points, whose numbers are not validated before P5. A face on a surface of
revolution or of linear extrusion gets no box yet. Such a face is counted as unbounded, the whole
solid then has no answer anywhere (status `unknown`), and the diagnostic `face_set.unbounded` says
so. The other diagnostics of this kind are `face_set.bound_only`, `face_set.open` (a shell that is
not closed: never certified) and `face_set.inside_out`.

As built in part 2d: a face is no longer bound-only because of a B-spline, hyperbola or parabola
edge. What remains is an edge whose curve is refused: a B-spline curve above degree 16, with a
weight that is not positive, with knots that decrease, or without its data. The diagnostic names
the reason ("an edge of it ..."). A refused curve whose numbers are sound is boxed by its control
points and its face is bound-only. One whose numbers are not sound has no box: on a sphere or a
torus the surface bounds the face, on a plane, cylinder or cone the face counts as unbounded and
the whole solid has no answer (`DECISIONS.md`, E7).

As built with the freeform faces (item 3, 2026-12-08): faces on B-spline surfaces and on surfaces of
revolution and of linear extrusion are evaluated (section 4.10). What stays bound-only is a face
whose surface is refused there, and a face whose loops do not close. Offset surfaces and the other
kinds in `SurfaceKind::Unsupported` still have no box.

### 4.7 Ranges, the face hierarchy and per-cell face lists

This is how culling works for a face set. It uses the rule the architecture already had.

- **Face hierarchy.** Each solid gets a bounding volume hierarchy over its faces, built once at
  import in the solid's own frame. Instances of the same part share it.
- **Point query.** The hierarchy is searched nearest-first. A branch is skipped when the distance
  from `p` to its bounding box is larger than the best distance found so far. A skipped branch
  cannot contain a closer point, so the result is the exact minimum over all faces.
- **Range over a box** with centre `c` and half-diagonal `r`. A lower bound `lo` on the unsigned
  distance comes from the bounding boxes. An upper bound `hi` is the unsigned distance at `c` plus
  `r`. If `lo > 0` the boundary does not enter the box, so the sign is the same throughout and the
  range is `[lo, hi]` or `[-hi, -lo]`. Otherwise it is `[-hi, hi]`. The range is intersected with
  "value at `c` plus and minus `r`", which is valid because the leaf is a distance.
- **Per-cell face list.** For a cell of the spatial cache, face `F` is dropped when the smallest
  distance it could have anywhere in the cell is strictly larger than the largest distance some
  other face could have there. That is the pruning rule of section 7.2 applied to "minimum over
  faces". A dropped face can never be the nearest one in the cell, not even in a tie, so the
  value, the closest point and the face identity are the same with and without the list.
- **The sign survives pruning.** Each edge record names both of its surfaces and each vertex record
  carries its weighted normal. A cell's list therefore has what section 4.4 needs even when a
  neighbouring face was dropped.

Pujol and Chica 2023 build the same per-cell lists for triangle meshes with a tighter and more
expensive test. P3 starts with the rule above and measures whether the tighter one is worth it.

### 4.8 What a result from a face set promises

- A face set that is complete and passed the shell checks is EXACT on both sides. A sample from it
  is `certified`, with an error bound made of rounding, the in-trim term `delta` and the tolerance
  term. No witness check is needed when the face set is the whole model.
- Inside a larger expression (an assembly, or later a stock) it behaves like a primitive. It
  returns its closest point, which is what the witness check of section 6.2 asks of every leaf.
- The gradient is the unit vector from the closest point to `p`, with the sign applied. On the
  surface itself it is the normal used in section 4.4.
- Identity: `PatchId.face` is the index of the face in the part's model (`brep::Model::faces`),
  the same number for every solid and every use of the part. The model maps it to the STEP entity
  id, the face's name if the file gives one, and its surface kind (section 9).
- A face set names itself by a content id: the SHA-256 of a canonical dump of everything its
  answers depend on. A `FaceSet` node of the graph refers to its solid by this id.

### 4.9 Assemblies

A STEP assembly is a tree of occurrences, each placing a part or a sub-assembly with a rigid
transform. It becomes a union of `Transform` nodes over shared `FaceSet` nodes, and each occurrence
gets an entry in the instance table (section 9).

- Outside all parts, the union's value is the smallest part distance, which is the true distance
  to the assembly. It is certified wherever the witness check passes.
- Where two parts touch face to face, which is normal in an assembly, the closest point of one part
  lies on the other. The witness check fails there by design and the result is bound-only. These
  places are listed in the P6 report, as the brief decides.
- Every occurrence is also a node of its own, so the viewer can evaluate, mesh and show one part
  without its neighbours.
- At a point the reference asks the part whose box is nearest, and then only those whose box is not
  certainly farther than what it found (since P6, `src/eval/reference.cpp`, decision G56). No bit of
  an answer changes by it: `EvalOptions::every_solid` asks them all, for the test.

As built in step 2 (`api::Scene`, `include/fieldgeom/api/scene.h`): an import becomes one field.
Each solid is one `FaceSet` node, stored once. A part is the union of its solids, a component is
the union of its part and one `Transform` node per child occurrence over the child's shared
node, and the root is the union of the root components. `describe(scene, patch)` turns a `PatchId`
back into part, solid, face and the path of occurrences. Nothing is dropped in silence:

- a use that closes a cycle or names a missing component is left out and reported
  (`scene.bad_occurrence`), and a part that no component uses is kept at the root
  (`scene.part_not_placed`);
- an assembly that expands to more than 200,000 placed solids is refused
  (`scene.too_many_placements`), and an import without a solid has no field (`scene.empty`).

### 4.10 Freeform faces (P5)

A trimmed B-spline face has no closed formula for its nearest point. As built in item 3
(`brep/patch.h`, `src/brep/patch.cpp`, `src/brep/patch_trim.cpp`, report: `reports/FREEFORM.md`):

**One kind of surface.** Every freeform surface is turned into a grid of Bezier patches, with
weights where it has them. A B-spline surface is cut at its knots. A surface of linear extrusion is
its profile times a line. A surface of revolution is four quarter arcs times its profile. All three
are the same surface as the file's, up to rounding. An endless surface is cut at the box of the
face's boundary. A profile that meets its axis is cut there.

**Nearest point.** Pieces of the patches are searched, best first, and cut in halves:

- The control points give a box and a plane that bound the distance to a piece from below. A place
  found on the surface by a few Newton steps bounds it from above.
- Around its nearest place the squared distance minus a constant is itself a polynomial. When the
  second differences of its control values prove it convex, the piece has one low point. If that
  point lies in the face, the piece is done. If it lies outside, the piece's nearest place is on the
  face's boundary, which the edges answer.
- Where neither holds, cutting goes on until the two bounds are within 5e-5 mm. The search stops
  after 4,000 cuts and then says how far it got: the answer's error bound is what is left.

**Trim.** Every edge of the face is followed on the surface, so it is known as a line in the
surface's two parameters, within a stated width. A place is inside, outside or too near to such a
line to tell. Seams and poles are crossed while following. "Too near to tell" never becomes a
guess: the place then counts for the lower bound and not for the upper one.

**Refused, with the reason in the diagnostic:** degrees above 16, weights that are not positive,
hyperbolas and parabolas as profiles, loops that do not close, and a profile that passes over the
same points twice when nothing says which time is meant.

**A surface that passes through itself**, as that of a coil spring whose turns overlap, makes the rule
of section 4.4 call wrong sides certain. Every solid is therefore searched when it is prepared
(since P6; `EngineConfig::overlap_check = Freeform` keeps the way before, solids with freeform faces
only). The search starts from up to 96 places on freeform faces, up to 96 middles of the corners of
flat and round faces, and 48 places in the box: a walk moves away from the surface without ever
crossing it, so in a sound solid it stays on one side. Beside a place of the surface it also asks
two points, one on either side: with nothing nearer, both on the same side means flat pieces lying
on top of each other, unless four places beside it along the surface say otherwise (a line contact
at an edge is not a crossing). When it meets both sides, the solid gets the warning
`face_set.crossing` and is read as one body:

- A ray from the point counts each passage out of the material as 1 and into it as -1. The sum says
  how many times the surface goes around the point. At least once is inside, 0 is outside. Less than
  0 is a pocket that is wrapped the wrong way round, and it gets no side.
- The nearest piece of the surface may lie inside the material. It is the boundary where the point
  is outside and in front of it, or inside once and behind it. Where that cannot be read off the
  surface, a place just beyond it is asked: when it is on the other side, the boundary is there.
- Elsewhere the answer holds on one side only: inside an overlap a point is at least as deep as it
  says, and the status is bound-only.
- Such a solid gets no bricks. The processor answers for it.

Finding nothing proves nothing (`OPEN_QUESTIONS.md`, A7).

**A ray through a freeform face** (`src/brep/patch_ray.cpp`) is followed with a proof. Seen along the
ray, a piece of the surface is a map from two parameters to a plane. Pieces are cut until that map,
straightened at its middle, provably brings any two places closer together. Then the ray goes through
the piece once or not at all. A ray that touches the surface, or passes within a margin of a patch's
side, is given up and the next direction is tried. Only solids whose surface passes through itself
use this so far.

**On the GPU** a freeform face is a set of boxes that says "ask the processor here". The answers are
the same, and they come at the processor's speed. The search itself does not run on the GPU yet.

### 4.11 What the tests must show before any of this is relied on

Details and pass criteria are in `docs/specs/P2.md`. In outline:

- Hand-written STEP files of a box, a cylinder, a sphere, a torus and a bracket are also built as
  Boolean expressions of primitives. The **sign** of the face-set leaf must equal the sign of the
  expression at every test point outside the error band. This reference is fully independent of
  the B-rep code.
- The **distance** must agree with the primitive's closed form where one exists, and elsewhere must
  never exceed a brute-force upper bound from dense samples of the faces, and must be within the
  sampling step of it.
- The **in-trim test** is compared with the slow winding-number method on random surface points.
- The **face identity** of each result must be the face that the brute-force search finds nearest.
- The **tolerance term** is tested by perturbing edge curves of a file by a known amount.
- Results **with the face hierarchy and without it** must be identical.

## 5. From graph to program

`compile` turns a graph, a root and a set of parameter values into an immutable **program**:

```cpp
namespace fg::compile {

enum class LeafKind : std::uint8_t { Plane, Sphere, Box, Cylinder, Capsule, Cone, Torus,
                                     Revolve, FaceSet, Sweep };

struct Leaf {                 // one primitive, one imported solid or one sweep, ready to evaluate
  LeafKind kind;
  RigidTransform world_to_local;      // every transform above the leaf, composed in float64
  double scale;                       // uniform scale above the leaf, 1 if none
  std::array<double, 8> params;       // primitives: in the leaf's own frame
  std::uint32_t resource;             // FaceSet: index into Program::face_sets
  graph::NodeId source;               // for identity
  std::uint32_t instance;             // index into Program::instances (section 9)
  Box3 bounds;                        // where the leaf's surface can be
};

enum class Op : std::uint8_t { Leaf, Min, Max, Neg, Offset, MinRange, MaxRange };
struct Instr { Op op; std::uint32_t a, b; double c; };   // operands index earlier results or leaves

struct Program {
  std::vector<Leaf> leaves;
  std::vector<Instr> tape;            // postfix order, last instruction is the root
  std::vector<std::shared_ptr<const brep::FaceSet>> face_sets;   // shared between instances
  std::vector<InstanceInfo> instances;
  DistanceClass root_class;
};
struct ProgramRef { std::uint32_t id; };   // a pruned sub-program stored in the cache

// The whole leaf interface. Every leaf kind provides exactly these two functions.
struct LeafSample { Interval value; Vec3 gradient; Vec3 closest; std::uint32_t face; };
LeafSample leaf_eval(const Program&, std::uint32_t leaf, const Vec3& p);
Interval   leaf_range(const Program&, std::uint32_t leaf, const Box3& box);

}  // namespace fg::compile
```

- **Leaf-level instructions.** Keeter's tapes are made of arithmetic operations, which is right for
  arbitrary formulas. Ours are made of whole leaves, because the things the brief requires per
  result (identity, closest point, distance class, error bound) are properties of leaves.
- **One interface for every leaf.** The evaluator, the cache, the witness check and the queries use
  only `leaf_eval` and `leaf_range`. An imported solid goes through the same code paths as a
  sphere. This is the brief's requirement that a face set "support the same leaf interface as
  primitives".
- **Transforms are folded into leaves**, so evaluation never walks a transform stack. An assembly
  with a thousand occurrences of one bolt is a thousand small leaves that share one face set.
- **`MinRange` / `MaxRange`** take a contiguous run of leaves. An assembly is one `MinRange` over
  its occurrences. A stock with 500,000 moves (Phase 2) is one `MinRange` over 500,000 sweep
  leaves, and the cache stores, per region, the short list of indices that matter there. This is
  Sullivan's per-cell reference list.
- **Ties are broken by the lower leaf index**, and inside a face set by the lower face index. That
  makes the winner, and therefore the patch id and gradient, deterministic.
- A parameter edit recompiles. Comparing leaves by `source` id between the old and new program
  gives the changed leaves, and the union of their old and new bounds is the region the cache must
  rebuild.

## 6. Evaluation API

### 6.1 Results

```cpp
namespace fg::eval {

enum class Status : std::uint8_t { Certified, BoundOnly, Unknown };

struct PatchId { std::uint64_t node; std::uint32_t face; std::uint32_t instance; };

struct Sample {
  double value;         // field value in mm, negative inside
  double error_bound;   // >= 0, mm; meaning depends on status, below
  Vec3 gradient;        // gradient of the winning leaf, in world axes
  PatchId patch;        // the winning leaf and which of its faces
  Status status;
};

struct Range { double lo, hi; };    // guaranteed: lo <= f(x) <= hi for every x in the box

enum class Certify : std::uint8_t { None, Witness, Exact };
struct EvalOptions {
  bool gradient = true;
  Certify certify = Certify::Witness;
  double exact_tolerance_mm = 0.0;      // for Certify::Exact
  std::uint32_t exact_budget = 0;       // maximum branch-and-bound steps for Certify::Exact
  double within_mm = 0.0;               // above 0: a certified value may be off by this, on top of the
                                        // file's gaps, and a GPU may answer. 0: the reference, bit for bit
};

class Evaluator {
 public:
  virtual void eval(std::span<const Vec3> points, const EvalOptions&,
                    std::span<Sample> out) const = 0;
  virtual void range(std::span<const Box3> boxes, std::span<Range> out) const = 0;
  virtual std::size_t batch() const;    // how many points to ask for at once
  virtual ~Evaluator() = default;
};

}  // namespace fg::eval
```

What a result promises, with `d` the true signed distance:

| Status | Promise |
|---|---|
| certified | `abs(value - d) <= error_bound` |
| bound-only | `d` has the sign of `value`, and `abs(d) >= abs(value) - error_bound`. Nothing is promised about how much larger `abs(d)` is |
| unknown | no distance is promised. The sign of `value` is meaningful only when `abs(value) > error_bound`. An infinite `error_bound` means that not even the sign is known, which is what a point near a bound-only face returns (section 4.6) |

In every status the point is certainly inside when `value < -error_bound` and certainly outside
when `value > error_bound`. Values from nodes with a `lipschitz` above 1 are divided by it before
they are returned, so a bound-only value is always a bound in millimetres.

The API is batch-first (arrays in, arrays out) because that is the only shape that maps to a GPU,
to NumPy and to a network request without copies or chatter.

### 6.2 The witness check

This is the step that turns a bound into a certified distance. The idea of a per-query certificate
that may answer "unknown" is from Pei 2026. That paper proves it for hard union and for shapes
without sharp edges. The version below is my own derivation. It covers any min/max tree and needs
only exact leaves.

Let `p` be the query point and let the winning leaf at `p` be `w`, with an EXACT class on the side
`p` is on. Let `q` be a closest point to `p` on the surface of `w`, which every leaf returns. Walk
from `w` up to the root. At each min node on the way, every other child must be positive at `q` by
more than a margin. At each max node, every other child must be negative at `q` by more than the
margin. The margin is the position error of `q` plus the error bounds of the sibling values.

If the check passes, then near `q` the composite field equals the field of `w`, so `q` is on the
composite surface. The true distance is then at most `|p - q|`, which is `|value|`. Because the
value is also a lower bound, the two are equal: the value is the exact distance, `q` is the closest
surface point, and the status is certified. If the check fails, nothing is claimed and the status
stays bound-only.

Details the implementation must respect:

- The siblings are evaluated at `q` with the expression that is valid **at `q`**, not the pruned
  expression of the region that contains `p`.
- A tie at `q` fails the check. Coincident and tangent surfaces therefore report bound-only. Parts
  of an assembly that touch are the common case (section 4.9).
- For a face-set leaf the position error of `q` includes the leaf's tolerance term.

With `Certify::Exact` a failed check escalates to a branch-and-bound closest-point search over the
cache (Snyder 1992 is the template), which either returns a certified distance within the requested
tolerance or stops at its budget and returns the best bound.

Tests: P2 compares certified results with brute-force distances on random scenes. A certified
result that disagrees beyond its bound is a hard failure.

### 6.3 Ranges

`range(box)` returns an interval that is guaranteed to contain the field over the box. For each
leaf it is the intersection of two valid enclosures:

- the leaf's own range: the natural interval evaluation of a primitive's formula, which is tight
  for the primitives whose formula uses each coordinate once (sphere, box, cylinder, capsule,
  torus), or the bounding-volume range of a face set (section 4.7);
- value at the box centre, plus and minus the leaf's `lipschitz` times the half-diagonal, which is
  tight for small boxes and unaffected by rotation (Galin 2020, Barbier 2025).

Min and max of intervals are exact, so operators add no looseness.

Barbier 2025 reports that the second enclosure alone prunes about as well as interval or affine
arithmetic for trees of distance primitives. The CPU reference keeps both. The GPU backend may use
only the second, with a rounding margin, wherever a rate bound exists (section 7.5).

### 6.4 Floating point

- The reference backend computes in IEEE float64, compiled without fast-math and without fused
  multiply-add contraction. A unit test detects either.
- `Interval` rounds outward by stepping each computed bound to the next representable number
  (`std::nextafter`). Basic operations and square root are correctly rounded by IEEE 754, so one
  step encloses the exact result. No rounding mode is changed, so there is no hidden global state
  and the code is safe under threads and optimization.
- **The reference backend evaluates point values as degenerate intervals.** The half-width of the
  result is the rounding error, reported in `error_bound`. It costs a small constant factor, which
  is acceptable for a reference whose job is to be right.
- Kernels are written once as templates over the scalar type and instantiated for `double` (the
  later fast path) and `Interval` (reference values and ranges).
- Kernels use only correctly rounded operations. Angles on a surface are compared through sines and
  cosines obtained from coordinates, not through inverse trigonometric functions.

## 7. Spatial cache

### 7.1 Interface

```cpp
namespace fg::cache {

enum class CellClass : std::uint8_t { Inside, Outside, Boundary };

struct CellView {
  Box3 box;
  CellClass cls;
  eval::Range range;              // of the full field over the cell
  compile::ProgramRef pruned;     // the leaves, and inside face sets the faces, that matter here
  std::uint32_t first_cut_move;   // Phase 2: smallest move index that may have removed material here
};

class SpatialIndex {
 public:
  virtual void build(const compile::Program&, const Box3& domain, const BuildPolicy&,
                     JobContext&) = 0;                                   // reports progress, can be cancelled
  virtual void insert(std::span<const std::uint32_t> new_leaves) = 0;    // incremental stock update
  virtual CellView locate(const Vec3& p) const = 0;
  virtual void visit(const Box3& region, CellVisitor&) const = 0;
  virtual CacheStats stats() const = 0;                                  // cells, bytes, depth
  virtual ~SpatialIndex() = default;
};

}  // namespace fg::cache
```

Queries see only this interface. The first implementation is an octree on the CPU. A hash grid of
bricks and a NanoVDB index grid are the candidates for the GPU. NanoVDB can now change its tree on
the GPU (Sifakis 2026), which a growing stock needs, and we would use it as an index and not as the
field itself. Its licence was checked as the brief asks: the OpenVDB repository, which contains
NanoVDB, carries the Apache License 2.0 (read from the repository on 2026-12-03). Nothing is built
on it before you say so, and gate G1 compares it with the hash grid.

### 7.2 Pruning rule

For a min node over a region, child `j` is dropped when its lower bound over the region is strictly
greater than the smallest upper bound among the children. For a max node, the mirror rule. A
dropped child can never win anywhere in the region, not even on a tie, so evaluating the pruned
program gives the same value, the same winner and the same patch id as evaluating the full one.
This is the rule in Keeter 2020 applied to leaves. Barbier 2025 arrives at the same rule from
values at the cell centre and confirms that the pruned tree is value-preserving.

The same rule serves three places: the leaves of a min or max node, the faces inside a face set
(section 4.7), and in Phase 2 the moves of a stock.

That is the entire correctness argument for culling: **results with culling are identical to
results without because nothing that could affect a result is ever removed.** The tests still check
it bit for bit, in P3 for face sets and in C2 for sweeps.

One thing in Barbier 2025 is not adopted for values: replacing far-away parts of the tree by a
constant. That keeps a lower bound, not the same value. It may be used to classify cells and to
step rays, never to answer a query that is reported as certified.

### 7.3 Subdivision

A cell is split when its pruned program has more than a set number of leaves or faces and it is not
at the maximum depth. Sullivan 2012 found 4 to work well for milling. The number is a tunable and
the benchmarks will sweep it. The hierarchy is wide and shallow (several levels of 4 x 4 x 4 or
8 x 8 x 8) because that is what maps to a GPU (Keeter 2020, Barbier 2025). Cells that are certainly
inside or certainly outside keep only their range.

### 7.4 Stock update and provenance (Phase 2)

Adding move `i` inserts one sweep leaf. Only cells that meet the leaf's bounds are touched: the
leaf's range over the cell decides whether it joins the cell's list, and the list is pruned again
because a new cut can make older ones irrelevant.

`first_cut_move` is recorded at insertion time and cannot be derived later, because pruning drops
early moves that a later, deeper move has overtaken. Its meaning is conservative: the smallest move
index whose swept volume may reach material in the cell. The exact first-cut index at a point is a
query over the unpruned leaves near that point.

**As built in Phase 2, milestone 1 (2026-12-11, `specs/PHASE_2_M1.md`, `DECISIONS.md`, G89 to
G91 and G93).** The stock is held without a cache: a graph of the starting shape minus one
`Sweep` leaf for every cut, where a cut is one tool along a row of moves (`process::Stock`). The
stock after move `i` is state `i`, and a state is compiled from the cuts up to that move. Every
move has a box, and a move whose box is certainly farther than the best answer so far is not
asked, which changes no bit. The first move to cut at a point is not recorded: the record of the
surface names the move the answer comes from. The cells, their pruned lists and
`first_cut_move` of the paragraphs above are C2. The limits of memory and time (#33) are a layer
over any evaluator (`eval::evaluate_within`): it is tested with a stand-in and is not under the
GPU or in the service yet.

**As built in Phase 2, milestone 2 (2026-12-11, `specs/C2.md`, `DECISIONS.md`, G95 to G106).**
The moves have an index, and it is a tree of boxes, not cells with lists
(`sweep/move_index.h`, behind `sweep::MoveIndex`). An entry is one stage of the tool on one
move. Its box is rounded: the box of the core of the stage along the move, and the corner
radius around it. A node holds the box of everything below it and the earliest move below it,
so `Swept::first_move_in` gives the first move that may have cut in a region. That is the
conservative meaning `first_cut_move` has above, asked when it is wanted and not stored in a
cell. The walk goes to the nearer branch first and leaves out a branch or an entry whose
rounded box is certainly farther than the best answer so far. It changes no bit of the
answer: the lower end of every entry is raised to what its own box says, and ties are named
by a fixed rule. Nothing is pruned for good, so nothing has to be recorded at insertion: the
stock is still the starting shape minus one `Sweep` leaf for every cut. The limits of memory
and time are now around the float32 path of a cut, on the processor and on the GPU
(`process::make_float32_evaluator`, section 8). They are not in the service yet.

### 7.5 GPU bricks and local frames (P3)

Each leaf cell (brick) has an origin kept in float64 on the CPU. Before upload, everything the
brick needs is re-expressed relative to that origin in float64 and then rounded to FP32: primitive
parameters, and for a face set the surface frames, edge curves and vertex data of the faces on the
brick's list. Where a formula would subtract two large nearly equal numbers (for example a point's
distance from the axis of a large cylinder minus its radius), the item is uploaded in a rearranged
form whose large constant part was cancelled in float64. Each brick carries an error budget,
computed in float64 when the brick is built, which the GPU adds to every `error_bound` it returns.

The P3 pass criterion is that every GPU result lies within the stated bound of the CPU reference
result for the same point. What bound FP32 can hold on real parts is a P3 measurement, not a claim.

Built in step 4 for one solid (`brep/bricks.h`, `gpu/brick_engine.h`): measured on five public
parts, every stated bound is below 0.001 mm (`reports/STEP4.md`; `DECISIONS.md`, G1 to G9).

Across several bodies, from machine zero over fixture and stock to the tool, the transforms and
the precision rules are step #32 of the plan (`ROADMAP.md`; `DECISIONS.md`, U56). Not built.

## 8. Sweeps (Phase 2)

```cpp
namespace fg::sweep {

struct ToolProfile;      // closed 2D outline in (r, z) made of lines and arcs, revolved about z

class Motion {
 public:
  virtual RigidTransform pose(double t) const = 0;                         // t in [0, 1]
  virtual TransformRange pose_range(double t0, double t1) const = 0;       // encloses every pose
  virtual ~Motion() = default;
};

struct SweepSample { double value, error_bound, t_star; Vec3 witness; };

class SweepMethod {
 public:
  virtual SweepSample eval(const ToolProfile&, const Motion&, const Vec3& p,
                           double t_hint) const = 0;
  virtual eval::Range range(const ToolProfile&, const Motion&, const Box3&) const = 0;
  virtual DistanceClass distance_class() const = 0;
  virtual ~SweepMethod() = default;
};

}  // namespace fg::sweep
```

The block above is the design as first written, and it was not built in Phase 1. It is kept
because the leaf interface, the tape and the cache are shaped so that a sweep is one more leaf
kind.

**As built in Phase 2, milestone 1 (2026-12-11, `specs/PHASE_2_M1.md`, `DECISIONS.md`, G85 to
G90).** The interfaces differ from the block above in these places:

```cpp
namespace fg::sweep {

struct Stage { Interval radius, corner, bottom, top; SurfaceRole role; };  // one round stage
struct Profile { std::vector<Stage> stages; };       // the lowest first; the solid is their union
Interval stage_distance(const Stage&, const Interval& r, const Interval& z);  // closed form

struct Move { Vec3 from, to; };                      // the tip, the axis along +z of the frame
struct Least { Interval value; double at; };         // the least over one move, enclosed

class SweepMethod {                                  // per stage and per move
 public:
  virtual Least eval(const Stage&, const IVec3& q, const IVec3& m) const = 0;
  virtual Interval range(const Stage&, const IVec3& q, const IVec3& m) const = 0;
  virtual DistanceClass distance_class() const = 0;
};
const SweepMethod& linear_move_sweep();

class Swept;                                         // a tool along its moves, as a field

}  // namespace fg::sweep
```

- **The tool** is a stack of round stages and not an outline of lines and arcs. Every number is
  an interval, so a measured tool (#13) is the same structure with wider numbers, and every stage
  names its zone for the record. The distance to a stage is one closed form in `(r, z)`.
- **The method** answers for one stage and one straight move, with an enclosure that has both
  ends. A level move is a closed form. Any other is sampled, and chords through neighbouring
  samples bound the convex function from below. So the row `LinearMoveSweep` of the table below
  is built, with a stronger guarantee than a bracket width: the enclosure holds whatever the
  samples were.
- **`Motion` is not built.** A move is two places of the tip. A tilted setup is a frame
  (`process::Frames`). `Motion`, `pose_range` and the method for curved moves come with C3 and M4.
- **The swept field says what it is worth:** exact outside the swept solid, an upper bound of the
  signed distance inside, and both ends where a point of the surface was found near the answer.
- **A sweep is a leaf** (`LeafKind::Sweep`), and its record is `(swept cut, move, stage, cut)`.

**As built in Phase 2, milestone 2 (2026-12-11, `specs/C2.md`, `DECISIONS.md`, G95 to G106).**

- **A move that is not level** is no longer bounded by chords. A stage is convex, so the
  farthest point of it in a direction is a closed form (its support), and the planes that
  touch the swept stage bound the distance from below. The enclosure is far narrower than the
  chords gave (the numbers are in `reports/PHASE_2_M2.md`). The chords are kept as a second
  method (`chord_move_sweep`) and the two are tested against each other.
- **The index** is the tree of rounded boxes of section 7.4. The answer with the index and the
  answer with every entry asked are the same bits, and that is tested.
- **The float32 path** is one header (`sweep/kernel32.h`) that the processor and the GPU both
  compile. It mirrors the reference with float32 ranges that are rounded outward, so every
  answer is a range that holds the true distance. A point and the start of a move are held as
  two float32 numbers from a centre, so a large workpiece costs no precision. The lists it
  reads (stages, moves, nodes, entries) are made once from the reference (`sweep::Packed`).
  With a block given, the answer is the cut stock: the larger of the block and the swept solid
  turned inside out.
- **What the GPU may claim.** It certifies a side only from its own range: outside the swept
  solid where the lower end is above zero, inside the stock where the upper end is below zero.
  It has no witness, no gradient and no record of its own. Where its range holds zero the
  answer is bound-only and the reference decides.
- **Not on the float32 path:** a stock with more than one block or more than one swept cut,
  and lists too large for the memory of the GPU as a whole. Both are refused with a reason.

**Planned for C3 (the owner's word of 2026-12-11, `DECISIONS.md`, U60; `specs/C3.md`). Nothing
of this paragraph is built.** The index of the moves is built once for a program. A node is to
hold the latest move below it beside the earliest, and a walk is to take a limit `k`: an entry
of a later move is not asked, and a node whose earliest move is later is left out whole. That
is the state after move `k`, with no rebuild. By G97 the answer depends on the set of entries
asked and not on the tree, so its bits should be those of a stock built from the first `k`
moves: draft mark k of the spec is to show it. The boxes of the moves between two states bound what a picture has to do again. The
float32 kernel is to give the gradient in space from the stage and the move that win, in closed
form, which is first order and so within the rule that the GPU holds nothing of second order
(X4). Curvature on a cut surface is a query on the processor, leaf by leaf (#10).

The swept field at `p` is the smallest tool distance over the motion, computed by following `p`
backward in the tool's frame (the inverted trajectory, as in Sullivan 2012 and Wang 2025).

| Method | Plan item | How the minimum is found | Guarantee |
|---|---|---|---|
| `LinearMoveSweep` | C1 | A convex tool moved along a line gives a convex function of `t`. Bracketing shrinks an interval that must contain the minimum | The value error is at most the bracket width times the move length, reported in `error_bound` |
| `InvertedTrajectorySweep` | C3 (3-axis and 3+2), M4 (continuous 5-axis) | Branch-and-bound over `t` using `pose_range` and the tool's range function. A bounding sphere prunes far intervals (idea from Wang 2024). `t_hint` reuses the neighbouring answer (Sellán 2021) | Certified enclosure of the minimum, or bound-only if the budget runs out |
| `ImplicitSvsdf`, `SpacetimeContinuation`, `ConservativeDepthBuffer` | M4 | Alternatives behind the same interface | As each paper provides. None gives a certified bound |

A tool is a revolved profile. The distance to a surface of revolution is attained in the plane
through the point and the axis, so an exact 2D profile distance gives an exact 3D tool distance.

Hasegawa 2018, now read, profiles a sampled-field milling simulator: computing the swept tool's
distances takes most of the time and combining fields very little. That supports where this design
puts its effort.

## 9. Identity and provenance

For a face of today a `PatchId` names `(node, face, instance)`, held in the 64-bit record that the
end of this section describes:

- `node` is the `NodeId` of the primitive, imported solid or sweep that owns the surface at that
  point.
- `face` is the leaf's own face number. A box has six, a cylinder has a side and two caps, a tool
  has one per profile segment, and an imported solid has one per STEP face: the index of the face
  in the part's model, in the order of the file.
- `instance` is an index into the program's instance table. An entry holds whichever of these
  apply: the path of assembly occurrences from the root, the move index of a sweep, the copy index
  of a pattern.

Ids are assigned when a node is created and are never reused, so they survive parameter edits and
edits elsewhere in the graph. On the GPU the triple is a compact leaf index plus a face number, and
the CPU maps it back.

For an imported solid a face table is kept with the leaf: for each face the STEP entity id, the
name if the file gives one, the surface kind, and a geometric signature (surface parameters,
bounding box, neighbours). Picking returns the `PatchId`, and the table turns it into what a person
recognizes.

What this does **not** give yet:

- A stable name for a face **across re-imports**. When a customer edits the part in their CAD
  system and exports again, entity ids change. Matching old faces to new ones needs the names some
  systems write into the file, or the geometric signature. The table holds both. The matching
  itself is not planned before P6 shows what your files contain.
- A name for each separate region when one face is cut into several pieces by other features. That
  is the persistent-naming problem of history-based CAD (Farjana and Han 2018, still not
  retrieved). It is derived data and is left to M7. The core does not need to change for it,
  because the pieces are always subsets of one `(node, face, instance)`.

**Features, from step 2** (`specs/P2.md`, section 9; `DECISIONS.md`, U19). The feature layer is the
`Feature` record of `PRODUCT_ROADMAP.md`, section 4, built early, with datums beside it. A feature
names its faces by role, and a reference is stored as data (feature, role, origin, number) that
resolves to a `PatchId`, so it survives a feature being rebuilt from other nodes. A name that is
lost is reported and never replaced by the nearest face. The layer is records over the graph: it
adds no evaluation code. "Feature" means a design feature everywhere; the part of a patch that a
point lies on (face interior, edge or vertex) is an `ElementRef`.

*As built in step 2c* (`DECISIONS.md`, L1 to L15). The records are in `fg::graph`
(`graph/feature.h`): `Feature`, `FaceName` (role, number, and the node and face it comes from now),
`FaceRef`, `Datum`, and a catalogue of 27 kinds with a rule per role. They are stored in the shape
file. `owner_of` turns a `PatchId` into the feature and face name, and `resolve` turns a reference
into faces, by name only. What state a feature is in is worked out in a module of its own,
`fg::feature` (`feature/check.h`), which needs the compiled field: it samples the field on each
named face. Not built: recognising features in an import, datums taken from faces, names for the
pieces of a face that is cut in two, and the tree of features in the view page.

**The provenance record (step #1, built on 2026-12-10;** `specs/STEPS_1_TO_7.md`,
`reports/STEPS_1_TO_7.md`**).** `PatchId` is one whole number of 64 bits, the tuple
`(surface_role, op_id, parent_a, parent_b)`, defined once in `core/patch_id.h`:

| Field | Bits | Largest value | For a face of today |
|---|---|---|---|
| `surface_role` | 8 | 255 | `ImportedFace` (1) or `PrimitiveFace` (2) |
| `op_id` | 20 | 1,048,575 | `node` |
| `parent_a` | 18 | 262,143 | `face` |
| `parent_b` | 18 | 262,143 | `instance` |

It replaced the three members of 16 bytes described at the top of this section, and the accessors
`node()`, `face()` and `instance()` read the same three numbers. Roles are reserved for a named
face of a feature (3), swept cuts (16), the zones of a tool assembly (17 to 21: `CuttingFlute`,
`NonCenterCore`, `NeckRelief`, `Shank`, `HolderTaper`) and blends (32). None of the reserved roles
appears in an answer yet. `compile::patch_of` is the one place where a record is formed. On the GPU
the identity stays the compact pair `(solid, face)`, and the host turns it into the record. A shape
whose surfaces cannot all be named within the limits is refused when it is compiled
(`identity.limit`). In text and in JSON a record is 16 hexadecimal digits. The limits are the price
of 64 bits, and they are the owner's to weigh at GATE 1 (`DECISIONS.md`, U43). The user calls the
identity a `Face ID`. In the code and in this document it is the `PatchId`.

## 10. Queries

All queries take a **scene** (program, spatial index, evaluator) and return an enclosure or a
status with every number.

As built in step 2 (`include/fieldgeom/query/query.h`): `probe`, `closest_point`, `slice_points`
and `slice` exist, and they take the compiled `compile::Program`. The `Scene` of the sketch below
arrives with the spatial index in P3. `closest_point` gives a point only where the witness check
certifies it (`found`), because the search behind the rest is not built yet. `fg probe` and the
slices of `fg view` are clients of these, and a slice sample is bit for bit the probe at its point.

```cpp
namespace fg::query {

struct Enclosure { double lo, hi; };

struct Closest { Vec3 point; double distance, error_bound; eval::PatchId patch;
                 ElementRef element;                 // face interior, edge or vertex, with its index
                 eval::Status status; };
Closest closest_point(const Scene&, const Vec3& p, const ClosestOptions&);

struct Hit { bool hit; double t, error_bound; Vec3 point, normal; eval::PatchId patch; eval::Status status; };
Hit ray_cast(const Scene&, const Ray&, double t_max);                  // also the basis of picking
Hit sphere_cast(const Scene&, const Ray&, double radius, double t_max);

struct SliceRequest { Frame3 plane; double width, height; std::uint32_t nx, ny; };
void slice(const Scene&, const SliceRequest&, std::span<eval::Sample> out);   // cross-section views

void deviation(const Scene& reference, std::span<const Vec3> points,
               std::span<eval::Sample> out);         // e.g. STL vertices against the STEP-derived field

struct Clearance { Enclosure distance; eval::PatchId nearest; };
Clearance clearance(const Scene& moving, const Scene& fixed);    // lo > 0 means certainly no collision

struct Engagement { Enclosure volume_mm3; EngagementMap on_tool_surface; };
Engagement engagement(const Scene& stock, const sweep::ToolProfile&, const sweep::Motion&);

struct MassProperties { Enclosure volume; std::array<Enclosure, 3> centroid; std::array<Enclosure, 6> inertia; };
MassProperties mass_properties(const Scene&, double tolerance);

}  // namespace fg::query
```

| Query | Needs | Method | First used |
|---|---|---|---|
| Probe (value, bound, face at a point) | `eval` | direct | P2, P4 click-to-probe |
| Closest point | exact distance | witness check, then branch-and-bound | P2 |
| Ray cast, picking | lower bounds are enough to step safely; the hit itself is on the exact zero set | sphere tracing over the cache (Hart 1996) | P4 |
| Slice | `eval` on a grid | batch evaluation | P4 cross-sections |
| Deviation | exact distance at given points | certified tier; bound-only results are reported as such | P4, STEP against STL |
| Sphere cast, probe contact (CMM) | exact distance near convex edges | sphere cast, then the certified tier at the contact | Q5 |
| Collision, clearance | outside lower bounds only | branch-and-bound over boxes covering the moving body, using `range` | C3 |
| Thickness | inside distance | exact for stock and for imported solids | C3 |
| Engagement | volume enclosure and the engaged region of the tool surface | interval subdivision of space and of the tool surface (the surface map because force models consume it, Bank 2026) | C3 |
| Mass properties | volume and moment enclosures | interval subdivision: cells certainly inside are integrated exactly, boundary cells are split until the enclosure is narrower than the tolerance | M7 |

**As built in step #34 (requirements as code, `reports/STEP_34.md`).** Two pieces sit on top of
the queries and the checks:

- `core/verdict.h`: one form of answer to "does this hold?". A `Verdict` holds yes, no or
  cannot say, what it rests on (`everywhere`, or `at_points` with the number of points and
  their spacing), the value and its bound, the place, the record of the face there, and the
  reason in words. `at_least` and `at_most` give yes or no only where the bound clears the
  limit. It knows nothing of a design, so the flags of C3 use the same form.
- `api/requirements.h`: a requirements file (version 1, beside the shape file), its strict
  reader and its writer, and `judge`, which answers every requirement of a file on a scene.
  Each of the seven kinds is answered by a check that exists: `dfm::thin_walls`,
  `dfm::clearance`, `dfm::corners`, `dfm::reach`, `feature::check_one`, `feature::recognise`,
  and for the depth of a pocket the design's own faces with `query::ray_cast`. The points of
  the part are found once a call and shared by the kinds. `judge_versions` answers a batch of
  versions, each as the single call would. The bytes of the answer hold no time and no state
  number, so they are the same on every run and from every client.

## 11. Compute backends

```cpp
namespace fg {
class Backend {                       // CPU reference now, CUDA in P3
 public:
  virtual std::unique_ptr<eval::Evaluator> make_evaluator(const compile::Program&) = 0;
  virtual std::unique_ptr<cache::SpatialIndex> make_index(IndexKind) = 0;
  virtual BackendInfo info() const = 0;      // name, precision, device
  virtual ~Backend() = default;
};
}
```

- The CPU reference backend is the definition of correct. It is float64, interval-based and
  deterministic at any thread count (reductions use index-ordered tie-breaks and a fixed summation
  order).
- The CUDA backend must return results within the stated bound of the reference's. The same test
  suites run against both backends through this interface.
- No file outside `fg::gpu` includes a CUDA header. The build works with no toolkit installed.
- Since Phase 2, milestone 2, a cut has a second GPU engine beside the bricks
  (`gpu::SweepEngine`). It does not go through `Backend` yet: it takes the float32 lists of a
  cut and a list of queries, and it is reached through `process::make_float32_evaluator`, so
  the limits of step #33 (`eval::evaluate_within`) tile the queries and catch its faults. The
  processor runs the same kernel from the same header, with ranges one step wider, so the two
  agree as ranges and not bit for bit.
- Because everything above this interface is backend-neutral, a different GPU technology is one
  more backend and not a redesign. That matters for the open question of where the GPU runs
  (section 13.5).

## 12. Engine API, jobs, commands and the project model

This section is what "product-ready from day one" means in code. It is introduced in P1 and P2 in
its smallest useful form, so that the command-line tool and the tests are already clients of it,
and grows as each phase needs.

### 12.1 The facade

```cpp
namespace fg::api {

struct ApiVersion { std::uint16_t major, minor, patch; };   // a major change may break clients

class Engine {                       // owns the backend, the job system and the plugin registry
 public:
  static std::unique_ptr<Engine> create(const EngineConfig&);   // threads, backend, memory limit, seed
  ApiVersion version() const;
  BackendInfo backend() const;
  std::unique_ptr<Project> new_project();
  std::unique_ptr<Project> open_project(ByteSource&);
  ImporterRegistry& importers();
  ExporterRegistry& exporters();
};

class Project {                      // one document: a history of immutable revisions
 public:
  RevisionId head() const;
  const project::State& state(RevisionId) const;     // a snapshot that never changes
  CommandResult apply(const Command&);                // the only way to change a project
  bool undo();
  bool redo();
  std::span<const HistoryEntry> history() const;
  std::unique_ptr<Job> start(const JobRequest&);      // import, build cache, slice, mesh, report ...
  void save(ByteSink&, RevisionId) const;             // deterministic bytes
};

}  // namespace fg::api
```

- **No global state.** Two `Engine` objects in one process do not know about each other. The seed
  for anything random is in `EngineConfig`.
- **One facade, three faces.** The C++ API is this facade. The Python module wraps it. The service
  exposes it over HTTP. A feature that exists in one exists in all three, because there is one
  implementation.
- **Versioned.** The facade, the service protocol and the file format each carry a version number.
  A client states the version it was built for and is refused clearly when it is too old or too
  new.

### 12.2 Jobs

Anything that can take longer than a frame runs as a job: importing a file, building a cache,
extracting a mesh, a large batch of probes.

```cpp
enum class JobState : std::uint8_t { Queued, Running, Succeeded, Failed, Cancelled };

struct JobProgress { JobState state; std::string stage; double fraction; };   // fraction < 0: unknown

class Job {
 public:
  JobId id() const;
  JobProgress progress() const;      // cheap, callable at any time from any thread
  void cancel();                     // cooperative
  JobResult wait();                  // output handles, diagnostics, or the failure
};

class JobContext {                   // what the running code sees. It lives in core, so kernels and
 public:                             // importers report progress without depending on the facade
  void report(std::string_view stage, double fraction);
  bool cancelled() const;            // checked between chunks of work
};
```

- **The engine never blocks its caller.** `start` returns at once. Progress is polled or pushed.
- **Cancellation is cooperative and clean.** Workers check between chunks. A cancelled job
  publishes nothing: outputs appear only when a job succeeds, all at once.
- **Results do not depend on scheduling.** The output of a job is a function of its inputs, its
  parameters, the engine version and the backend's precision class. It does not depend on the
  number of threads or on what else is running.
- **Outputs are stored by content hash** (meshes, slices, reports). A repeated request is answered
  from the store, and a large output can be fetched in pieces.

As built in step 2 (interface 0.2.0, `include/fieldgeom/api/engine.h`; step 3 made it 0.3.0 with
`Engine::surface` and its `SurfaceJob`, the drawn surface): there is no `Project` yet.
`Engine::load` and `load_file` start a `LoadJob` (read the file, then build the scene),
`Engine::evaluate` starts an `EvalJob` over a batch of points, and `ImportJob` reads without
building a field. Each job class gives its own typed result (`result()`, `scene()`, `samples()`)
only after it succeeded; `wait()` returns the final state and `failure()` the reason in words. A
batch is evaluated in pieces by `EngineConfig::threads` workers, cancelled between pieces, and the
samples are the same bits for any number of threads (tested with 1, 2, 4 and 5).

Since step 5 (interface 0.4.0) an engine made with `EngineConfig::gpu` answers on the GPU where the
caller allows an error (`EvalOptions::within_mm` above 0) and the field is solids in their places.
Everything else, and every point the GPU leaves open, goes to the reference. `EvalJob::gpu()` and
`SurfaceJob::gpu()` return a `GpuUse`: whether the GPU was used, why not, and how many points it
left to the reference, counted by reason (`GpuUse::left_by`). The bricks of every open scene share
one budget on the GPU (`EngineConfig::gpu_memory`, learnt at the start when not given): a scene
takes what is left less a quarter of the whole, what does not fit goes in parts of space or to the
reference, which then says how much it would need, and `Engine::forget` gives a scene's share back
(decision G52). Simulations of a tool (`brep::score`, `gpu::score`) are not behind this
facade yet (`OPEN_QUESTIONS.md`, B15).

### 12.3 Commands, revisions, undo and redo

```cpp
struct Command { std::string type; std::uint32_t version; Json args; };
// examples: "project.import", "graph.set_param", "graph.add_node", "part.rename", "setup.set_wcs"
```

- **Every change is a command.** The UI, a Python script and the service all send the same
  commands. Nothing reaches into the model directly.
- **A command produces a new revision.** The project state is an immutable value, like the `Graph`
  inside it. A revision shares everything it did not change with the one before it.
- **Undo is moving the head back one revision. Redo is moving it forward.** There are no inverse
  operations to write and get wrong. Applying a new command after an undo starts a new branch.
- **The history is a list of commands with their revisions.** It is also a replayable script and a
  journal for recovery after a crash.
- **Derived data follows by itself.** Caches and meshes are keyed by the content of what they were
  built from, so after an undo the old cache is found again if it is still stored, and after an
  edit only the changed region is rebuilt (section 5).
- **Several steps can form one history entry** (an import creates many nodes).

Open CASCADE's application framework and FreeCAD, read as public documentation only, use
transactions with recorded changes for undo and a dependency graph for recomputation. Immutable
revisions give the same behaviour with less to get wrong, and the field graph already is the
dependency graph.

*As built in step 2c* (`graph/history.h`; `DECISIONS.md`, L8 to L10). Eleven commands exist as
typed values, under the names their JSON form will have: `graph.set_param`, `graph.add_node`,
`graph.set_node`, `graph.suppress`, `graph.remove_node`, `graph.set_root`, `feature.declare`,
`feature.set`, `feature.remove`, `datum.add` and `datum.remove`. Several applied together are one
history entry and are all applied or none. `History` holds whole shapes, so a revision does not
yet share what it did not change with the one before, and an edit after an undo drops what was
undone instead of starting a branch. The command record with `type`, `version` and JSON `args`
comes with the service (P4).

### 12.4 Project model

Designed now, implemented only as far as each phase needs. Phase 1 implements the first block.

```
Project        id, name, schema version, units (mm), history
  Part         id, name, body (NodeId: the root of its field graph), import record, face table
  Assembly     id, name, occurrences: [ id, name, target (part or assembly), transform ]
  Resources    immutable blobs by content hash: imported B-rep data, the original file, profiles
  Graph        every field node and named parameter
  ---------------------------------------------------------------- Phase 2 and later
  Stock        id, base shape (NodeId), material name
  Setup        id, part or assembly, stock, work coordinate system (a frame), fixture (NodeId), machine
  Tool         id, cutting profile (Profile2D), holder profile, flutes, default feeds and speeds
  Operation    id, setup, tool, strategy and its parameters, target faces (sets of PatchId)
  Toolpath     id, operation, moves in the controller-neutral format, the revision it was made from
  Post         id, target controller, options
```

- A project is saved as a small text file (the model, in canonical JSON) plus its resources, each
  in a file named by its hash. The text file can be read, compared and versioned. The original CAD
  file is kept as a resource, so a part can be re-imported by a newer reader.
- Toolpaths record the revision they were generated from. A toolpath whose inputs have changed
  since is known to be stale without recomputing anything.
- The later blocks are sketched in `docs/PRODUCT_ROADMAP.md`. Nothing of them is built before its
  phase.

### 12.5 Importers, exporters and diagnostics

```cpp
class Importer {
 public:
  virtual ImporterInfo info() const = 0;                       // name, file extensions, version
  virtual Probe probe(ByteSource&) const = 0;                  // cheap: is it mine, which schema, how big
  virtual ImportResult import(ByteSource&, const ImportOptions&, JobContext&) const = 0;
  virtual ~Importer() = default;
};

struct Diagnostic {
  Severity severity;                 // info, warning, error
  std::string code;                  // stable, e.g. "step.unsupported_surface"
  brep::SourceRef where;             // entity id and type in the file
  std::string message;               // plain language
  std::string effect;                // what it does to results, e.g. "face treated as bound-only"
};

struct ImportResult {
  std::vector<brep::Model> parts;
  AssemblyTree assembly;             // occurrences and transforms
  Units units;                       // as found in the file, converted to mm
  double stated_tolerance, measured_tolerance;
  std::vector<Diagnostic> diagnostics;
  EntityCensus census;               // how many of each entity type the file contains
};
```

- STEP is the first importer (P1). STL is the second (P4, for cross-checking): a triangle mesh is
  a face set whose faces are all planar, so it uses the same leaf.
- **Never fail silently** is enforced by construction. An importer has no way to skip an entity
  without either producing data for it or adding a `Diagnostic`. The census counts every entity
  type seen, so "what is in my files and what is unsupported" (P6) is a report, not an
  investigation.
- Exporters mirror this interface: meshes first (P4 uses one internally to send geometry to the
  browser), drawings and others in Phase 4. Among the others, since the user's word of 2026-12-10
  (`DECISIONS.md`, U39): a STEP exporter for faces of exact analytic form (step #22, planned, not
  built). A post-processor is not an exporter. It has its own
  interface (section 14).

### 12.6 Service interface

**As built in P4** (`apps/service/service.h` lists every request): models, jobs, probes and clicks as
planned. Different from the plan below: uploads stay in memory and are never written to disk, progress
is asked for (`GET /api/v1/state`) instead of streamed, and meshes, cuts and maps travel in one small
container of plain arrays (`apps/service/pack.h`) instead of glTF. The service listens on 127.0.0.1
only, makes a new key at each start, and refuses a request without the key, from another origin or
under another host name. Projects, commands and undo come with the phases that need them.
Since step #34, `POST /api/v1/models/ID/require` takes a requirements file as the body's object
and the other bodies as ids of loaded models. It answers with the engine's own bytes, the state
of the document around them, and one version a call.

The service is a thin process around one `Engine`. Its protocol is versioned (`/api/v1/...`) and
described by a schema file in the repository, from which client code is checked.

| Need | Mechanism |
|---|---|
| Open, save, list projects; send a command; undo, redo | HTTP request with a JSON body, JSON answer with the new revision and diagnostics |
| Upload a CAD file | HTTP upload streamed to disk in chunks, never held in memory whole |
| Start, poll, cancel a job | HTTP: start returns a job id, cancel is a request on that id |
| Job progress, "the project changed" | one event stream per client (server-sent events) |
| Small queries (probe a point, pick along a ray) | HTTP request with a JSON body: batch of points or rays in, samples out |
| Large results (meshes, slices, heat maps) | binary download by content hash, fetchable in ranges, cacheable by the browser |

Meshes travel as binary glTF with one extra per-vertex attribute holding the patch id, so the
browser can colour and highlight by face without asking again. Slices travel as raw arrays with a
small JSON header.

## 13. The web application

### 13.1 Proposed stack and licences

In use since P4, with the changes in `DECISIONS.md` (T11): esbuild instead of Vite and Vitest, no
nlohmann/json.

Every licence below was read from the project's repository through the GitHub API on 2026-12-03,
unless marked otherwise.

| Dependency | Role | Licence | Reaches customers |
|---|---|---|---|
| cpp-httplib | HTTP server inside `fg_service` | MIT | yes, compiled in |
| nlohmann/json | JSON for the protocol and the project file | MIT | yes, compiled in |
| TypeScript | language of the browser UI | Apache-2.0 | no, build tool |
| Vite | builds and bundles the UI | MIT | no, build tool |
| React | UI components (tree, panels, lists) | MIT | yes |
| three.js | 3D rendering in the browser (WebGL 2 now, its WebGPU renderer later) | MIT | yes |
| meshoptimizer (optional) | compressing meshes for transfer | MIT | yes, if used |
| Vitest | UI unit tests | MIT | no |
| Playwright (optional) | end-to-end tests in a real browser | Apache-2.0 | no |
| Node.js with npm | runs the build tools | not checked yet | no, build tool. Needs your approval to install, asked at P4 |

Already decided for the engine: GoogleTest (BSD-3-Clause, tests only), nanobind (BSD-3-Clause),
pytest (MIT), NumPy (BSD-style licence text; GitHub does not classify the file because it also
lists bundled components).

**No proposed dependency is copyleft.** Two cautions:

- npm packages bring dependencies of their own. P4 starts by producing a licence report of the
  whole tree. Any copyleft or unidentified licence in it stops that adoption until you decide.
- Considered and set aside: Mongoose, an embedded web server, is licensed under GPL version 2 or a
  commercial licence, so it is excluded. Alternatives that remain open: Boost.Beast (BSL-1.0),
  uWebSockets (Apache-2.0), Drogon (MIT) and Crow (BSD-3-Clause) for the server; Babylon.js
  (Apache-2.0) for rendering; Svelte (MIT) for components; FastAPI (MIT) if the service were
  written in Python.

Why these:

- **A C++ service, not a Python one.** The engine and its facade are C++. A small C++ server keeps
  the application to one executable that also serves the UI's files, with no Python runtime to
  install at a customer. cpp-httplib is a single header with blocking sockets and a thread pool,
  which is enough for one user on one machine. Its README documents streamed request bodies and
  chunked responses and links a server-sent-events example. P4 begins by confirming it on the
  three things the protocol needs (streamed uploads, ranged downloads, the event stream). If it
  falls short, or when many users share one server, the transport is replaced behind the same
  protocol. The alternative, a Python service on the nanobind bindings, is faster to write and
  heavier to ship. Changing later costs a rewrite of a thin layer, not of the protocol.
- **Server-sent events, not WebSockets.** Progress flows one way, from server to browser. Commands
  and cancellation are ordinary requests. One fewer protocol to secure and to proxy.
- **three.js** is the most widely used rendering library for CAD-like viewers and stays out of the
  way. **React** is proposed because the Phase 4 product has a great deal of interface state
  (feature tree, operation list, tool library, property panels) and the largest pool of people
  who know it.

### 13.2 Rendering, picking and what the browser computes

The browser draws. It does not compute geometry.

- **Orbit view.** The engine extracts meshes from the field (on the GPU from P3) and sends them.
  Each triangle carries its patch id, so colouring by face, highlighting a picked face and hiding a
  part are done in the shader.
- **Picking and probing.** A click becomes a ray. The engine casts it against the field itself,
  not against the mesh, and returns the point, the distance, the error bound and the patch id.
  What the user reads off is therefore the engine's certified answer, at any zoom.
- **Cross-sections.** The engine evaluates the field on a grid in the section plane and sends
  value, error bound and patch id per sample. The browser maps them to colours.
- **Error-bound heat map and deviation map.** The same samples, coloured by `error_bound`, or by
  the deviation of an uploaded STL from the STEP-derived field.

**Planned (steps #8, #9 and #12, not built).** Three ways to form the surface are measured side by
side on identical parts, turns of the camera, edits and tolerances, and all three are kept for
that (`DECISIONS.md`, U41): today's triangle surface, drawn from the field and checked against it
(built and measured), direct evaluation of the field for each view (Plan A), and a cache of surface
witnesses in object space that the page turns and cuts by itself, with the service refilling only
where an edit or a newly exposed view changed something (Plan B). The rule at the top of this section
stays: the engine evaluates the field, and the page does not become a second evaluator
(`DECISIONS.md`, V1). Warping depth images in 2D is ruled out (section 17, X1). The deviation map
is to keep certified values apart from lower bounds and to report scan coverage per face (#9).
Export meshes get sharp edges from `Face ID`s (#12).

### 13.3 Large models

- One mesh per part, drawn once per occurrence with its transform. A thousand identical bolts cost
  one mesh.
- Meshes are extracted to a tolerance, coarse first and refined in the background as jobs, so a
  large assembly is on screen early.
- Binary transfer, optional compression, downloads by content hash so the browser's own cache
  works across sessions.
- Uploads are streamed to disk in chunks. The HTTP library's default limit on the size of a
  request is raised deliberately, for uploads.

How large a model the browser and this GPU hold comfortably is not known. P6 measures it on your
assemblies.

### 13.4 Where customer CAD files are stored and who can see them

In Phase 1 the service runs on the user's own machine:

- An uploaded file goes from the browser to the local service and into a project folder on the
  local disk. Nothing leaves the machine. The service makes no outgoing connections and sends no
  usage data.
- The service listens on the loopback address only, and requires a random token created at start,
  so another program or web page on the same machine cannot read projects through it.

For the other ways of running it, the answer depends on the option chosen in section 13.5, and the
table there states it for each. The design constraint is the same in all of them: storage sits
behind one interface (a local folder now, an object store later), every request carries who is
asking and for which customer, and those two facts are checked in one place.

### 13.5 Where the GPU runs for customers (not decided)

The engine does not depend on this choice. The service protocol is the same in every option, and
the GPU sits behind the backend interface.

| Option | What the customer needs | Where their CAD files are | Cost, in outline | Main drawback |
|---|---|---|---|---|
| A. On the customer's workstation: the service and the browser UI on the same machine | a supported NVIDIA card and an installer | they never leave the machine | no running cost for us. The customer buys the GPU. We support many hardware and driver combinations | NVIDIA only until another backend exists |
| B. Hosted: our servers with GPUs, the customer uses only a browser | nothing but a browser | uploaded to us, stored per customer, visible to their users and, technically, to whoever operates the servers | we pay for GPU time. Indicative on-demand prices, from third-party trackers of AWS's list in late 2026 and not from AWS itself (links in `OPEN_QUESTIONS.md`): about $0.53 per hour for an instance with one T4 card, about $0.80 with one L4, about $1.01 with one A10G | many machining customers work under confidentiality terms that restrict uploading drawings and models. Needs a security programme and contracts |
| C. On the customer's own server: one GPU machine serving several seats on their network | a server with a GPU, installed with our help | on their network, never with us | the customer buys the server. We carry installation and support effort | slower to sell and to update than B |
| D. In the browser itself, using the browser's GPU interface (WebGPU) | a recent browser | they never leave the machine | no running cost and no installer | a second GPU backend to build and verify. That interface offers single precision only and no control of rounding, so certified bounds need wider margins. Memory limits are tighter |

What is not known: how many customers one hosted GPU can serve, because no job has been timed yet.
P3 and P4 produce the measurements that turn the hourly prices into a cost per customer.

A, B and C run the same software. D is a different backend. My suggestion is to keep all four
possible, build nothing specific to any of them in Phase 1, and decide after GATE 1 with the
measurements in hand. The question is in `docs/OPEN_QUESTIONS.md` with what your answer changes.

## 14. Product readiness (CAD and CAM)

How each part of the Phase 4 product fits the core above without redesign. Interfaces only. Nothing
here is built before its phase. The breakdown of Phase 4 and the hooks each earlier phase must
leave are in `docs/PRODUCT_ROADMAP.md`.

**Project model.** Section 12.4. Parts, assemblies, stock, setups, tools, operations, toolpaths and
posts are records that refer to field nodes by id and to faces by `PatchId`. The field graph is the
single geometric model under all of them.

**Parametric editing.** Numeric arguments are literals or named parameters. An edit is a command
that produces a new `Graph` value. Recompiling and comparing leaves by id gives the region to
rebuild (section 5), so re-evaluation after a parameter change costs in proportion to what changed.
Feature history is an ordered view over the same nodes: `suppressed` and stable ids are already
there (the brief decides both views, API first, history in M7).

**Undo and redo.** Section 12.3. A consequence of immutable revisions, not a separate mechanism.

**Serialization.** One canonical JSON document: a schema version, the parameter table, and the
nodes sorted by id, each with its kind, inputs, arguments, resources and name. Numbers are written
in the shortest form that reads back to the same float64. The same project always produces the
same bytes, so files can be compared as text and `diff` can report added, removed and changed nodes
by id. Imported data is referenced by hash and stored beside it.

*As built in step 2b* (`graph/shape.h`, `DECISIONS.md` H1 to H10): the document is the shape file,
`"schema_version": 1` since step #5 (the earlier spelling `"fieldgeom_shape"` is still read),
with the root node and the units beside the tables. Version 1 is frozen: its schema is
`specs/shape_v1.schema.json` and its promise is in `specs/SHAPE_FORMAT.md` (U44). `graph::to_json` writes
it and `graph::from_json` reads it strictly. `Engine::load` accepts it beside STEP and tells it by
its content, so `fg probe` and `fg view` take either. Not built yet: `diff`, and the store for
imported data (a file that names an imported solid loads without a field and says so).

**Persistent identity and picking.** Every evaluation result carries a `PatchId` (section 9). Mesh
triangles, slices, mass-property contributions, deviation reports, probe points and toolpath
targets inherit it. Picking is a ray cast that returns it. Design-side names are node names plus
face numbers. Manufacturing provenance is the sweep node plus the move index. Both are the same
mechanism.

**Mass properties.** `query::mass_properties` uses only `range`, which every leaf must provide
anyway for culling. Results are enclosures, so the error bound is the half-width. Closed forms for
sphere, box and torus give the pass criteria in M7. Saye 2015, retrieved on 2026-12-04 and not read
yet, is the candidate for faster convergence.

**Mesh extraction.** Dual contouring (Ju 2002) over the cache's boundary cells. The inputs it needs
are surface crossings on cell edges and normals there, which `eval` returns with bounds. Because
each crossing carries a `PatchId`, sharp edges are found exactly as changes of patch across a cell
and feature vertices can be placed on the intersection of the named faces. The mesh error bound is
checked with the certified distance tier and not with the raw field value. Every triangle carries
its patch id into display and STL groups. P4 needs a first version for the viewer. M7 completes it.

**Sketch profiles, blends, shell, patterns.** A 2D profile is a field in two dimensions built from
the same node kinds. Extruding or revolving an exact 2D distance gives an exact 3D distance. Each
blend, shell and pattern is a node kind whose distance class is known in advance (section 3.2).
Where a feature needs a true distance from a composite that only has a bound, the `Redistance` node
supplies it.

**Toolpath format (controller-neutral).** A list of moves in the setup's work coordinate system, in
millimetres:

```
Move   kind: rapid | linear | arc | helix
       end point of the tool tip, and for 5-axis the tool axis as a unit vector
       arc: centre and plane (arcs stay arcs, they are not chopped into lines)
       feed, spindle, coolant, tool id, operation id
       index: its position in the program, which is the `instance` in PatchId
```

The tool axis is a direction, not a pair of machine angles, so a toolpath is independent of the
machine. The move index is what links a point on the machined surface to the move that cut it (C3)
and, later, to a line of G-code.

**Post-processors.** One per target controller, behind one interface:

```cpp
class PostProcessor {
 public:
  virtual PostInfo info() const = 0;                 // controller, supported axes and cycles
  virtual PostResult emit(const Toolpath&, const MachineModel&, const PostOptions&) const = 0;
};
struct PostResult { std::string program; std::vector<LineMap> move_to_lines; std::vector<Diagnostic> diagnostics; };
```

A G-code reader is the inverse (`parse(text, machine)` gives a toolpath and diagnostics). C3 builds
a small one for G0 to G3. Simulating emitted G-code is reading the post's own output back and
sweeping it, so the post and the reader check each other. The first target in Q3 is Mazak ISO on a
VARIAXIS 630-5X with an M640M control.

**Machine models.** An ordered chain of linear and rotary axes with limits, split into the tool
side and the table side, with a solid attached to each link:

```cpp
class MachineModel {
 public:
  virtual std::span<const Axis> axes() const = 0;
  virtual RigidTransform tool_pose(std::span<const double> axis_values) const = 0;     // forward
  virtual std::vector<AxisSolution> solve(const RigidTransform& tool_pose) const = 0;  // inverse
  virtual std::span<const MachineLink> links() const = 0;   // each with a field node for collision
};
```

The solids are fields, so machine, fixture and holder collision is `query::clearance`, which needs
only outside lower bounds and is certified when it reports a positive clearance.

**Drawing generation.** A view is a projection of the model: visible edges are where the patch id
changes or where the surface turns away from the viewer, both of which the field and the mesh with
identity give. A section is the field restricted to a plane, which is a 2D field of the same kind
as a sketch profile. A dimension is attached to faces and edges by `PatchId`, so it follows the
model through edits. Output formats (DXF, PDF) are exporters. Nothing in the kernel is specific to
drawings.

**Inspection (CMM).** Probe contact is a sphere cast followed by the certified distance at the
contact. A deviation report is the certified distance from measured points to the design, grouped
by face through `PatchId`.

## 15. What the reading changed, and what each source contributed

Changes from the second reading pass:

| Source | Change |
|---|---|
| Bærentzen and Aanæs 2005 | The sign of an imported solid comes from the nearest face, edge or vertex (section 4.4) |
| Spainhour 2026, Spainhour and Weiss 2025, Jacobson 2013 | Winding numbers are the check and the replacement fallback, not the primary sign. Their reported loading failures on public CAD files are why the reader validates every loop and reports instead of guessing |
| Bao 2025 | The in-trim test works on the surface with tolerance near the boundary. Extended here into an error-bound term (section 4.3) |
| Barbier 2025 | Confirms value-preserving pruning. The GPU may form ranges from centre values. Far-field constants only classify (sections 6.3, 7.2) |
| Hart 1996 | Uniform scale added to the class table. The cone kernel must treat the apex region to claim EXACT |
| Pujol and Chica 2023 | Per-cell face lists as in section 4.7, with a tighter optional test |
| Snyder 1992, second pass | The plan for certified closest points on B-spline faces (section 4.10) |
| Shapiro 2007, second pass | Converting a B-rep to a Boolean expression was considered and not taken: it needs extra separating surfaces and loses exact distance |
| Hasegawa 2018 | The brief's profile figures are confirmed. Effort belongs in swept-distance evaluation (section 8) |

What each source is used for:

| Source | Used for |
|---|---|
| Sullivan 2012 | per-cell reference lists, count-based subdivision, inverted trajectory, the C1 test |
| Keeter 2020 | interval pruning rule, per-region tapes, wide shallow hierarchy on the GPU |
| Pei 2026 | the idea of a per-query certificate with an honest "unknown" |
| Snyder 1992 | range functions as the universal interface, branch-and-bound queries |
| Bálint 2019, Hart 1996 | the offset rule; the classical rules for distance bounds |
| Galin 2020, Barbier 2025 | rate-of-change bounds as a second range enclosure |
| Bærentzen 2005, Bao 2025, Pujol 2023 | the face-set leaf: sign, in-trim test, per-cell face lists |
| Wang 2024, Sellán 2021, von Dziegielewski 2010 | M4 alternatives and two ideas reused in our own sweep |
| Schnös 2021, Kurfess 2018, Miers 2021, Hasegawa 2018 | what the voxel and sampled-field baselines are and how their accuracy is stated |
| Sifakis 2026 | NanoVDB as a dynamic GPU index |
| Bank 2026 | engagement as a region on the tool surface |
| Ju 2002, Kobbelt 2001 | mesh extraction |
| Shapiro 2007 | R-function blends for M7 |

Sources for work that is planned and not built (Duff 1992, Knoll 2009, Roth 1982, Sharp and
Jacobson 2022, Müller 2022, Huang 2024, Fayolle and Maltsev 2025, Courter and Gradient Control
Laboratories) are in [REFERENCES.md](REFERENCES.md), with what is adopted from each and where
fieldgeom differs. Most of them have not been read by us yet, and that page says which.

## 16. Deliberately left open

Listed in `docs/OPEN_QUESTIONS.md`: where the GPU runs for customers, which CAD systems your files
come from, whether B-spline edge curves should be handled before P5, the tolerance policy for
coincident surfaces, the definition of "equal accuracy" for gate G1, the choice between NanoVDB and
a hash grid, matching faces across re-imports, and naming of split faces.

## 17. Findings and deliberate non-goals (2026-12-10)

Given by the user with the 22 steps added to the plan on 2026-12-10 ([ROADMAP.md](ROADMAP.md);
[DECISIONS.md](DECISIONS.md), U34). They are written down so that later work does not bring back a
known way to fail. The full reasons are in [DECISIONS.md](DECISIONS.md), rows X1 to X9: X9 is the
owner's word of 2026-12-11 (U60). As
everywhere in this document, no figure here was measured by us: each is arithmetic or an estimate,
and says which.

**Three findings.**

1. **The live view (section 13.2): no warping of depth images, no stream of whole frames (X1).**
   Rendering frames in the engine and warping them in the page to new views would move colour,
   float32 depth and a face id for every pixel: 1.0 to 1.5 GB a second at 1080p and 60 frames a
   second, by arithmetic (8 to 12 bytes for each of 2,073,600 pixels, 60 times a second). A warped
   image also has nothing to show where a surface comes into view, and stretches there, which is
   worst on the rim of a bore. Surface witnesses in object space (Plan B) and direct evaluation of
   the field (Plan A) keep outlines sharp. Step #8 measures the two beside today's triangle
   surface, which is kept (U41).
2. **Tools (section 8): a fluted 3D tool model is never subtracted from the stock of a spinning
   tool (X2).** A spinning tool removes its solid of revolution, which is why section 8 takes a
   tool as a revolved profile. A vendor's fluted model would leave helical ridges that no cut
   leaves, and would spend the GPU on faces that never cut. The planned tool twin spins the
   vendor's model into envelopes in `(r, z)`, one for what cuts and one for what does not, and
   joins them with a presetter's measurement (step #13). The raw 3D solid is kept only for
   tools that do not spin (#17).
3. **Rays (sections 6.3 and 10): a step is safe only by a bound over the whole step (X3).** Where
   a field underestimates the distance, marching slows down and cannot overshoot. Where its rate
   of change is above 1, it overshoots, and the gradient at one point does not bound what lies
   ahead. So a step is certified by a range over the segment. This is the same rule as for
   culling (section 7.2): nothing is decided by a sample. `query::ray_cast` already steps by what
   the field certifies as free.

**Left out on purpose.**

| # | Not done | Done in its place |
|---|---|---|
| X4 | Hessians carried through the whole tree on the GPU | curvature in closed form on the winning analytic leaf, a jet only at a hit point, creases where the `PatchId` changes (step #10) |
| X5 | third derivatives of the field in space | the change of `PatchId` already says exactly where a feature ends |
| X6 | counting holes by integrating Gaussian curvature over smooth faces | topology read from the faces, edges and corners of the model, as the checks at import already do, and interval gradients for proofs (#18) |
| X7 | integrals over voxels with a smoothed step | an octree pruned by intervals with the divergence theorem (#16), and integrals over `f = 0` for sensitivities (#21) |
| X8 | a neural network in place of the field | exact leaves with certified bounds and identity |
| X9 | second derivatives by a size of a design or by a number of a toolpath | first derivatives by parameter (#21), and an optimiser that works from them: Gauss-Newton, L-BFGS. Curvature in space stays leaf by leaf (#10) |
