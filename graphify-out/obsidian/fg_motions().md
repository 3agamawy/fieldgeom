---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L209"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# fg_motions()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:209](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:209)

```cpp
// `runs` motions of `steps` places each. `turns`: a quaternion w x y z for each place, or null.
FG_OUT void* fg_motions(const float* balls, std::uint32_t ball_count, const double* places,
                        const double* turns, std::uint32_t runs, std::uint32_t steps, char* why,
                        int room) {
  const Text said{why, room};
  return guarded<void*>(said, nullptr, [&]() -> void* {
    auto out = std::make_shared<api::Motions>();
    out->body.resize(ball_count);
    std::memcpy(out->body.data(), balls, ball_count * sizeof(brick::Ball));
    out->runs = runs;
    out->poses.resize(std::size_t{runs} * steps);
    for (std::size_t i = 0; i < out->poses.size(); ++i) {
      brick::Pose& p = out->poses[i];
      p = {places[3 * i],
           places[3 * i + 1],
           places[3 * i + 2],
           {1.0F, 0.0F, 0.0F, 0.0F},
           static_cast<std::uint32_t>(i / steps),
           0};
      for (std::size_t k = 0; k < 4 && turns != nullptr; ++k) {
        p.turn[k] = static_cast<float>(turns[4 * i + k]);
      }
    }
    const std::string bad = fg::brep::check_poses(out->body, out->poses, runs, 1);
    if (!bad.empty()) {
      said.say(bad);
      return nullptr;
    }
    return new Motions(std::move(out));
  });
}
```
<!-- context:end -->

## Connections
- [[FG_OUT]] - `references` [EXTRACTED]
- [[guarded()]] - `calls` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_108]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85