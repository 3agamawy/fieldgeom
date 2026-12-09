---
source_file: "apps/fg/simulate.cpp"
type: "code"
community: "Community 97"
location: "L97"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_97
---

# add_motion()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[simulate.cpp]] · [apps/fg/simulate.cpp:97](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/simulate.cpp:97)

```cpp
// Straight from place to place, with a look at least every `step` mm of the tip and of a point
// `length` up the tool.
void add_motion(const JsonValue& motion, const std::string& what, double step, double length,
                api::Motions& out) {
  const std::uint32_t run = out.runs++;
  Place from;
  bool first = true;
  for (const JsonValue& v : list(&motion, what).items) {
    const Place to = place_of(v, what);
    if (first) {
      out.poses.push_back(pose_of(to.at, to.axis, run));
    } else {
      const double far = std::max(norm(to.at - from.at),
                                  norm(to.at + length * to.axis - from.at - length * from.axis));
      const double count = std::max(1.0, std::ceil(far / step));
      if (static_cast<double>(out.poses.size()) + count > 2e8) throw Wrong{"too many steps"};
      for (double i = 1.0; i <= count; i += 1.0) {
        const double share = i / count;
        Vec3 axis = (1.0 - share) * from.axis + share * to.axis;
        if (!(norm(axis) > 1e-3)) throw Wrong{what + " turns the tool right over in one go"};
        axis = (1.0 / norm(axis)) * axis;
        out.poses.push_back(pose_of(from.at + share * (to.at - from.at), axis, run));
      }
    }
    from = to;
    first = false;
  }
  if (first) throw Wrong{what + " is empty"};
}
```
<!-- context:end -->

## Connections
- [[JsonValue]] - `references` [EXTRACTED]
- [[Motions_5]] - `references` [EXTRACTED]
- [[place_of()]] - `calls` [EXTRACTED]
- [[pose_of()]] - `calls` [EXTRACTED]
- [[simulate()_1]] - `calls` [EXTRACTED]
- [[simulate.cpp]] - `contains` [EXTRACTED]
- [[string_111]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_97