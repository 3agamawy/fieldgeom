---
source_file: "tests/scan_test.cpp"
type: "code"
community: "Community 366"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_366
---

# points_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scan_test.cpp]] · [tests/scan_test.cpp:52](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scan_test.cpp:52)

```cpp
// Points on every face of a part, each with its record.
void points_of(const Part& part, double spacing, std::vector<Vec3>& points,
               std::vector<fg::PatchId>& faces) {
  fg::view::WitnessOptions how;
  how.pieces = false;  // as the engine asks for them when it compares a scan
  how.spacing = spacing;
  const fg::view::WitnessCache cache =
      fg::view::witnesses(*part.program, *part.evaluator, how, fg::null_job_context());
  EXPECT_TRUE(cache.note.empty()) << cache.note;
  for (const fg::view::Witness& w : cache.points) {
    points.push_back(w.point);
    faces.push_back(w.patch);
  }
}
```
<!-- context:end -->

## Connections
- [[Part_5]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[TEST()_38]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[scan_test.cpp]] - `contains` [EXTRACTED]
- [[vector_115]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_366