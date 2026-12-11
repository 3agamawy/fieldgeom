---
source_file: "tests/far_from_origin_test.cpp"
type: "code"
community: "Community 67"
location: "L152"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# compare()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[far_from_origin_test.cpp]] · [tests/far_from_origin_test.cpp:152](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:152)

```cpp
// The part at the origin against the same part moved, at seeded points in and around it.
Found compare(const std::string& name, fg::api::Engine& plain, fg::api::Engine& card,
              const ScenePtr& origin, const ScenePtr& far, double rounding,
              std::size_t count = 2000) {
  Found f;
  const fg::Box3 box = origin->program->bounds;
  const fg::Box3 there = far->program->bounds;
  // The part did move: a test that left it at the origin would prove nothing.
  EXPECT_NEAR(there.lo.x, box.lo.x + kFar, 1e-6) << name;
  EXPECT_NEAR(there.hi.z, box.hi.z + kFar, 1e-6) << name;
  std::mt19937_64 rng(0x5eed'2000);
  const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
  std::vector<fg::Vec3> at_origin(count);
  std::vector<fg::Vec3> at_far(count);
  for (std::size_t i = 0; i < count; ++i) {
    const fg::Vec3 size = box.hi - box.lo;
    const fg::Vec3 p =
        box.lo + fg::Vec3{(1.4 * unit() - 0.2) * size.x, (1.4 * unit() - 0.2) * size.y,
                          (1.4 * unit() - 0.2) * size.z};
    // The far point is a float64, and taking the move off again is exact. So the two are the same
    // point of the part, to the last bit.
    at_far[i] = p + kMove;
    at_origin[i] = at_far[i] - kMove;
  }
  fg::eval::EvalOptions quick;
  quick.within_mm = kAllowed;
  const auto ref0 = plain.evaluate(origin, at_origin);
  EXPECT_EQ(ref0->wait(), fg::api::JobState::Succeeded) << name;
  const auto ref1 = plain.evaluate(far, at_far);
  EXPECT_EQ(ref1->wait(), fg::api::JobState::Succeeded) << name;
  const auto gpu0 = card.evaluate(origin, at_origin, quick);
  EXPECT_EQ(gpu0->wait(), fg::api::JobState::Succeeded) << name;
  const auto gpu1 = card.evaluate(far, at_far, quick);
  EXPECT_EQ(gpu1->wait(), fg::api::JobState::Succeeded) << name;
  if (ref0->samples().size() != count || ref1->samples().size() != count ||
      gpu0->samples().size() != count || gpu1->samples().size() != count) {
    ADD_FAILURE() << name << ": an evaluation gave no answers";
    return f;
  }
  f.gpu = gpu0->gpu().used && gpu1->gpu().used;
  f.why = gpu1->gpu().why;
  f.left[0] = gpu0->gpu().left;
  f.left[1] = gpu1->gpu().left;
  f.points = count;
  const double bound = kAllowed + gaps_of(*far) + 1e-9;
  const auto widen = [](double& widest, const Sample& s) {
    if (std::isfinite(s.error_bound)) widest = std::max(widest, s.error_bound);
  };
  // A Transform above a part gives its occurrences other numbers, and rightly: the record names
  // the way down to the solid. So the occurrences are matched one to one, as they are first seen.
  std::map<std::uint32_t, std::uint32_t> to_origin;
  std::map<std::uint32_t, std::uint32_t> to_far;
  const auto same_face = [](const fg::PatchId& a, const fg::PatchId& b) {
    return a.role() == b.role() && a.node() == b.node() && a.face() == b.face();
  };
  // Another face than at the origin: two faces can be equally near, on an edge above all, and
  // then either may be named. The one that is named has to be there: the reference of the unmoved
  // part finds it around the nearest point.
  const auto face = [&](const Sample& a, const Sample& b, const fg::Vec3& p) {
    if (same_face(a.patch, b.patch)) {
      const auto there = to_origin.try_emplace(b.patch.instance(), a.patch.instance()).first;
      const auto back = to_far.try_emplace(a.patch.instance(), b.patch.instance()).first;
      f.mixed += there->second == a.patch.instance() && back->second == b.patch.instance() ? 0 : 1;
      return;
    }
    ++f.other;
    const auto known = to_origin.find(b.patch.instance());
    const fg::Vec3 foot = p - b.value * b.gradient;
    bool is_there = false;
    for (int k = 0; k < 400 && !is_there; ++k) {
      const fg::Vec3 near = foot + 5e-3 * fg::Vec3{unit() - 0.5, unit() - 0.5, unit() - 0.5};
      const fg::PatchId found = fg::eval::evaluate(*origin->field(), near).sample.patch;
      is_there = same_face(found, b.patch) &&
                 (known == to_origin.end() || known->second == found.instance());
    }
    f.not_there += is_there ? 0 : 1;
  };
  for (std::size_t i = 0; i < count; ++i) {
    const Sample& r0 = ref0->samples()[i];
    const Sample& r1 = ref1->samples()[i];
```
*… 32 more lines: [tests/far_from_origin_test.cpp:151-262](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:151)*
<!-- context:end -->

## Connections
- [[dot-face()_5]] - `calls` [INFERRED]
- [[dot-instance()]] - `calls` [INFERRED]
- [[dot-node()_1]] - `calls` [INFERRED]
- [[dot-role()_1]] - `calls` [INFERRED]
- [[Engine_15]] - `references` [EXTRACTED]
- [[Engine_1]] - `references` [INFERRED]
- [[Found_2]] - `references` [EXTRACTED]
- [[ScenePtr_2]] - `references` [EXTRACTED]
- [[TEST()_38]] - `calls` [EXTRACTED]
- [[far_from_origin_test.cpp]] - `contains` [EXTRACTED]
- [[gaps_of()]] - `calls` [EXTRACTED]
- [[gpu_2]] - `calls` [EXTRACTED]
- [[like()]] - `calls` [EXTRACTED]
- [[string_107]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67