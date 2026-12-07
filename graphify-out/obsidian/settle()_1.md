---
source_file: "src/brep/bricks_score.cpp"
type: "code"
community: "Community 29"
location: "L141"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_29
---

# settle()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_score.cpp]] · [src/brep/bricks_score.cpp:141](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_score.cpp:141)

```cpp
std::size_t settle(const FaceSet& set, std::span<const Ball> body, std::span<const Pose> poses,
                   float tolerance, std::span<Score> runs, std::span<const Open> open,
                   unsigned threads) {
  std::vector<Open> ask_for;
  for (const Open& o : open) {
    if (o.floor < std::max(runs[poses[o.pose].run].clearance, -tolerance)) {
      ask_for.push_back(o);
    }
  }
  std::vector<Score> got(ask_for.size());
  std::atomic<std::size_t> next{0};
  const auto parts =
      static_cast<unsigned>(std::min<std::size_t>(std::max(1U, threads), 1 + ask_for.size() / 8));
  on_threads(parts, [&](unsigned) {
    for (std::size_t i = next++; i < ask_for.size(); i = next++) {
      got[i] = ask(set, body, poses[ask_for[i].pose], ask_for[i], tolerance);
    }
  });
  for (std::size_t i = 0; i < ask_for.size(); ++i) {
    merge(runs[poses[ask_for[i].pose].run], got[i]);
  }
  return ask_for.size();
}
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[FaceSet_9]] - `references` [EXTRACTED]
- [[Open]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[TEST()_10]] - `calls` [INFERRED]
- [[ask()_1]] - `calls` [EXTRACTED]
- [[bricks_score.cpp]] - `contains` [EXTRACTED]
- [[merge()]] - `calls` [INFERRED]
- [[on_threads()]] - `calls` [EXTRACTED]
- [[score()_1]] - `references` [EXTRACTED]
- [[simulate()]] - `calls` [INFERRED]
- [[size_t_18]] - `references` [EXTRACTED]
- [[span_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_29