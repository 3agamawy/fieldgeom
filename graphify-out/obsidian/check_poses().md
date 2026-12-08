---
source_file: "src/brep/bricks_score.cpp"
type: "code"
community: "Community 29"
location: "L86"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_29
---

# check_poses()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_score.cpp]] · [src/brep/bricks_score.cpp:86](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_score.cpp:86)

```cpp
std::string check_poses(std::span<const Ball> body, std::span<const Pose> poses, std::size_t runs,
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
  for (std::size_t i = 0; i < poses.size(); ++i) {
    const Pose& p = poses[i];
    const float length = p.turn[0] * p.turn[0] + p.turn[1] * p.turn[1] + p.turn[2] * p.turn[2] +
                         p.turn[3] * p.turn[3];
    if (p.run >= runs || !std::isfinite(p.x + p.y + p.z) || !(length > 1e-6F && length < 1e6F)) {
      return "pose " + std::to_string(i) +
             (p.run >= runs ? " names a run that is not there" : " is not a place and a turn");
    }
    if (designs != 0 && p.design >= designs) {
      return "pose " + std::to_string(i) + " names a design that is not there";
    }
  }
  return {};
}
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[bricks_score.cpp]] - `contains` [EXTRACTED]
- [[size_t_25]] - `references` [EXTRACTED]
- [[span_20]] - `references` [EXTRACTED]
- [[string_52]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_29