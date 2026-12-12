---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 238"
location: "L383"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_238
---

# .name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:383](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:383)

```cpp
  // ---- 5. what the wall is
  RoundFeature name(std::uint32_t g) const {
    const Wall& wall = walls_[g];
    const Round& round = wall.round;
    const bool cone = round.k != 0.0;
    RoundFeature f;
    f.material = wall.material;
    f.faces = wall.faces;
    f.round = wall.covered_mid;
    f.from = round.on_axis(wall.lo);
    f.to = round.on_axis(wall.hi);
    f.radius = round.radius(wall.lo);
    f.radius_to = round.radius(wall.hi);
    f.end_from = wall.end_lo;
    f.end_to = wall.end_hi;
    if (wall.whole && wall.rims.size() == 2) {
      f.faces_from = wall.rims[0].beyond;
      f.faces_to = wall.rims[1].beyond;
    } else if (wall.whole && wall.to_apex) {
      const bool apex_low = -round.r0 / round.k < wall.rims[0].w;
      (apex_low ? f.faces_to : f.faces_from) = wall.rims[0].beyond;
    }
    std::uint32_t joined_from = wall.joined_lo;
    std::uint32_t joined_to = wall.joined_hi;
    const auto turn = [&] {
      std::swap(f.from, f.to);
      std::swap(f.radius, f.radius_to);
      std::swap(f.end_from, f.end_to);
      std::swap(f.faces_from, f.faces_to);
      std::swap(joined_from, joined_to);
    };
    const auto no = [&](RoundKind kind, Recognition state, std::string reason) {
      f.kind = kind;
      f.state = state;
      f.reason = std::move(reason);
      return f;
    };
    const RoundKind plain = cone            ? RoundKind::Cone
                            : wall.material ? RoundKind::Boss
                                            : RoundKind::Hole;
    if (!wall.exact) {
      return no(plain, Recognition::Unsupported, "a face of the wall could not be read exactly");
    }
    if (!wall.whole) {
      // Two whole rims and more borders between them: something crosses the wall. This comes
      // first, because the openings also take away from the way round.
      int full = 0;
      for (const Rim& r : wall.rims) full += std::abs(r.span - kTurn) <= 1e-6 ? 1 : 0;
      if (full == 2 && wall.rims.size() == 2 && wall.other_borders > 0) {
        return no(plain, Recognition::Ambiguous,
                  "another feature crosses the wall: it has openings besides its two ends");
      }
      if (wall.covered_mid < 1.0) {
        const int degrees = static_cast<int>(std::lround(wall.covered_mid * 360.0));
        return no(RoundKind::RoundWall, Recognition::Unsupported,
                  "the wall goes about " + std::to_string(degrees) +
                      " of 360 degrees round: a rounded corner or the end of a slot, not a " +
                      (wall.material ? "boss" : "hole"));
      }
      return no(plain, Recognition::Unsupported,
                "an end of the wall is not a circle square to its axis: it meets a face that is "
                "not flat, or it runs out at an angle");
    }
    if (cone) {
      if (f.radius > f.radius_to) turn();  // from the narrow end to the wide one
      if (wall.material) {
        return no(RoundKind::Cone, Recognition::Unsupported,
                  "a conical face of the material: a chamfer or a taper");
      }
      if (f.end_from == RoundEnd::Wall && f.end_to == RoundEnd::Open) {
        f.kind = RoundKind::Countersink;
        f.state = Recognition::Recognized;
        f.of = joined_from;
        return f;
      }
      if (f.end_from == RoundEnd::Wall && f.end_to == RoundEnd::Wall) {
        f.kind = RoundKind::Seat;
        f.state = Recognition::Recognized;
        f.of = joined_from;
        return f;
```
*… 63 more lines: [src/feature/recognise.cpp:382-524](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:382)*
<!-- context:end -->

## Connections
- [[dot-read()_3]] - `calls` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[RoundFeature]] - `references` [EXTRACTED]
- [[uint32_t_44]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_238