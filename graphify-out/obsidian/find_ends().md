---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 246"
location: "L338"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# find_ends()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:338](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:338)

```cpp
// Finds the ends of the pieces of the witnesses `which`, anew. Those of `plain` are only set
// back to what they were made as: no end, and the field's own normal and face at the point.
// `hair`: how far beside a point the field is asked for the face it lies on. False: cancelled.
//
// A witness on an edge needs care first. The field's gradient there can point between the two
// faces, and a disc at a right angle to it would stand off both. So the field is asked a hair
// inside the material and a hair outside: where it names a face that looks another way, the
// witness takes that face and its normal, and its piece lies in that face.
bool find_ends(std::vector<Witness>& points, const std::vector<std::size_t>& which,
               const std::vector<std::size_t>& plain, const eval::Evaluator& evaluator,
               double within_mm, double hair, JobContext& job, std::uint64_t& asked) {
  eval::EvalOptions how;
  how.gradient = true;
  how.within_mm = within_mm;
  const std::size_t batch = std::max<std::size_t>(1, evaluator.batch());
  std::vector<Vec3> places;
  std::vector<eval::Sample> samples;
  const auto ask = [&] {
    samples.resize(places.size());
    for (std::size_t at = 0; at < places.size(); at += batch) {
      const std::size_t count = std::min(batch, places.size() - at);
      evaluator.eval(std::span<const Vec3>(places).subspan(at, count), how,
                     std::span<eval::Sample>(samples).subspan(at, count));
    }
    asked += places.size();
  };
  if (which.empty() && plain.empty()) return true;
  if (job.cancelled()) return false;
  // As it was made: an earlier look may have turned it to a face.
  places.clear();
  for (const std::size_t n : which) places.push_back(points[n].point);
  for (const std::size_t n : plain) places.push_back(points[n].point);
  ask();
  for (std::size_t n = 0; n < which.size() + plain.size(); ++n) {
    Witness& w = points[n < which.size() ? which[n] : plain[n - which.size()]];
    w.ends = {};
    w.ended = 0;
    w.normal = samples[n].gradient;
    w.patch = samples[n].patch;
  }
  if (which.empty()) return true;
  // A hair inside, and a hair outside.
  if (job.cancelled()) return false;
  places.clear();
  for (const std::size_t n : which) {
    const Witness& w = points[n];
    places.push_back(w.point - hair * w.normal);
    places.push_back(w.point + hair * w.normal);
  }
  ask();
  for (std::size_t n = 0; n < which.size(); ++n) {
    Witness& w = points[which[n]];
    if (!(norm(w.normal) > 0.5)) continue;
    const Vec3 was = unit(w.normal);
    // Beside an edge the field names one face with its own normal. At the edge itself it may
    // name one face and give the normal of the other, or a normal between the two.
    const eval::PatchId named = w.patch;
    for (int side = 0; side < 2; ++side) {
      const eval::Sample& s = samples[2 * n + static_cast<std::size_t>(side)];
      if (!usable(s) || s.patch.none()) continue;
      const Vec3 normal = unit(s.gradient);
      if (s.patch == named && dot(normal, was) >= kSameWay) continue;
      // The witness takes that face only when its point lies on it: in the plane that touches
      // the face where the hair's end is nearest to it. A point that lies on its own face a
      // little beside an edge stays as it is, though a hair inside the other face is nearer.
      const double off = (side == 0 ? hair : -hair) * dot(was, normal) + s.value;
      if (std::abs(off) > 0.25 * hair) continue;
      w.normal = normal;
      w.patch = s.patch;
      break;
    }
  }
  if (job.cancelled()) return false;
  std::vector<Vec3> normals(which.size());
  places.clear();
  places.reserve(which.size() * kRim);
  for (std::size_t n = 0; n < which.size(); ++n) {
    Witness& w = points[which[n]];
    const Vec3 normal = norm(w.normal) > 0.5 ? unit(w.normal) : Vec3{0.0, 0.0, 1.0};
    normals[n] = normal;
```
*… 54 more lines: [src/view/witness.cpp:330-463](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:330)*
<!-- context:end -->

## Connections
- [[Evaluator]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Witness_4]] - `references` [EXTRACTED]
- [[beyond()_1]] - `calls` [EXTRACTED]
- [[choose()_1]] - `calls` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[dot()_5]] - `calls` [INFERRED]
- [[end_of()]] - `calls` [EXTRACTED]
- [[find_ends()]] - `calls` [EXTRACTED]
- [[near_another_face()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[refill()_1]] - `calls` [EXTRACTED]
- [[size_t_35]] - `references` [EXTRACTED]
- [[uint64_t_32]] - `references` [EXTRACTED]
- [[unit()_6]] - `calls` [EXTRACTED]
- [[usable()]] - `calls` [EXTRACTED]
- [[vector_79]] - `references` [EXTRACTED]
- [[witness.cpp]] - `contains` [EXTRACTED]
- [[witnesses()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246