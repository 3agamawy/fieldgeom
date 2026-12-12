---
source_file: "include/fieldgeom/api/checks.h"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# checks.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/api/checks.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/checks.h) · 90 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The checks of steps #9 to #11 asked of a scene, each with its answer as JSON
// (docs/specs/PHASE_1_5.md): the curvature under a point, a scan read out by status with the
// share of every face that the scan shows, and the questions about making the part. The command
// line, Python and the service all give this one form, so their numbers are the engine's.
//
// A face is named by its 64-bit record as text (core/patch_id.h, to_text).
```

> [!abstract]- Full source (90 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The checks of steps #9 to #11 asked of a scene, each with its answer as JSON
> // (docs/specs/PHASE_1_5.md): the curvature under a point, a scan read out by status with the
> // share of every face that the scan shows, and the questions about making the part. The command
> // line, Python and the service all give this one form, so their numbers are the engine's.
> //
> // A face is named by its 64-bit record as text (core/patch_id.h, to_text).
> #pragma once
>
> #include <cstdint>
> #include <memory>
> #include <span>
> #include <string>
> #include <string_view>
> #include <vector>
>
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/core/json.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/dfm/dfm.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/io/stl.h"
> #include "fieldgeom/mesh/export.h"
> #include "fieldgeom/query/curvature.h"
> #include "fieldgeom/scan/compare.h"
> #include "fieldgeom/view/witness.h"
>
> namespace fg::api {
>
> // ------------------------------------------------------------------------- #10: curvature
> // The two curvatures of the surface nearest to `p`, from the one face that wins there. Never a
> // second derivative of the whole tree.
> query::Curvature curvature(const Scene& scene, const Vec3& p);
> void write_json(const query::Curvature& c, JsonWriter& w);
>
> // ------------------------------------------------------------------------------ #9: a scan
> struct ScanOptions {
>   double spacing = 0.0;  // of the points of the part the coverage is counted on. 0: chosen
>   double reach = 0.0;    // a point is shown when a triangle is no farther than this. 0: spacing
> };
> struct ScanReport {
>   scan::ReadOut read_out;   // certified deviations apart from lower bounds and unknowns
>   scan::Coverage coverage;  // the other way round: how much of each face the scan shows
>   double spacing = 0.0;     // the one that was used
> };
> // `samples`: the field at the points of the scan, one per point. `points`: points of the part
> // with their faces (a witness cache of the scene).
> ScanReport scan_report(std::span<const eval::Sample> samples, const io::TriangleMesh& scan,
>                        const view::WitnessCache& points, const ScanOptions& options);
> void write_json(const ScanReport& r, JsonWriter& w);
>
> // ------------------------------------------------- #11: questions about making the part
> enum class DfmCheck : std::uint8_t { Walls, Corners, Reach, Clearance };
> const char* to_string(DfmCheck c) noexcept;
> bool dfm_check(std::string_view text, DfmCheck& out);
>
> struct DfmRequest {
>   DfmCheck check = DfmCheck::Walls;
>   double under = 0.0;        // walls: what is thinner than this is listed, mm
>   double tool_radius = 0.0;  // corners: the radius of the endmill, mm
>   // corners: the axis of the tool. reach: the direction the tool comes from, pointing away
>   // from the part.
>   Vec3 way{0.0, 0.0, 1.0};
>   // Of the points the part is looked at. 0: the longest side of its box divided by 96. What is
>   // smaller than the spacing can be missed: the answer states the spacing it used.
>   double spacing = 0.0;
>   dfm::ReachOptions reach;
>   dfm::ClearanceOptions clearance;
>   // clearance: the other body. reach: what stands in the way beside the part (a fixture). Null:
>   // nothing.
>   std::shared_ptr<const Scene> other;
> };
> struct DfmReport {
>   DfmCheck check = DfmCheck::Walls;
>   dfm::Walls walls;
>   dfm::Corners corners;
>   dfm::Reach reach;
>   dfm::Clearance clearance;
>   double spacing = 0.0;  // the one that was used
>   std::string note;      // no answer: why
> };
> // Asks the reference evaluator, whatever the engine: these are checks, not pictures.
> DfmReport dfm(const Scene& scene, const DfmRequest& request, unsigned threads, JobContext& job);
> void write_json(const DfmReport& r, JsonWriter& w);
> // Every face the report names, for a client that numbers faces.
> std::vector<PatchId> faces_of(const DfmReport& r);
>
> }  // namespace fg::api
> ```
<!-- context:end -->

## Connections
- [[DfmCheck]] - `contains` [EXTRACTED]
- [[DfmReport]] - `contains` [EXTRACTED]
- [[DfmRequest]] - `contains` [EXTRACTED]
- [[Memory_5]] - `imports` [EXTRACTED]
- [[ScanOptions]] - `contains` [EXTRACTED]
- [[ScanReport]] - `contains` [EXTRACTED]
- [[apichecks.cpp]] - `imports` [EXTRACTED]
- [[cli_test.cpp]] - `imports` [EXTRACTED]
- [[compare.h]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[dfm.h]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[export.h]] - `imports` [EXTRACTED]
- [[fgchecks.cpp]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[probe.cpp]] - `imports` [EXTRACTED]
- [[querycurvature.h]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[service.cpp]] - `imports` [EXTRACTED]
- [[service_test.cpp]] - `imports` [EXTRACTED]
- [[span_45]] - `imports` [EXTRACTED]
- [[stl.h]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[string_view_44]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]
- [[witness.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344