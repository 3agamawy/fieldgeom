---
source_file: "bench/design_speed.cpp"
type: "code"
community: "Community 69"
location: "L352"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# steady()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[design_speed.cpp]] · [bench/design_speed.cpp:352](vscode://file/C:/Users/3agamawy/fieldgeom/bench/design_speed.cpp:352)

```cpp
// Simulations a second of the GPU alone.
double steady(fg::gpu::BrickEngine& engine, const Case& c, std::span<const brick::Ball> body,
              std::size_t runs, double seconds, std::string& why) {
  std::size_t done = 0;
  Clock::time_point start;
  for (int round = -1; round < 1 || since(start) < seconds; ++round) {
    if (round == 0) {  // the one before made room
      start = Clock::now();
      done = 0;
    }
    bool handed = false;
    const fg::gpu::TakePoses all = [&](std::size_t& first, std::size_t& count) {
      first = 0;
      count = handed ? 0 : c.poses.size();
      handed = true;
      return count != 0;
    };
    std::vector<brick::Score> scores(runs);
    std::vector<brick::Open> open;
    if (!engine.score(body, c.poses, kTolerance, all, scores, open, why)) {
      return 0.0;
    }
    done += runs;
  }
  return static_cast<double>(done) / since(start);
}
```
<!-- context:end -->

## Connections
- [[dot-score()]] - `calls` [INFERRED]
- [[Ball]] - `references` [EXTRACTED]
- [[BrickEngine]] - `references` [EXTRACTED]
- [[Case_2]] - `references` [EXTRACTED]
- [[compare()_4]] - `calls` [EXTRACTED]
- [[design_speed.cpp]] - `contains` [EXTRACTED]
- [[since()_7]] - `calls` [EXTRACTED]
- [[size_t_53]] - `references` [EXTRACTED]
- [[span_35]] - `references` [EXTRACTED]
- [[string_108]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_69