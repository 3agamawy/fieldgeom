---
source_file: "bench/speed_check.cpp"
type: "code"
community: "Community 162"
location: "L274"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_162
---

# simulate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[speed_check.cpp]] · [bench/speed_check.cpp:274](vscode://file/C:/Users/3agamawy/fieldgeom/bench/speed_check.cpp:274)

```cpp
bool simulate(const std::shared_ptr<const FaceSet>& set, fg::brep::BrickOptions options,
              std::size_t runs, std::size_t raster, unsigned threads) {
  constexpr float kTolerance = 0.01F;
  options.margin = fg::brep::motion_options().margin;
  options.far_error = fg::brep::motion_options().far_error;
  const Clock::time_point start = Clock::now();
  const auto bricks = build_bricks(set, options);
  const double build = since(start);
  if (bricks == nullptr) {
    return true;
  }
  Runs r = make_runs(*bricks, runs, raster, threads);
  const double balls = static_cast<double>(r.body.size() * r.poses.size());
  std::printf(
      "  %zu simulations of %zu tool places, %zu balls: %.0f million distances. %.1f MB of "
      "bricks, built in %.2f s\n",
      runs, raster * raster, r.body.size(), balls / 1e6, bricks->bytes() / 1048576.0, build);
  std::vector<brick::Open> open;
  std::size_t asked = 0;
  const double here = timed(1, 1, [&](std::size_t) {
    score(*bricks, r.body, r.poses, kTolerance, r.scores, open, threads);
    asked = settle(*set, r.body, r.poses, kTolerance, r.scores, open, threads);
  });
  std::printf("    processor, %u threads  %9.1f simulations/s  %8.1f million distances/s\n",
              threads, static_cast<double>(runs) / here, balls / here / 1e6);
  std::vector<std::unique_ptr<fg::gpu::BrickEngine>> cards;
  std::vector<fg::gpu::BrickEngine*> all;
  std::string why;
  for (int device = 0; device < fg::gpu::devices(); ++device) {
    cards.push_back(fg::gpu::BrickEngine::create(*bricks, why, device));
    if (cards.back() == nullptr) {
      std::printf("    card %d: %s\n", device, why.c_str());
      return false;
    }
    all.push_back(cards.back().get());
  }
  if (all.empty()) {
    return true;
  }
  std::vector<brick::Score> there(runs);
  fg::gpu::ScoreReport report;
  for (int round = 0; round < 2; ++round) {  // the first one also makes room on the card
    const fg::brep::Stand alone{&*set, {}};
    if (!fg::gpu::score(all, std::span(&alone, 1), r.body, r.poses, kTolerance, there, threads,
                        report, why)) {
      std::printf("    failed: %s\n", why.c_str());
      return false;
    }
  }
  std::size_t different = 0;
  std::size_t hit = 0;
  std::size_t wide = 0;
  for (std::size_t i = 0; i < runs; ++i) {
    different += std::memcmp(&r.scores[i], &there[i], sizeof(brick::Score)) != 0 ? 1 : 0;
    hit += there[i].gouging != 0 ? 1 : 0;
    wide += there[i].at_least < there[i].clearance - 2e-3F ? 1 : 0;
  }
  std::printf(
      "    %zu card(s)              %9.1f simulations/s  %8.1f million distances/s  %.1fx, "
      "different scores %zu\n",
      all.size(), static_cast<double>(runs) / report.seconds, balls / report.seconds / 1e6,
      here / report.seconds, different);
  std::printf(
      "    of %.3f s, %.3f s asking the reference: %zu of %zu open poses (processor: %zu). "
      "%zu simulations hit the part, %zu have a wide answer\n",
      report.seconds, report.settling, report.asked, report.open, asked, hit, wide);
  return different == 0;
}
```
<!-- context:end -->

## Connections
- [[dot-score()_1]] - `calls` [INFERRED]
- [[dot-settle()_2]] - `calls` [INFERRED]
- [[BrickOptions]] - `references` [EXTRACTED]
- [[FaceSet_6]] - `references` [EXTRACTED]
- [[build_bricks()]] - `calls` [INFERRED]
- [[make_runs()]] - `calls` [EXTRACTED]
- [[run()_3]] - `calls` [EXTRACTED]
- [[shared_ptr_14]] - `references` [EXTRACTED]
- [[since()_4]] - `calls` [EXTRACTED]
- [[size_t_17]] - `references` [EXTRACTED]
- [[speed_check.cpp]] - `contains` [EXTRACTED]
- [[timed()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_162