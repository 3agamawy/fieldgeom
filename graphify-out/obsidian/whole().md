---
source_file: "bench/design_speed.cpp"
type: "code"
community: "Community 69"
location: "L379"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# whole()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[design_speed.cpp]] · [bench/design_speed.cpp:379](vscode://file/C:/Users/3agamawy/fieldgeom/bench/design_speed.cpp:379)

```cpp
// Simulations a second when every toolpath is looked over, copied, and settled in full.
double whole(fg::gpu::BrickEngine& engine, const Case& c, bool table,
             std::span<const brick::Ball> body, std::vector<brick::Score>& scores, unsigned threads,
             std::string& why) {
  const fg::brep::Stand stand{c.table.solid.get(), {}};
  fg::gpu::BrickEngine* const engines[] = {&engine};
  // Another span than the one that is on the GPU.
  const std::vector<brick::Pose> poses = c.poses;
  std::vector<double> took;
  for (int round = 0; round < 6; ++round) {
    fg::gpu::ScoreReport report;
    if (!fg::gpu::score(engines, std::span(&stand, table ? 1 : 0), body, poses, kTolerance, scores,
                        threads, report, why)) {
      return 0.0;
    }
    if (round != 0) {
      took.push_back(report.seconds);
    }
  }
  std::sort(took.begin(), took.end());
  return static_cast<double>(scores.size()) / took[2];
}
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[BrickEngine]] - `references` [EXTRACTED]
- [[Case_2]] - `references` [EXTRACTED]
- [[Score]] - `references` [EXTRACTED]
- [[compare()_2]] - `calls` [EXTRACTED]
- [[design_speed.cpp]] - `contains` [EXTRACTED]
- [[span_31]] - `references` [EXTRACTED]
- [[string_100]] - `references` [EXTRACTED]
- [[vector_109]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_69