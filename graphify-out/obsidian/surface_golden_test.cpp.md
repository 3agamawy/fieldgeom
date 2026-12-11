---
source_file: "tests/surface_golden_test.cpp"
type: "code"
community: "Community 294"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_294
---

# surface_golden_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/surface_golden_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/surface_golden_test.cpp) · 95 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

Opening comment:

```cpp
// The drawn surface of every example shape, pinned as a hash (docs/specs/STEPS_1_TO_7.md,
// mark 64). The hashes were taken on 2026-12-10 from the code as it was before step #1 changed the
// type of the identity record. The way the surface is formed must not change before step #8
// measures it beside two other ways (docs/DECISIONS.md, U41): a change of any triangle, corner,
// normal or face shows here.
```

> [!abstract]- Full source (95 lines)
> ```cpp
> // The drawn surface of every example shape, pinned as a hash (docs/specs/STEPS_1_TO_7.md,
> // mark 64). The hashes were taken on 2026-12-10 from the code as it was before step #1 changed the
> // type of the identity record. The way the surface is formed must not change before step #8
> // measures it beside two other ways (docs/DECISIONS.md, U41): a change of any triangle, corner,
> // normal or face shows here.
> #include <gtest/gtest.h>
>
> #include <cstdint>
> #include <cstring>
> #include <memory>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/core/sha256.h"
> #include "fieldgeom/mesh/surface.h"
>
> namespace {
>
> class Hasher {
>  public:
>   template <typename T>
>   void put(const T& v) {
>     std::uint8_t bytes[sizeof(T)];
>     std::memcpy(bytes, &v, sizeof(T));
>     sha_.update(bytes);
>   }
>   void put(const fg::Vec3& v) {
>     put(v.x);
>     put(v.y);
>     put(v.z);
>   }
>   std::string hex() { return fg::to_hex(sha_.finish()); }
>
>  private:
>   fg::Sha256 sha_;
> };
>
> // What a face was called before step #1, and is still called through the record's accessors.
> void put_face(Hasher& h, const fg::eval::PatchId& p) {
>   h.put(static_cast<std::uint64_t>(p.node()));
>   h.put(static_cast<std::uint32_t>(p.face()));
>   h.put(static_cast<std::uint32_t>(p.instance()));
> }
>
> std::string surface_hash(const std::string& name) {
>   fg::api::EngineConfig config;
>   config.threads = 4;
>   config.gpu = false;  // the processor's float64 answers: the same bits on every computer
>   const auto engine = fg::api::Engine::create(config);
>   const auto load = engine->load_file(std::string(FG_TEST_DATA_DIR) + "/shape/" + name);
>   EXPECT_EQ(load->wait(), fg::api::JobState::Succeeded) << load->failure();
>   const auto job = engine->surface(load->scene());
>   EXPECT_EQ(job->wait(), fg::api::JobState::Succeeded) << job->failure();
>   const fg::mesh::Surface s = job->surface();
>   Hasher h;
>   h.put(static_cast<std::uint64_t>(s.points.size()));
>   for (const fg::Vec3& p : s.points) h.put(p);
>   for (const fg::Vec3& n : s.normals) h.put(n);
>   for (const std::uint32_t p : s.patch) h.put(p);
>   h.put(static_cast<std::uint64_t>(s.patches.size()));
>   for (const fg::eval::PatchId& p : s.patches) put_face(h, p);
>   h.put(static_cast<std::uint64_t>(s.triangles.size()));
>   for (const std::uint32_t t : s.triangles) h.put(t);
>   h.put(s.suspect);
>   h.put(s.tolerance);
>   return h.hex();
> }
>
> struct Golden {
>   const char* file;
>   const char* hash;
> };
> const Golden kGolden[] = {
>     {"block_with_hole.shape.json",
>      "74abbfee036b56930980add09b9302e4821e3adbaefe4afb893ba311e8222b42"},
>     {"block_with_hole_feature.shape.json",
>      "74abbfee036b56930980add09b9302e4821e3adbaefe4afb893ba311e8222b42"},
>     {"demo_block.shape.json", "7e129c23a5534274c25a1075dd1ccfd382163261e1c4515e17af52c83125ff7c"},
>     {"milled_part.shape.json", "625bd08dded5b3112db7957e090b74e7ab0f9670cdbf60cdb5eec33bf9a32606"},
>     {"one_of_everything.shape.json",
>      "36541853a689fbc44f09d8e6ae5b44eb5a0688fa40e4868de536b3a6f8863254"},
>     {"rc_chassis.shape.json", "19af092b0ddcbe647b4d74db7f538a3b45de9c23813c96774e6b04072cdfc47b"},
>     {"rounded_pocket.shape.json",
>      "8aaf753885d9fc1c496b842eaf4d1af8cbcaedc29f5e2c3e4d7b085ff38ff236"},
> };
>
> TEST(SurfaceGolden, TheSurfaceOfEveryExampleIsWhatItWasBeforeStepOne) {
>   for (const Golden& g : kGolden) {
>     const std::string hash = surface_hash(g.file);
>     EXPECT_EQ(hash, g.hash) << g.file;
>   }
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Golden]] - `contains` [EXTRACTED]
- [[Hasher]] - `contains` [EXTRACTED]
- [[Memory_5]] - `imports` [EXTRACTED]
- [[TEST()_31]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[put_face()]] - `contains` [EXTRACTED]
- [[sha256.h]] - `imports` [EXTRACTED]
- [[string_122]] - `imports` [EXTRACTED]
- [[surface.h]] - `imports` [EXTRACTED]
- [[surface_hash()]] - `contains` [EXTRACTED]
- [[vector_129]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_294