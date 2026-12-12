---
source_file: "src/process/frames.cpp"
type: "code"
community: "Community 78"
location: "L70"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# Frames::add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Frames::add` · in [[frames.cpp]] · [src/process/frames.cpp:70](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/frames.cpp:70)

```cpp
FrameId Frames::add(std::string name, FrameId parent, const Frame3& placed, std::string* why) {
  const auto refuse = [&](std::string what) {
    if (why != nullptr) *why = std::move(what);
    return FrameId{0};
  };
  if (!has(parent)) {
    return refuse("the frame it is placed in does not exist");
  }
  if (name.empty() || find(name).v != 0) {
    return refuse(name.empty() ? "a frame needs a name"
                               : "there is a frame called \"" + name + "\" already");
  }
  const Vec3& x = placed.x;
  const Vec3& y = placed.y;
  const Vec3& z = placed.z;
  const double off =
      std::max({std::fabs(dot(x, x) - 1.0), std::fabs(dot(y, y) - 1.0), std::fabs(dot(z, z) - 1.0),
                std::fabs(dot(x, y)), std::fabs(dot(y, z)), std::fabs(dot(z, x))});
  if (!is_finite(placed.origin) || !(off <= 1e-9) || !(dot(cross(x, y), z) > 0.0)) {
    return refuse("frame \"" + name +
                  "\": its axes must be of unit length, perpendicular and right-handed");
  }
  One one;
  one.name = std::move(name);
  one.parent = parent;
  one.placed = placed;
  one.down = world_to_frame(placed);
  if (!inverse_of(one.down, placed.origin, one.up)) {
    return refuse("frame \"" + one.name + "\": its axes cannot be turned back");
  }
  frames_.push_back(std::move(one));
  return FrameId{static_cast<std::uint32_t>(frames_.size())};
}
```
<!-- context:end -->

## Connections
- [[dot-find()_3]] - `calls` [EXTRACTED]
- [[dot-has()]] - `calls` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[FrameId]] - `references` [EXTRACTED]
- [[Frames]] - `method` [EXTRACTED]
- [[frames.cpp]] - `contains` [EXTRACTED]
- [[inverse_of()]] - `calls` [EXTRACTED]
- [[string_139]] - `references` [EXTRACTED]
- [[world_to_frame()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_78