---
source_file: "tests/patch_test.cpp"
type: "code"
community: "Community 354"
location: "L1132"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_354
---

# expect_bricks()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_test.cpp]] · [tests/patch_test.cpp:1132](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:1132)

```cpp
// The bricks of a solid with freeform faces, held against its exact twin: every answer they certify
// is within its bound of the twin's. The GPU builds the same bricks and gives the same bits.
void expect_bricks(const std::string& name, const std::shared_ptr<const FaceSet>& set,
                   const FaceSet& exact, const std::vector<Vec3>& points) {
  fg::brep::BrickOptions options;
  options.threads = std::max(1U, std::thread::hardware_concurrency());
  const auto bricks = build_bricks(set, options);
  ASSERT_NE(bricks, nullptr);
  std::vector<brick::Answer> got(points.size());
  evaluate(*bricks, points, got, options.threads);
  std::size_t left = 0;
  std::size_t beyond = 0;  // outside the cube of the bricks
  std::size_t wrong = 0;
  double used = 0.0;
  double widest = 0.0;
  for (std::size_t i = 0; i < points.size(); ++i) {
    const brick::Answer& a = got[i];
    if (a.state != brick::kCertified) {
      ++(a.state == brick::kAskReference && a.face == brick::kOutsideCube ? beyond : left);
      continue;
    }
    const fg::Interval d = exact.eval(points[i]).value;
    const double value = a.value;
    const double off = std::max({0.0, d.lo() - value, value - d.hi()});
    widest = std::max(widest, static_cast<double>(a.bound));
    used = std::max(used, off / (a.bound + bricks->slack));
    if (off > a.bound + bricks->slack && ++wrong <= 5) {
      ADD_FAILURE() << "at " << points[i].x << " " << points[i].y << " " << points[i].z
                    << ": bricks " << value << " +- " << a.bound << ", exact " << d.mid();
    }
  }
  EXPECT_LE(widest, 1e-3);
  std::cout << "[ measured ] bricks of " << name << ": " << bricks->tables->pieces.size()
            << " pieces, " << bricks->cells.size() << " cells, "
            << 100.0 * static_cast<double>(left) / static_cast<double>(points.size() - beyond)
            << "% left to the reference, used " << used << " of the bound\n";
  std::string why;
  double seconds = 0.0;
  const auto card = fg::gpu::BrickEngine::build(*bricks->tables, seconds, why);
  if (card == nullptr) {
    return;  // no GPU here
  }
  fg::brep::Bricks there;
  ASSERT_TRUE(card->copy(there, why)) << why;
  const auto same = [](const auto& a, const auto& b) {
    return a.size() == b.size() && std::memcmp(a.data(), b.data(), a.size() * sizeof(a[0])) == 0;
  };
  EXPECT_TRUE(same(bricks->cells, there.cells) && same(bricks->words, there.words));
  std::vector<brick::Answer> back(points.size());
  fg::gpu::BrickTimes times;
  ASSERT_TRUE(card->evaluate(points, back, times, why)) << why;
  EXPECT_TRUE(same(got, back));
}
```
<!-- context:end -->

## Connections
- [[dot-evaluate()]] - `calls` [INFERRED]
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[FaceSet_19]] - `references` [EXTRACTED]
- [[TEST_P()_2]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[build_bricks()]] - `calls` [INFERRED]
- [[patch_test.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_39]] - `references` [EXTRACTED]
- [[string_99]] - `references` [EXTRACTED]
- [[vector_111]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_354