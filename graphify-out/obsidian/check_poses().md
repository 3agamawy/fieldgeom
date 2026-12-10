---
source_file: "src/brep/bricks_score.cpp"
type: "code"
community: "Community 29"
location: "L89"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_29
---

# check_poses()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_score.cpp]] · [src/brep/bricks_score.cpp:89](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_score.cpp:89)

```cpp
std::string check_poses(std::span<const Ball> body, const Poses& poses, std::size_t runs,
                        std::size_t designs) {
  if (body.empty()) {
    return "the body has no balls";
  }
  if (poses.size() >= brick::kNoPose || runs >= brick::kNoPose) {
    return "too many poses for one call";
  }
  for (std::size_t i = 0; i < body.size(); ++i) {
    const Ball& b = body[i];
    if (!std::isfinite(b.x + b.y + b.z + b.radius) || b.radius < 0.0F) {
      return "ball " + std::to_string(i) + " is not a ball";
    }
  }
  // One version stands for all: the others have the same places.
  if (poses.versions != 1 &&
      (poses.runs == 0 || runs != std::size_t{poses.versions} * poses.runs)) {
    return "the runs are not those of the versions";
  }
  const std::size_t own = poses.versions == 1 ? runs : poses.runs;
  for (std::size_t i = 0; i < poses.count && !poses.looked_over; ++i) {
    const Pose& p = poses.at[i];
    const float length = p.turn[0] * p.turn[0] + p.turn[1] * p.turn[1] + p.turn[2] * p.turn[2] +
                         p.turn[3] * p.turn[3];
    if (p.run >= own || !std::isfinite(p.x + p.y + p.z) || !(length > 1e-6F && length < 1e6F)) {
      return "pose " + std::to_string(i) +
             (p.run >= own ? " names a run that is not there" : " is not a place and a turn");
    }
    if (designs != 0 && std::size_t{p.design} + (poses.versions - 1) >= designs) {
      return "pose " + std::to_string(i) + " names a design that is not there";
    }
  }
  return {};
}
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[Poses_2]] - `references` [EXTRACTED]
- [[bricks_score.cpp]] - `contains` [EXTRACTED]
- [[size_t_37]] - `references` [EXTRACTED]
- [[span_23]] - `references` [EXTRACTED]
- [[string_72]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_29