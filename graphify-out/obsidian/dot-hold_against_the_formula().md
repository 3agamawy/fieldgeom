---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 20"
location: "L833"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# .hold_against_the_formula()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:833](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:833)

```cpp
  // A part of the shape that the table missed has faces of some piece, so every face of every
  // piece is looked at from both sides.
  void hold_against_the_formula(const brep::FaceSet& solid) {
    std::mt19937_64 rng(0x5eed'7ab1e);
    const auto share = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
    const auto ask = [&](const Vec3& p) {
      const Interval d = solid.eval(p).value;
      if (d.lo() > 0.0 ? inside(p) : (d.hi() < 0.0 && !inside(p))) {
        throw Refused{"the faces and the formula disagree at " + place(p)};
      }
    };
    for (const Piece& piece : pieces_) {
      Box3 box;
      if (!overlap(piece.box, grown(design_.bounds, 1.0), box)) continue;
      for (const std::vector<Side>& group : piece.any) {
        for (const Side& s : group) {
          const Carrier& c = carriers_[s.carrier];
          int looked = 0;
          for (int tries = 0; tries < 400 && looked < 24 && s.shows; ++tries) {
            Vec3 p = box.lo + Vec3{share() * (box.hi.x - box.lo.x), share() * (box.hi.y - box.lo.y),
                                   share() * (box.hi.z - box.lo.z)};
            p = p - value(c, p) * normal(c, p);
            if (!on_face(group, s, p)) continue;
            ++looked;
            const double h = 1e-3 * std::min(roundness(c, p), 1.0);
            ask(p + h * normal(c, p));
            ask(p - h * normal(c, p));
          }
        }
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-finish()_1]] - `calls` [EXTRACTED]
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-inside()]] - `calls` [EXTRACTED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-on_face()]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]
- [[FaceSet_8]] - `references` [EXTRACTED]
- [[FaceSet_1]] - `references` [INFERRED]
- [[grown()]] - `calls` [EXTRACTED]
- [[normal()]] - `calls` [INFERRED]
- [[overlap()]] - `calls` [EXTRACTED]
- [[place()]] - `calls` [INFERRED]
- [[roundness()]] - `calls` [INFERRED]
- [[value()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_20