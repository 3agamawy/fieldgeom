---
source_file: "src/feature/edit.cpp"
type: "code"
community: "Community 172"
location: "L85"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# pieces()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.cpp]] · [src/feature/edit.cpp:85](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:85)

```cpp
Pieces pieces(const EditedRound& e) {
  const RoundFeature& f = e.imported;
  const Vec3 axis = unit(f.to - f.from);
  const double over = e.over;
  Pieces out;
  if (!f.material) {
    // The plug: wider than the hole, flush with an open end, and a little below a floor. Where
    // a countersink follows, it reaches a little into the countersink's own plug.
    const auto past = [&](RoundEnd end) { return end == RoundEnd::Open ? 0.0 : over; };
    out.plugs.push_back({f.from - past(f.end_from) * axis, f.to + past(f.end_to) * axis,
                         f.radius + over, f.radius + over});
    // The cutter: the new radius at the new place. It passes beyond an open end, ends exactly
    // at a floor, and reaches a little into a countersink's own cutter.
    const auto beyond = [&](RoundEnd end) { return end == RoundEnd::Flat ? 0.0 : over; };
    out.makers.push_back({f.from + e.shift - beyond(f.end_from) * axis,
                          f.to + e.shift + beyond(f.end_to) * axis, e.radius, e.radius});
    for (const RoundFeature& c : e.with) {
      // A countersink runs from the hole's rim (narrow) to the face it opens on (wide). It keeps
      // its depth and its angle: its wide end grows and shrinks with the hole.
      const Vec3 way = unit(c.to - c.from);
      const double height = norm(c.to - c.from);
      const double slope = (c.radius_to - c.radius) / height;
      out.plugs.push_back({c.from, c.to, c.radius + over, c.radius_to + over});
      const double grown = e.radius - f.radius;
      out.makers.push_back({c.from + e.shift, c.to + e.shift + over * way, c.radius + grown,
                            c.radius_to + grown + slope * over});
    }
  } else {
    // A boss is cut off down to the face it stands on, with a cutter wider than it that passes
    // beyond its top. The new one reaches a little into the part below and ends at the old top.
    out.plugs.push_back({f.from, f.to + over * axis, f.radius + over, f.radius + over});
    out.makers.push_back({f.from + e.shift - over * axis, f.to + e.shift, e.radius, e.radius});
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[EditedRound]] - `references` [EXTRACTED]
- [[Pieces_1]] - `references` [EXTRACTED]
- [[edit.cpp]] - `contains` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[plan_edit()]] - `calls` [EXTRACTED]
- [[unit()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172