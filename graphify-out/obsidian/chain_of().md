---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L178"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# chain_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:178](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:178)

```cpp
std::vector<Link> chain_of(const FaceSet::Data& d, const PEdge& e) {
  PieceCurve own;
  const PieceCurve* curve = &own;
  if (e.pieces != kNoIndex) {
    curve = &d.curves[e.pieces];
  } else if (add_ellipse(e.st, own) != nullptr) {
    own = PieceCurve{};
  }
  std::vector<Link> out;
  if (curve->pieces.empty()) {  // nothing to stand in for it: near its box every point is redone
    Link all;
    all.arc.off = kInf;
    all.arc.box = e.box;
    out.push_back(all);
    return out;
  }
  const auto cut = [&](const auto& again, std::uint32_t piece, double t0, double t1,
                       int depth) -> void {
    Link k;
    k.arc = short_arc(*curve, piece, t0, t1, 0.5 * kStray);
    const Vec3 chord = k.arc.to - k.arc.from;
    const double len = norm(chord);
    const double R = k.arc.radius;
    bool good = k.arc.off <= kStray;
    if (good) {
      k.way = chord / len;
      k.middle = k.arc.from + 0.5 * chord;
      double angle = 0.0;
      if (R > 0.0) {
        const double sag = R - std::sqrt(std::max(0.0, R * R - 0.25 * len * len));
        k.middle = k.middle + sag * unit(k.middle - k.arc.centre);
        k.fat = sag;
        angle = 1.05 * len / R;
      }
      k.fat += k.arc.off;
      const double L = len * std::sqrt(1.0 + k.arc.turn * k.arc.turn);
      for (std::uint8_t i = 0; i < std::min<std::uint8_t>(e.uses, 2); ++i) {
        const PFace& f = d.faces[e.face[i]];
        // A freeform face is not told apart here, so it asks nothing of a link.
        const double by = f.exact && f.free == nullptr ? 0.6 * L * bend(f.g, k.middle, L) : 0.0;
        good = good && by + 0.5 * angle + 2.0 * k.arc.turn <= kTurn;
      }
    }
    // A part with no length is never cut: it stays a box.
    const Vec3 size = k.arc.box.hi - k.arc.box.lo;
    if (!good && depth < 12 && norm(size) > 1e-6) {
      const double middle = 0.5 * (t0 + t1);
      again(again, piece, t0, middle, depth + 1);
      again(again, piece, middle, t1, depth + 1);
      return;
    }
    if (!good) {
      k.arc.off = kInf;
    }
    out.push_back(k);
  };
  for (std::uint32_t i = 0; i < curve->pieces.size(); ++i) {
    cut(cut, i, 0.0, 1.0, 0);
  }
  if (!out.empty() && !(e.pieces == kNoIndex && e.st.sweep == Sweep::Full)) {
    out.front().past_start = false;
    out.back().past_end = false;
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-edge()_3]] - `calls` [EXTRACTED]
- [[Data_1]] - `references` [EXTRACTED]
- [[Link_1]] - `references` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[add_ellipse()]] - `calls` [INFERRED]
- [[bend()]] - `calls` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[short_arc()]] - `calls` [INFERRED]
- [[unit()]] - `calls` [EXTRACTED]
- [[vector_136]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157