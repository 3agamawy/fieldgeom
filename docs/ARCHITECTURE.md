# Architecture

**Status: proposal, awaiting approval.** No M1 code is written until this document and
`docs/specs/M1.md` are approved.

**Sign convention: NEGATIVE inside (union = min). Units: millimetres.** This line appears at the top
of every API file.

Where a statement below comes from a paper, the paper is named and its entry is in
`docs/refs/READING_LIST.md`. Where a statement is my own derivation it says so, and it is not relied
on until the tests named next to it pass. No performance or accuracy number in this document has
been measured. Numbers given as targets are marked as targets.

## 1. The design in one page

A design, a tool, a swept move and a piece of stock are all the same kind of object: a **field**, a
function `f(p)` whose value is negative inside the solid and zero on its surface. Fields are built
as a **graph** of primitives and operations. The graph is the model. Everything else is derived from
it and can be thrown away and rebuilt.

```
graph  ──compile──▶  program  ──▶  evaluator (CPU float64 reference, later CUDA)
(the model)          (flat tape)        │
                                        ├── spatial cache (which primitives matter where)
                                        └── queries (closest point, casts, engagement, mass, mesh)
```

The positions that need your approval, each explained in the section named:

1. **Distance quality is tracked per side.** Each node declares, separately for outside and inside,
   whether its value is the EXACT distance, a LOWER BOUND on it, or UNKNOWN. The single class the
   brief asks for is the weaker of the two. Per-side tracking is what shows that the material side
   of the stock is exact while the air side near cusps is only a bound (section 3).
2. **A result is upgraded from "bound-only" to "certified" by a witness check**, and only then.
   The check needs no smoothness assumption and no sampling (section 5.2).
3. **The tape is made of primitives, not arithmetic.** One instruction evaluates one whole
   primitive. Identity, closest points, tight ranges and distance classes all belong to primitives,
   so they stay attached (section 4).
4. **Culling is value-preserving.** A primitive is dropped from a region only when interval
   bounds prove it can never be the winner there, so results with and without the cache are
   bit-identical. That is the M2 pass criterion by construction (section 6.2).
5. **The CPU reference evaluates enclosures.** Every value is computed with outward-rounded
   interval arithmetic, so the error bound it reports is rigorous and not an estimate
   (section 5.4).
6. **Identity is a triple** (node, face of that node, instance) built from ids that are assigned
   once and never reused (section 8).
7. **Three things sit behind interfaces from the start**: the spatial structure, the sweep method
   and the compute backend (sections 6, 7, 10).

## 2. Modules

| Module | Namespace | Contents | Depends on |
|---|---|---|---|
| core | `fg` | vectors, boxes, rigid transforms, `Interval`, ids, status enums, seeded RNG | nothing |
| graph | `fg::graph` | nodes, parameters, editing, validation, distance-class inference, serialization, diff | core |
| prim | `fg::prim` | one kernel per primitive: value, range, gradient, closest point | core |
| sweep | `fg::sweep` | tool profile, motion, sweep methods | core, prim |
| compile | `fg::compile` | lowering a graph to a program (tape), pruned sub-programs | graph, prim, sweep |
| eval | `fg::eval` | evaluator interface, CPU reference backend, certificates | compile |
| cache | `fg::cache` | spatial index interface and implementations, stock update | eval |
| query | `fg::query` | closest point, casts, clearance, engagement, mass properties, deviation | cache |
| mesh (M7) | `fg::mesh` | feature-preserving extraction | query |
| gpu (M3) | `fg::gpu` | CUDA backend | compile, eval, cache interfaces |
| bindings | Python `fieldgeom` | nanobind wrappers over graph, eval, query | all |
| cli | `fg` executable | run test cases and benchmarks from the command line | all |

A module may use only the modules named in its "Depends on" cell, and what those depend on. `graph`
is pure data and knows nothing about how primitives are evaluated. `fieldgeom`, `fg` and the layout are placeholders
(see `OPEN_QUESTIONS.md`).

## 3. Field graph

### 3.1 Nodes, parameters and ids

```cpp
namespace fg::graph {

struct NodeId  { std::uint64_t v; };   // assigned at creation, never reused, serialized
struct ParamId { std::uint64_t v; };
using Scalar = std::variant<double, ParamId>;   // a literal or a named parameter (expressions: M7)

enum class Kind {
  Plane, Sphere, Box, Cylinder, Capsule, Cone, Torus,      // primitives
  Profile2D, Revolve,                                       // revolved 2D profile (tools)
  Transform,                                                // rigid
  Union, Intersection, Difference, Complement, Offset,      // hard Booleans and offsets
  Sweep,                                                    // tool + motion
  // reserved for M7: Extrude, SmoothUnion, RUnion, Shell, Pattern, Redistance, Warp
};

struct Node {
  NodeId id;
  Kind kind;
  std::string name;               // optional, user-facing
  std::vector<NodeId> inputs;
  std::vector<Scalar> args;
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

std::string to_canonical_json(const Graph&);         // deterministic, versioned (section 11)
GraphDiff diff(const Graph& before, const Graph& after);   // by stable id

}  // namespace fg::graph
```

The graph is a directed acyclic graph, so a sub-shape can be used more than once. All state is in
the `Graph` value. There is no global registry.

### 3.2 Distance classes

```cpp
enum class DistanceKind : std::uint8_t { Exact, LowerBound, Unknown };
struct DistanceClass {
  DistanceKind outside, inside;
  double lipschitz;     // the field changes by at most this much per mm; 1 for Exact and LowerBound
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
| Rigid transform of A | A.outside | A.inside | isometry |
| Complement of A | A.inside | A.outside | sign flip swaps the sides |
| Union (min) of A, B | weaker(A.out, B.out) | L at best | distance to a union is the smaller distance; inside, min only gives the deeper penetration |
| Intersection (max) of A, B | L at best | weaker(A.in, B.in) | mirror image of union |
| Difference A - B | L at best | weaker(A.in, B.out) | it is A intersected with the complement of B |
| Offset growing A by r | A.outside | L at best | exact only beyond the offset surface (Bálint 2019, confirmed independently) |
| Offset shrinking A by r | L at best | A.inside | mirror image |
| Sweep of an exact tool | E | L | minimum over the motion of exact distances; inside it is the deepest penetration |
| Smooth union (M7) | L | L | the kernel must be shown to keep the rate of change at most 1 |
| R-function Boolean (M7) | U | U | `lipschitz` = (2 + sqrt 2) x the larger child value (my derivation, to be tested) |
| Warp, non-uniform scale (M7) | U | U | `lipschitz` declared by the node, or infinite |
| Redistance of A (M7) | E | E | recomputes the true distance by a certified closest-point search, at a cost |

"L at best" means L if the children are at least L, otherwise U.

Two consequences matter immediately:

- **Stock = base - union of sweeps has an EXACT inside and a LOWER BOUND outside.** "How much
  material is left at this point" is exact with no extra work. "How far is this point in the air
  from the material" is a bound near cusps, because cusps are convex creases of the material, and
  is exact everywhere the witness check of section 5.2 succeeds.
- **An offset of a field that is only a lower bound on the relevant side produces the wrong
  shape**, not just wrong distances. `validate` rejects it and names the fix (a `Redistance` node,
  or restructuring). The same rule covers shells and offset-based fillets in M7.

The table is covered by the M1 property tests: declared-EXACT sides are compared with brute-force
distances, declared-LOWER-BOUND sides are attacked with counterexample searches, and a known crease
case checks that the classifier does not claim EXACT where it is not.

## 4. From graph to program

`compile` turns a graph, a root and a set of parameter values into an immutable **program**:

```cpp
namespace fg::compile {

struct Leaf {                 // one primitive or one sweep, ready to evaluate
  LeafKind kind;
  RigidTransform world_to_local;      // every transform above the leaf, composed in float64
  std::array<double, 8> params;       // in the leaf's own frame
  graph::NodeId source;               // for identity
  std::uint32_t instance;             // move index or pattern index
  Box3 bounds;                        // where the leaf's surface can be
};

enum class Op : std::uint8_t { Leaf, Min, Max, Neg, Offset, MinRange, MaxRange };
struct Instr { Op op; std::uint32_t a, b; double c; };   // operands index earlier results or leaves

struct Program {
  std::vector<Leaf> leaves;
  std::vector<Instr> tape;            // postfix order, last instruction is the root
  DistanceClass root_class;
};
struct ProgramRef { std::uint32_t id; };   // a pruned sub-program stored in the cache

}  // namespace fg::compile
```

- **Primitive-level instructions.** Keeter's tapes are made of arithmetic operations, which is
  right for arbitrary formulas. Ours are made of whole primitives and whole sweeps, because the
  things the brief requires per result (identity, closest point, distance class, error bound) are
  properties of primitives.
- **Transforms are folded into leaves**, so evaluation never walks a transform stack.
- **`MinRange` / `MaxRange`** take a contiguous run of leaves. A stock with 500,000 moves is one
  `MinRange` over 500,000 sweep leaves, and the cache stores, per region, the short list of
  indices that matter there. This is Sullivan's per-cell reference list.
- **Ties are broken by the lower leaf index.** That makes the winner, and therefore the patch id
  and gradient, deterministic.
- A parameter edit recompiles. Comparing leaves by `source` id between the old and new program
  gives the changed leaves, and the union of their old and new bounds is the region the cache must
  rebuild.

## 5. Evaluation API

### 5.1 Results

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
};

class Evaluator {
 public:
  virtual void eval(std::span<const Vec3> points, const EvalOptions&,
                    std::span<Sample> out) const = 0;
  virtual void range(std::span<const Box3> boxes, std::span<Range> out) const = 0;
  virtual ~Evaluator() = default;
};

}  // namespace fg::eval
```

What a result promises, with `d` the true signed distance:

| Status | Promise |
|---|---|
| certified | `abs(value - d) <= error_bound` |
| bound-only | `d` has the sign of `value`, and `abs(d) >= abs(value) - error_bound`. Nothing is promised about how much larger `abs(d)` is |
| unknown | only the sign of `value` is meaningful, and only when `abs(value) > error_bound` |

In every status the point is certainly inside when `value < -error_bound` and certainly outside
when `value > error_bound`. Values from nodes with a `lipschitz` above 1 are divided by it before
they are returned, so a bound-only value is always a bound in millimetres.

The API is batch-first (arrays in, arrays out) because that is the only shape that maps to a GPU
and to NumPy without copies.

### 5.2 The witness check

This is the step that turns a bound into a certified distance. The idea of a per-query certificate
that may answer "unknown" is from Pei 2026. That paper proves it for hard union and for shapes
without sharp edges. The version below is my own derivation. It covers any min/max tree and needs
only exact leaves.

Let `p` be the query point and let the winning leaf at `p` be `w`, with an EXACT class on the side
`p` is on. Let `q` be a closest point to `p` on the surface of `w`, which every primitive kernel can
return. Walk from `w` up to the root. At each min node on the way, every other child must be
positive at `q` by more than a margin. At each max node, every other child must be negative at `q`
by more than the margin. The margin is the position error of `q` plus the rounding error of the
sibling values.

If the check passes, then near `q` the composite field equals the field of `w`, so `q` is on the
composite surface. The true distance is then at most `|p - q|`, which is `|value|`. Because the
value is also a lower bound, the two are equal: the value is the exact distance, `q` is the closest
surface point, and the status is certified. If the check fails, nothing is claimed and the status
stays bound-only.

Two details the implementation must respect:

- The siblings are evaluated at `q` with the expression that is valid **at `q`**, not the pruned
  expression of the region that contains `p`.
- A tie at `q` fails the check. Coincident and tangent surfaces therefore report bound-only. The
  policy for those cases is an open question.

With `Certify::Exact` a failed check escalates to a branch-and-bound closest-point search over the
cache (Snyder 1992 is the template), which either returns a certified distance within the requested
tolerance or stops at its budget and returns the best bound.

Tests: M1 compares certified results with brute-force distances on random scenes. A certified
result that disagrees beyond its bound is a hard failure.

### 5.3 Ranges

`range(box)` returns an interval that is guaranteed to contain the field over the box. For each
leaf it is the intersection of two valid enclosures:

- the natural interval evaluation of the leaf's formula, which is tight for the primitives whose
  formula uses each coordinate once (sphere, box, cylinder, capsule, torus);
- value at the box centre, plus and minus the leaf's `lipschitz` times the half-diagonal, which is
  tight for small boxes and unaffected by rotation (the idea behind Galin 2020 and Barbier 2025).

Min and max of intervals are exact, so operators add no looseness.

### 5.4 Floating point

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

## 6. Spatial cache

### 6.1 Interface

```cpp
namespace fg::cache {

enum class CellClass : std::uint8_t { Inside, Outside, Boundary };

struct CellView {
  Box3 box;
  CellClass cls;
  eval::Range range;              // of the full field over the cell
  compile::ProgramRef pruned;     // the leaves that matter in this cell
  std::uint32_t first_cut_move;   // smallest move index that may have removed material here
};

class SpatialIndex {
 public:
  virtual void build(const compile::Program&, const Box3& domain, const BuildPolicy&) = 0;
  virtual void insert(std::span<const std::uint32_t> new_leaves) = 0;    // incremental stock update
  virtual CellView locate(const Vec3& p) const = 0;
  virtual void visit(const Box3& region, CellVisitor&) const = 0;
  virtual CacheStats stats() const = 0;                                  // cells, bytes, depth
  virtual ~SpatialIndex() = default;
};

}  // namespace fg::cache
```

Queries see only this interface. The first implementation is an octree on the CPU. A hash grid of
bricks and a NanoVDB index grid are the candidates for M3. NanoVDB can now change its tree on the
GPU (Sifakis 2026), which is what our growing stock needs, and we would use it as an index and not
as the field itself. Its licence is a question for you before adoption.

### 6.2 Pruning rule

For a min node over a region, child `j` is dropped when its lower bound over the region is strictly
greater than the smallest upper bound among the children. For a max node, the mirror rule. A
dropped child can never win anywhere in the region, not even on a tie, so evaluating the pruned
program gives the same value, the same winner and the same patch id as evaluating the full one.
This is the rule in Keeter 2020 applied to primitives.

That is the entire M2 correctness argument: **results with culling are identical to results
without because nothing that could affect a result is ever removed.** The M2 test still checks it
bit for bit on random scenes.

### 6.3 Subdivision

A cell is split when its pruned program has more than a set number of leaves and it is not at the
maximum depth. Sullivan 2012 found 4 to work well for milling. The number is a tunable and the M2
benchmark will sweep it. The hierarchy is wide and shallow (several levels of 4 x 4 x 4 or
8 x 8 x 8) because that is what maps to a GPU (Keeter 2020). Cells that are certainly inside or
certainly outside keep only their range.

### 6.4 Stock update and provenance

Adding move `i` inserts one sweep leaf. Only cells that meet the leaf's bounds are touched: the
leaf's range over the cell decides whether it joins the cell's list, and the list is pruned again
because a new cut can make older ones irrelevant.

`first_cut_move` is recorded at insertion time and cannot be derived later, because pruning drops
early moves that a later, deeper move has overtaken. Its meaning is conservative: the smallest move
index whose swept volume may reach material in the cell. The exact first-cut index at a point is a
query over the unpruned leaves near that point.

### 6.5 GPU bricks and local frames

Each leaf cell (brick) has an origin kept in float64 on the CPU. Before upload, every leaf's
parameters are re-expressed relative to that origin in float64 and then rounded to FP32. Where a
formula would subtract two large nearly equal numbers (for example a point's distance from the axis
of a large cylinder minus its radius), the leaf is uploaded in a rearranged form whose large
constant part was cancelled in float64. Each brick carries an error budget, computed in float64
when the brick is built, which the GPU adds to every `error_bound` it returns. Whether a 50 nm bound
holds on real workloads is an M3 measurement, not a claim.

## 7. Sweeps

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

The swept field at `p` is the smallest tool distance over the motion, computed by following `p`
backward in the tool's frame (the inverted trajectory, as in Sullivan 2012 and Wang 2025).

| Method | Milestone | How the minimum is found | Guarantee |
|---|---|---|---|
| `LinearMoveSweep` | M1 | A convex tool moved along a line gives a convex function of `t`. Bracketing shrinks an interval that must contain the minimum | The value error is at most the bracket width times the move length, reported in `error_bound` |
| `InvertedTrajectorySweep` | M4 | Branch-and-bound over `t` using `pose_range` and the tool's range function. A bounding sphere prunes far intervals (idea from Wang 2024). `t_hint` reuses the neighbouring answer (Sellán 2021) | Certified enclosure of the minimum, or bound-only if the budget runs out |
| `ImplicitSvsdf`, `SpacetimeContinuation`, `ConservativeDepthBuffer` | M4 | Stubs behind the same interface | As each paper provides. None gives a certified bound |

A tool is a revolved profile. The distance to a surface of revolution is attained in the plane
through the point and the axis, so an exact 2D profile distance gives an exact 3D tool distance.

## 8. Identity and provenance

`PatchId` is `(node, face, instance)`:

- `node` is the `NodeId` of the primitive or sweep that owns the surface at that point.
- `face` is the primitive's own face number (a box has six, a cylinder has a side and two caps,
  a tool has one per profile segment).
- `instance` is the move index for sweeps and the copy index for patterns.

Ids are assigned when a node is created and are never reused, so they survive parameter edits and
edits elsewhere in the graph. On the GPU the triple is a compact leaf index plus a face number, and
the CPU maps it back.

What this does **not** give yet: a name for each separate region when one face is cut into several
pieces by other features. That is the persistent-naming problem of history-based CAD (Farjana and
Han 2018, not read yet). It is derived data and is left to M7. The core does not need to change
for it, because the pieces are always subsets of one `(node, face, instance)`.

## 9. Queries

All queries take a **scene** (program, spatial index, evaluator) and return an enclosure or a
status with every number.

```cpp
namespace fg::query {

struct Enclosure { double lo, hi; };

struct Closest { Vec3 point; double distance, error_bound; eval::PatchId patch; eval::Status status; };
Closest closest_point(const Scene&, const Vec3& p, const ClosestOptions&);

struct Hit { bool hit; double t, error_bound; Vec3 point, normal; eval::PatchId patch; eval::Status status; };
Hit ray_cast(const Scene&, const Ray&, double t_max);
Hit sphere_cast(const Scene&, const Ray&, double radius, double t_max);

struct Clearance { Enclosure distance; eval::PatchId nearest; };
Clearance clearance(const Scene& moving, const Scene& fixed);    // lo > 0 means certainly no collision

struct Engagement { Enclosure volume_mm3; EngagementMap on_tool_surface; };
Engagement engagement(const Scene& stock, const sweep::ToolProfile&, const sweep::Motion&);

struct MassProperties { Enclosure volume; std::array<Enclosure, 3> centroid; std::array<Enclosure, 6> inertia; };
MassProperties mass_properties(const Scene&, double tolerance);

}  // namespace fg::query
```

| Query | Needs | Method |
|---|---|---|
| Closest point | exact distance | witness check, then branch-and-bound |
| Ray and sphere cast | lower bounds are enough to step safely; the hit itself is on the exact zero set | sphere tracing over the cache |
| Collision, clearance | outside lower bounds only, as the brief says | branch-and-bound over boxes covering the moving body, using `range` |
| Thickness | inside distance | exact for stock (section 3.2) |
| Probe contact (CMM) | exact distance near convex edges | sphere cast, then the certified tier at the contact |
| Deviation from design | exact distance from design surface points to stock | certified tier; bound-only results are reported as such |
| Engagement | volume enclosure and the engaged region of the tool surface | interval subdivision of space and of the tool surface. The surface map is included because force models consume it (Bank 2026) |
| Mass properties | volume and moment enclosures | interval subdivision: cells certainly inside are integrated exactly, boundary cells are split until the enclosure is narrower than the tolerance |

## 10. Compute backends

```cpp
namespace fg {
class Backend {                       // CPU reference now, CUDA in M3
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
- The CUDA backend must return results whose enclosures overlap the reference's. The same test
  suites run against both backends through this interface.
- No file outside `fg::gpu` includes a CUDA header. The build works with no toolkit installed.

## 11. CAD readiness

How each CAD requirement is met by the core above, with no change to it later.

**Parametric editing.** Numeric arguments are literals or named parameters. An edit produces a new
`Graph` value. Recompiling and comparing leaves by id gives the region to rebuild (section 4), so
re-evaluation after a parameter change costs in proportion to what changed. Feature history, if you
want it, is an ordered view over the same nodes: `suppressed` and stable ids are already there.

**Serialization.** One canonical JSON document: a schema version, the parameter table, and the
nodes sorted by id, each with its kind, inputs, arguments and name. Numbers are written in the
shortest form that reads back to the same float64. The same graph always produces the same bytes,
so files can be compared as text and `diff` can report added, removed and changed nodes by id.

**Persistent identity.** Every evaluation result already carries a `PatchId` (section 8). Mesh
triangles, mass-property contributions, deviation reports and probe points inherit it. Design-side
names are node names plus face numbers. Manufacturing provenance is the sweep node plus the move
index. Both are the same mechanism.

**Mass properties.** `query::mass_properties` (section 9) uses only `range`, which every node must
provide anyway for culling. Results are enclosures, so the error bound is the half-width. Closed
forms for sphere, box and torus give the pass criteria the brief suggests for M7.

**Mesh extraction.** Dual contouring (Ju 2002) over the cache's boundary cells. The inputs it needs
are surface crossings on cell edges and normals there, which `eval` returns with bounds. Because
each crossing carries a `PatchId`, sharp edges are found exactly as changes of patch across a cell
and feature vertices can be placed on the intersection of the named primitives. The mesh error
bound is checked with the certified distance tier and not with the raw field value, because a small
field value does not imply a small distance where the field is only a lower bound. Every triangle
carries its patch id into STL groups and display.

**Sketch profiles.** A 2D profile is a field in two dimensions built from the same node kinds.
Extruding or revolving an exact 2D distance gives an exact 3D distance. This is the `Profile2D`
node that M1 already needs for tools. It generates geometry and is not a 2D slice of the model.

**Blends, shell, patterns.** Each is a node kind whose distance class is known in advance
(section 3.2): smooth unions stay LOWER BOUND, R-function blends are UNKNOWN with a finite
`lipschitz`, a shell is an offset and so requires an exact inside, and patterns are unions of
transformed instances with the copy index in `PatchId.instance`. Where a feature needs a true
distance from a composite that only has a bound, the `Redistance` node supplies it.

## 12. Deliberately left open

Listed in `OPEN_QUESTIONS.md`: the CAD user model, the tolerance policy for coincident surfaces,
the parameter expression language, the definition of "equal accuracy" for the M3 comparison, the
choice between NanoVDB and a hash grid, and naming of split faces.

## 13. What each source contributed

| Source | Used for |
|---|---|
| Sullivan 2012 | per-cell reference lists, count-based subdivision, inverted trajectory, the M1 test |
| Keeter 2020 | interval pruning rule, per-region tapes, wide shallow hierarchy on the GPU |
| Pei 2026 | the idea of a per-query certificate with an honest "unknown" |
| Snyder 1992 | range functions as the universal interface, branch-and-bound queries |
| Bálint 2019 | the offset rule |
| Galin 2020, Barbier 2025 | rate-of-change bounds as a second range enclosure |
| Wang 2024, Sellán 2021, von Dziegielewski 2010 | M4 alternatives and two ideas reused in our own sweep |
| Schnös 2021, Kurfess 2018, Miers 2021 | what the voxel baseline is and how its accuracy is stated |
| Sifakis 2026 | NanoVDB as a dynamic GPU index |
| Bank 2026 | engagement as a region on the tool surface |
| Ju 2002, Kobbelt 2001 | mesh extraction |
| Shapiro 2007 | R-function blends for M7 |
