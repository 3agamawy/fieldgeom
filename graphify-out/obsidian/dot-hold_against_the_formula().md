---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 20"
location: "L931"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# .hold_against_the_formula()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:931](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:931)

```cpp
  // A part of the shape that the table missed has faces of some piece, so every face of every
  // piece is looked at from both sides.
  void hold_against_the_formula(const brep::FaceSet& solid) {
    std::mt19937_64 rng(0x5eed'7ab1e);
    const auto share = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
    std::vector<Vec3> points;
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
            points.push_back(p + h * normal(c, p));
            points.push_back(p - h * normal(c, p));
          }
        }
      }
    }
    // The first point that is wrong is the one to name, however many threads look.
    std::atomic<std::size_t> next{0};
    std::atomic<std::size_t> wrong{points.size()};
    const auto work = [&] {
      constexpr std::size_t kSome = 64;
      std::vector<char> truth;
      for (std::size_t from = next.fetch_add(kSome); from < wrong; from = next.fetch_add(kSome)) {
        for (std::size_t i = from; i < std::min(from + kSome, points.size()); ++i) {
          const brep::FaceSetSample said = solid.eval(points[i]);
          if (!said.lower_ok || !said.upper_ok) continue;
          const Interval d = said.value;
          if (d.lo() > 0.0 ? !inside(points[i], truth)
                           : (d.hi() >= 0.0 || inside(points[i], truth))) {
            continue;
          }
          std::size_t first = wrong;
          while (i < first && !wrong.compare_exchange_weak(first, i)) {
          }
          break;
        }
      }
    };
    std::vector<std::thread> pool;
    for (unsigned t = 1; t < threads_; ++t) pool.emplace_back(work);
    work();
    for (std::thread& t : pool) t.join();
    if (wrong < points.size()) {
      throw Refused{"the faces and the formula disagree at " + place(points[wrong])};
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-finish()_2]] - `calls` [EXTRACTED]
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-inside()_1]] - `calls` [EXTRACTED]
- [[dot-join()_2]] - `calls` [EXTRACTED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-on_face()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[FaceSet_10]] - `references` [EXTRACTED]
- [[FaceSet_1]] - `references` [INFERRED]
- [[grown()_1]] - `calls` [EXTRACTED]
- [[normal()]] - `calls` [INFERRED]
- [[overlap()]] - `calls` [EXTRACTED]
- [[place()_3]] - `calls` [INFERRED]
- [[roundness()]] - `calls` [INFERRED]
- [[value()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_20