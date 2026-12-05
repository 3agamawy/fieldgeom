---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "CAM, CMM and Queries"
location: "L1350"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/CAM_CMM_and_Queries
---

# Machine models: a chain of axes with solids that are fields; collision is query::clearance

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 14. Product readiness (CAD and CAM)
> ```cpp
> class PostProcessor {
>  public:
>   virtual PostInfo info() const = 0;                 // controller, supported axes and cycles
>   virtual PostResult emit(const Toolpath&, const MachineModel&, const PostOptions&) const = 0;
> };
> struct PostResult { std::string program; std::vector<LineMap> move_to_lines; std::vector<Diagnostic> diagnostics; };
> ```

Open in VS Code: [docs/ARCHITECTURE.md:1350](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1350)
<!-- context:end -->

## Connections
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Q2.5 Machine models kinematics, travel limits, collision]] - `references` [INFERRED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/CAM_CMM_and_Queries