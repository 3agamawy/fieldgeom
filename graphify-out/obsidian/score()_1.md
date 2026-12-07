---
source_file: "src/brep/bricks_score.cpp"
type: "code"
community: "Community 29"
location: "L106"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_29
---

# score()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_score.cpp]] · [src/brep/bricks_score.cpp:106](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_score.cpp:106)

```cpp
void score(const Bricks& bricks, std::span<const Ball> body, std::span<const Pose> poses,
           float tolerance, std::span<Score> runs, std::vector<Open>& open, unsigned threads) {
  const brick::View view = bricks.view();
  const auto balls = static_cast<std::uint32_t>(body.size());
  struct Part {
    std::vector<Score> runs;
    std::vector<Open> open;
  };
  std::vector<Part> parts(std::max(1U, threads));
  std::atomic<std::size_t> next{0};
  on_threads(static_cast<unsigned>(parts.size()), [&](unsigned number) {
    constexpr std::size_t kShare = 256;
    Part& part = parts[number];
    part.runs.resize(runs.size());
    for (std::size_t at = next.fetch_add(kShare); at < poses.size(); at = next.fetch_add(kShare)) {
      for (std::size_t i = at; i < std::min(poses.size(), at + kShare); ++i) {
        const auto index = static_cast<std::uint32_t>(i);
        const brick::PoseScore o = score_pose(view, body.data(), balls, poses[i]);
        const bool listed = is_open(o);
        const Score s = add_pose(o, index, tolerance, listed);
        if (listed) {
          part.open.push_back({index, o.open, s.gouging, s.unsure});
        }
        merge(part.runs[poses[i].run], s);
      }
    }
  });
  for (const Part& part : parts) {
    for (std::size_t i = 0; i < runs.size(); ++i) {
      merge(runs[i], part.runs[i]);
    }
    open.insert(open.end(), part.open.begin(), part.open.end());
  }
}
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[Bricks]] - `references` [EXTRACTED]
- [[Open]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[add_pose()]] - `calls` [INFERRED]
- [[bricks_score.cpp]] - `contains` [EXTRACTED]
- [[merge()]] - `calls` [INFERRED]
- [[on_threads()]] - `calls` [EXTRACTED]
- [[score_pose()]] - `calls` [INFERRED]
- [[settle()_1]] - `references` [EXTRACTED]
- [[span_15]] - `references` [EXTRACTED]
- [[vector_46]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_29