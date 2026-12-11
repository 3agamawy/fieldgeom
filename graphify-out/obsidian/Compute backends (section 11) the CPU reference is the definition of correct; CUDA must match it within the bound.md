---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 168"
location: "L980"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_168
---

# Compute backends (section 11): the CPU reference is the definition of correct; CUDA must match it within the bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 8. Sweeps (Phase 2)
> ```cpp
> namespace fg::sweep {
>
> struct ToolProfile;      // closed 2D outline in (r, z) made of lines and arcs, revolved about z
>
> class Motion {
>  public:
>   virtual RigidTransform pose(double t) const = 0;                         // t in [0, 1]
>   virtual TransformRange pose_range(double t0, double t1) const = 0;       // encloses every pose
>   virtual ~Motion() = default;
> };
>
> struct SweepSample { double value, error_bound, t_star; Vec3 witness; };
>
> class SweepMethod {
>  public:
>   virtual SweepSample eval(const ToolProfile&, const Motion&, const Vec3& p,
>                            double t_hint) const = 0;
>   virtual eval::Range range(const ToolProfile&, const Motion&, const Box3&) const = 0;
>   virtual DistanceClass distance_class() const = 0;
>   virtual ~SweepMethod() = default;
> };
>
> }  // namespace fg::sweep
> ```

Open in VS Code: [docs/ARCHITECTURE.md:980](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:980)
<!-- context:end -->

## Connections
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - `references` [INFERRED]
- [[Deterministic, seeded, no hidden global state]] - `references` [INFERRED]
- [[Module gpu (fggpu, P3) CUDA backend]] - `references` [EXTRACTED]
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - `semantically_similar_to` [INFERRED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[Where the GPU runs for customers (not decided) workstation, hosted, customer server, WebGPU]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_168