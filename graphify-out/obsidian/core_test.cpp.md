---
source_file: "tests/core_test.cpp"
type: "code"
community: "Community 284"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_284
---

# core_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/core_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp) · 387 lines

Recent commits:

- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-06 · `72672e9dc` · brep: curve kernel for B-spline, hyperbola and parabola edges
- 2026-12-05 · `ebc8d3799` · core: SHA-256, the content hash that names stored blobs
- 2026-12-05 · `83f8c787e` · step reader: a B-spline surface keeps the box of its control points
- 2026-12-05 · `0ab36f315` · core: cross product of interval vectors
- 2026-12-03 · `2e072c142` · P1: B-spline edge curves read as data, edges as polylines, extents
- 2026-12-03 · `d081c52d2` · P1.1: core types, B-rep data model, byte sources

Opening comment:

```cpp
// Tests for the core types added in P1: vectors, frames, diagnostics, the job context, and the
// byte sources of the io module.
```

> [!abstract]- Full source (387 lines)
> ```cpp
> // Tests for the core types added in P1: vectors, frames, diagnostics, the job context, and the
> // byte sources of the io module.
> #include <gtest/gtest.h>
>
> #include <cmath>
> #include <cstdio>
> #include <limits>
> #include <random>
> #include <span>
> #include <string>
>
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/core/diagnostic.h"
> #include "fieldgeom/core/ivec.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/core/sha256.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/io/source.h"
>
> namespace {
>
> using fg::Frame3;
> using fg::Vec3;
>
> double uniform(std::mt19937_64& rng, double lo, double hi) {
>   // 53 random bits: the same sequence on every compiler, unlike the standard distributions.
>   const double u = static_cast<double>(rng() >> 11) * (1.0 / 9007199254740992.0);
>   return lo + (hi - lo) * u;
> }
>
> Vec3 random_vec(std::mt19937_64& rng, double extent) {
>   return {uniform(rng, -extent, extent), uniform(rng, -extent, extent),
>           uniform(rng, -extent, extent)};
> }
>
> TEST(Vec3, Arithmetic) {
>   const Vec3 a{1.0, 2.0, 3.0};
>   const Vec3 b{-4.0, 5.0, 0.5};
>   EXPECT_EQ(a + b, (Vec3{-3.0, 7.0, 3.5}));
>   EXPECT_EQ(a - b, (Vec3{5.0, -3.0, 2.5}));
>   EXPECT_EQ(-a, (Vec3{-1.0, -2.0, -3.0}));
>   EXPECT_EQ(2.0 * a, (Vec3{2.0, 4.0, 6.0}));
>   EXPECT_EQ(a * 2.0, 2.0 * a);
>   EXPECT_EQ(a / 2.0, (Vec3{0.5, 1.0, 1.5}));
>   EXPECT_EQ(fg::dot(a, b), -4.0 + 10.0 + 1.5);
>   EXPECT_EQ(fg::norm(Vec3{3.0, 4.0, 12.0}), 13.0);
> }
>
> TEST(Vec3, CrossIsRightHanded) {
>   EXPECT_EQ(fg::cross(Vec3{1, 0, 0}, Vec3{0, 1, 0}), (Vec3{0, 0, 1}));
>   EXPECT_EQ(fg::cross(Vec3{0, 1, 0}, Vec3{0, 0, 1}), (Vec3{1, 0, 0}));
>   EXPECT_EQ(fg::cross(Vec3{0, 0, 1}, Vec3{1, 0, 0}), (Vec3{0, 1, 0}));
> }
>
> TEST(IVec3, CrossEnclosesTheCrossOfEveryPairOfPoints) {
>   std::mt19937_64 rng(0x5eed'2c01);
>   for (int i = 0; i < 2000; ++i) {
>     const Vec3 a = random_vec(rng, 50.0);
>     const Vec3 b = random_vec(rng, 50.0);
>     const double wide = i % 4 == 0 ? 0.0 : uniform(rng, 0.0, 0.5);
>     const fg::IVec3 ia = fg::inflate(fg::IVec3(a), wide);
>     const fg::IVec3 ib = fg::inflate(fg::IVec3(b), wide);
>     const fg::IVec3 c = fg::cross(ia, ib);
>     for (int k = 0; k < 8; ++k) {
>       // Points of the two boxes: the corners are among them.
>       const Vec3 pa = a + Vec3{(k & 1) != 0 ? wide : -wide, (k & 2) != 0 ? wide : -wide,
>                                (k & 4) != 0 ? wide : -wide};
>       const Vec3 pb = b + random_vec(rng, wide);
>       const Vec3 want = fg::cross(pa, pb);
>       const double slack = 1e-12 * (1.0 + fg::norm(pa) * fg::norm(pb));
>       EXPECT_TRUE(c.x.lo() <= want.x + slack && want.x - slack <= c.x.hi());
>       EXPECT_TRUE(c.y.lo() <= want.y + slack && want.y - slack <= c.y.hi());
>       EXPECT_TRUE(c.z.lo() <= want.z + slack && want.z - slack <= c.z.hi());
>     }
>     if (wide == 0.0) {
>       // Of two points, it is their cross product within rounding.
>       EXPECT_LE(fg::norm(c.mid() - fg::cross(a, b)), 1e-12 * (1.0 + fg::norm(a) * fg::norm(b)));
>       EXPECT_LE(fg::rad(c), 1e-12 * (1.0 + fg::norm(a) * fg::norm(b)));
>     }
>   }
> }
>
> TEST(Vec3, IsFinite) {
>   EXPECT_TRUE(fg::is_finite(Vec3{1, 2, 3}));
>   EXPECT_FALSE(fg::is_finite(Vec3{1, std::numeric_limits<double>::infinity(), 3}));
>   EXPECT_FALSE(fg::is_finite(Vec3{1, 2, std::numeric_limits<double>::quiet_NaN()}));
> }
>
> TEST(Frame3, DefaultIsIdentity) {
>   const Frame3 f;
>   const Vec3 p{1.5, -2.0, 7.0};
>   EXPECT_EQ(fg::to_world(f, p), p);
>   EXPECT_EQ(fg::to_local(f, p), p);
>   EXPECT_EQ(fg::orthonormality_error(f), 0.0);
> }
>
> TEST(Frame3, MakeFrameIsOrthonormalAndKeepsTheAxis) {
>   std::mt19937_64 rng(20261203);
>   double worst = 0.0;
>   for (int i = 0; i < 2000; ++i) {
>     const Vec3 axis = random_vec(rng, 10.0);
>     const Vec3 ref = random_vec(rng, 10.0);
>     const Vec3 origin = random_vec(rng, 100.0);
>     Frame3 f;
>     double skew = -1.0;
>     if (!fg::make_frame(origin, axis, ref, f, skew)) continue;
>     worst = std::max(worst, fg::orthonormality_error(f));
>     EXPECT_EQ(f.origin, origin);
>     // z is the axis, normalized.
>     EXPECT_NEAR(fg::norm(fg::cross(f.z, axis)), 0.0, 1e-13 * fg::norm(axis));
>     EXPECT_GT(fg::dot(f.z, axis), 0.0);
>     // x leans towards ref, y completes a right-handed frame.
>     EXPECT_GT(fg::dot(f.x, ref), 0.0);
>     EXPECT_NEAR(fg::norm(fg::cross(f.x, f.y) - f.z), 0.0, 1e-14);
>     EXPECT_NEAR(skew, std::fabs(fg::dot(axis, ref)) / (fg::norm(axis) * fg::norm(ref)), 1e-14);
>   }
>   EXPECT_LT(worst, 1e-14);
> }
>
> TEST(Frame3, MakeFrameKeepsAnExactlyPerpendicularReference) {
>   Frame3 f;
>   double skew = -1.0;
>   ASSERT_TRUE(fg::make_frame({1, 2, 3}, {0, 0, 2}, {0, 5, 0}, f, skew));
>   EXPECT_EQ(f.z, (Vec3{0, 0, 1}));
>   EXPECT_EQ(f.x, (Vec3{0, 1, 0}));
>   EXPECT_EQ(f.y, (Vec3{-1, 0, 0}));
>   EXPECT_EQ(skew, 0.0);
> }
>
> TEST(Frame3, MakeFrameRejectsBadInput) {
>   Frame3 f;
>   double skew = 0.0;
>   const double inf = std::numeric_limits<double>::infinity();
>   const double nan = std::numeric_limits<double>::quiet_NaN();
>   EXPECT_FALSE(fg::make_frame({}, {0, 0, 0}, {1, 0, 0}, f, skew));
>   EXPECT_FALSE(fg::make_frame({}, {0, 0, 1}, {0, 0, 0}, f, skew));
>   EXPECT_FALSE(fg::make_frame({}, {0, 0, 1}, {0, 0, 3}, f, skew));   // parallel
>   EXPECT_FALSE(fg::make_frame({}, {0, 0, 1}, {0, 0, -3}, f, skew));  // anti-parallel
>   EXPECT_FALSE(fg::make_frame({}, {0, 0, inf}, {1, 0, 0}, f, skew));
>   EXPECT_FALSE(fg::make_frame({}, {0, 0, 1}, {nan, 0, 0}, f, skew));
>   EXPECT_FALSE(fg::make_frame({nan, 0, 0}, {0, 0, 1}, {1, 0, 0}, f, skew));
>   EXPECT_FALSE(fg::make_frame({}, {1e200, 1e200, 1e200}, {1, 0, 0}, f, skew));  // norm overflows
> }
>
> TEST(Frame3, ComposeAndInverse) {
>   std::mt19937_64 rng(7);
>   for (int i = 0; i < 500; ++i) {
>     Frame3 a;
>     Frame3 b;
>     double skew = 0.0;
>     if (!fg::make_frame(random_vec(rng, 50), random_vec(rng, 1), random_vec(rng, 1), a, skew)) {
>       continue;
>     }
>     if (!fg::make_frame(random_vec(rng, 50), random_vec(rng, 1), random_vec(rng, 1), b, skew)) {
>       continue;
>     }
>     const Vec3 p = random_vec(rng, 20);
>     // compose(a, b) applies b first.
>     const Vec3 direct = fg::to_world(a, fg::to_world(b, p));
>     const Vec3 composed = fg::to_world(fg::compose(a, b), p);
>     EXPECT_NEAR(fg::norm(direct - composed), 0.0, 1e-12);
>     // The inverse undoes the transform, and to_local is the inverse applied.
>     const Vec3 back = fg::to_world(fg::inverse(a), fg::to_world(a, p));
>     EXPECT_NEAR(fg::norm(back - p), 0.0, 1e-12);
>     EXPECT_NEAR(fg::norm(fg::to_local(a, fg::to_world(a, p)) - p), 0.0, 1e-12);
>     EXPECT_NEAR(fg::norm(fg::to_world(fg::inverse(a), p) - fg::to_local(a, p)), 0.0, 1e-12);
>     EXPECT_LT(fg::orthonormality_error(fg::compose(a, b)), 1e-14);
>     EXPECT_LT(fg::orthonormality_error(fg::inverse(a)), 1e-14);
>   }
> }
>
> TEST(Frame3, AnyPerpendicular) {
>   std::mt19937_64 rng(11);
>   for (int i = 0; i < 2000; ++i) {
>     Vec3 d = random_vec(rng, 1.0);
>     const double n = fg::norm(d);
>     if (n < 1e-3) continue;
>     d = d / n;
>     const Vec3 p = fg::any_perpendicular(d);
>     EXPECT_NEAR(fg::norm(p), 1.0, 1e-15);
>     EXPECT_NEAR(fg::dot(p, d), 0.0, 1e-15);
>     EXPECT_EQ(p, fg::any_perpendicular(d));
>   }
>   for (const Vec3 axis : {Vec3{1, 0, 0}, Vec3{0, 1, 0}, Vec3{0, 0, 1}, Vec3{-1, 0, 0}}) {
>     const Vec3 p = fg::any_perpendicular(axis);
>     EXPECT_EQ(fg::norm(p), 1.0);
>     EXPECT_EQ(fg::dot(p, axis), 0.0);
>   }
> }
>
> TEST(Diagnostics, KeepsOrderCountsAndCaps) {
>   fg::Diagnostics d(2);
>   d.add(fg::Severity::Warning, "b.code", {12, "PLANE"}, 7, "first", "effect one");
>   d.add(fg::Severity::Error, "a.code", {}, 0, "second");
>   d.add(fg::Severity::Warning, "b.code", {13, "PLANE"}, 8, "third");
>   d.add(fg::Severity::Warning, "b.code", {14, "PLANE"}, 9, "fourth: over the cap");
>   d.add(fg::Severity::Info, "c.code", {}, 0, "fifth");
>
>   ASSERT_EQ(d.items().size(), 4u);
>   EXPECT_EQ(d.items()[0].message, "first");
>   EXPECT_EQ(d.items()[0].entity_id, 12u);
>   EXPECT_EQ(d.items()[0].entity_type, "PLANE");
>   EXPECT_EQ(d.items()[0].line, 7u);
>   EXPECT_EQ(d.items()[0].effect, "effect one");
>   EXPECT_EQ(d.items()[1].message, "second");
>   EXPECT_EQ(d.items()[2].message, "third");
>   EXPECT_EQ(d.items()[3].message, "fifth");
>
>   EXPECT_EQ(d.total(fg::Severity::Warning), 3u);
>   EXPECT_EQ(d.total(fg::Severity::Error), 1u);
>   EXPECT_EQ(d.total(fg::Severity::Info), 1u);
>   EXPECT_TRUE(d.has_errors());
>   EXPECT_EQ(d.count("b.code"), 3u);
>   EXPECT_EQ(d.count("none"), 0u);
>
>   const auto by_code = d.by_code();
>   ASSERT_EQ(by_code.size(), 3u);
>   EXPECT_EQ(by_code[0].code, "a.code");
>   EXPECT_EQ(by_code[1].code, "b.code");
>   EXPECT_EQ(by_code[1].total, 3u);
>   EXPECT_EQ(by_code[1].kept, 2u);
>   EXPECT_EQ(by_code[2].code, "c.code");
> }
>
> TEST(Diagnostics, SeverityNames) {
>   EXPECT_STREQ(fg::to_string(fg::Severity::Info), "info");
>   EXPECT_STREQ(fg::to_string(fg::Severity::Warning), "warning");
>   EXPECT_STREQ(fg::to_string(fg::Severity::Error), "error");
> }
>
> TEST(JobContext, NullContextNeverCancels) {
>   fg::JobContext& job = fg::null_job_context();
>   job.report("anything", 0.5);
>   EXPECT_FALSE(job.cancelled());
> }
>
> TEST(ByteSource, MemorySource) {
>   fg::io::MemorySource src("label", "0123456789");
>   EXPECT_EQ(src.name(), "label");
>   EXPECT_EQ(src.size(), 10u);
>   char buf[4] = {};
>   EXPECT_EQ(src.read_at(8, buf), 2u);
>   EXPECT_EQ(std::string(buf, 2), "89");
>   EXPECT_EQ(src.read_at(10, buf), 0u);
>   EXPECT_EQ(src.read_at(1000, buf), 0u);
>   std::string all;
>   EXPECT_TRUE(fg::io::read_all(src, 10, all));
>   EXPECT_EQ(all, "0123456789");
>   EXPECT_FALSE(fg::io::read_all(src, 9, all));  // over the limit
>   EXPECT_TRUE(all.empty());
> }
>
> TEST(ByteSource, FileSource) {
>   const std::string path = testing::TempDir() + "fg_core_test_source.bin";
>   std::string content;
>   for (int i = 0; i < 100000; ++i) content.push_back(static_cast<char>(i * 31 + 7));
>   {
>     std::FILE* f = nullptr;
> #ifdef _WIN32
>     ASSERT_EQ(fopen_s(&f, path.c_str(), "wb"), 0);
> #else
>     f = std::fopen(path.c_str(), "wb");
>     ASSERT_NE(f, nullptr);
> #endif
>     ASSERT_EQ(std::fwrite(content.data(), 1, content.size(), f), content.size());
>     std::fclose(f);
>   }
>   {
>     fg::io::FileSource src(path);
>     ASSERT_TRUE(src.ok());
>     EXPECT_EQ(src.size(), content.size());
>     std::string all;
>     ASSERT_TRUE(fg::io::read_all(src, 1u << 20, all));
>     EXPECT_EQ(all, content);
>     char buf[3] = {};
>     EXPECT_EQ(src.read_at(99999, buf), 1u);
>     EXPECT_EQ(buf[0], content[99999]);
>   }
>   std::remove(path.c_str());
>
>   fg::io::FileSource missing(path + ".does-not-exist");
>   EXPECT_FALSE(missing.ok());
>   EXPECT_EQ(missing.size(), 0u);
>   std::string all;
>   EXPECT_TRUE(fg::io::read_all(missing, 10, all));  // zero bytes: nothing to read
>   EXPECT_TRUE(all.empty());
> }
>
> TEST(ByteSource, BaseName) {
>   EXPECT_EQ(fg::io::base_name("C:\\parts\\bracket.stp"), "bracket.stp");
>   EXPECT_EQ(fg::io::base_name("/home/x/bracket.stp"), "bracket.stp");
>   EXPECT_EQ(fg::io::base_name("bracket.stp"), "bracket.stp");
>   EXPECT_EQ(fg::io::base_name("dir/"), "");
> }
>
> TEST(BrepModel, KindNamesAndExactness) {
>   using fg::brep::CurveKind;
>   using fg::brep::SurfaceKind;
>   EXPECT_STREQ(fg::brep::to_string(SurfaceKind::Torus), "torus");
>   EXPECT_STREQ(fg::brep::to_string(CurveKind::Ellipse), "ellipse");
>   EXPECT_TRUE(fg::brep::is_exact(SurfaceKind::Plane));
>   EXPECT_TRUE(fg::brep::is_exact(SurfaceKind::Torus));
>   EXPECT_FALSE(fg::brep::is_exact(SurfaceKind::BSpline));
>   EXPECT_FALSE(fg::brep::is_exact(SurfaceKind::Unsupported));
>   EXPECT_TRUE(fg::brep::is_exact(CurveKind::Ellipse));
>   EXPECT_FALSE(fg::brep::is_exact(CurveKind::BSpline));
>
>   fg::brep::Model m;
>   m.surfaces.emplace_back().kind = SurfaceKind::Plane;
>   m.surfaces.emplace_back().kind = SurfaceKind::BSpline;
>   m.curves.push_back({CurveKind::Line, {}, {}, fg::brep::kNoIndex, {}});
>   m.curves.push_back({CurveKind::BSpline, {}, {}, fg::brep::kNoIndex, {}});
>   m.edges.push_back({0, 0, 1, 0.0, 1.0, true, {}});
>   m.edges.push_back({1, 0, 1, 0.0, 0.0, true, {}});
>   fg::brep::Face f;
>   f.surface = 0;
>   f.loops.push_back({{{0, false}}, fg::brep::kNoIndex});
>   EXPECT_TRUE(fg::brep::is_exact(m, f));
>   f.loops[0].coedges.push_back({1, true});  // an edge on a B-spline curve without its numbers
>   EXPECT_FALSE(fg::brep::is_exact(m, f));
>   m.splines.push_back({3, {}, {}, {}});  // with them
>   m.curves[1].spline = 0;
>   EXPECT_TRUE(fg::brep::is_exact(m, f));
>   m.splines[0].degree = fg::brep::kMaxCurveDegree + 1;  // of a degree that is not evaluated
>   EXPECT_FALSE(fg::brep::is_exact(m, f));
>   m.curves[1].kind = CurveKind::Hyperbola;
>   EXPECT_TRUE(fg::brep::is_exact(m, f));
>   m.curves[1].kind = CurveKind::Parabola;
>   EXPECT_TRUE(fg::brep::is_exact(m, f));
>   m.curves[1].kind = CurveKind::Unsupported;
>   EXPECT_FALSE(fg::brep::is_exact(m, f));
>   EXPECT_STREQ(fg::brep::to_string(CurveKind::Hyperbola), "hyperbola");
>   EXPECT_STREQ(fg::brep::to_string(CurveKind::Parabola), "parabola");
>   EXPECT_TRUE(fg::brep::is_conic(CurveKind::Parabola));
>   EXPECT_FALSE(fg::brep::is_conic(CurveKind::BSpline));
>   EXPECT_FALSE(fg::brep::is_exact(CurveKind::Hyperbola));
>   f.loops[0].coedges.pop_back();
>   f.surface = 1;
>   EXPECT_FALSE(fg::brep::is_exact(m, f));
>   f.surface = 0;
>   f.complete = false;
>   EXPECT_FALSE(fg::brep::is_exact(m, f));
> }
>
> // The content hash that names a blob kept outside the graph. The expected values are the
> // examples of the standard (FIPS 180-4) and digests made with Python's hashlib.
> std::span<const std::uint8_t> bytes_of(const std::string& s) {
>   return {reinterpret_cast<const std::uint8_t*>(s.data()), s.size()};
> }
>
> TEST(Sha256, StandardExamples) {
>   EXPECT_EQ(fg::to_hex(fg::sha256(bytes_of(""))),
>             "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
>   EXPECT_EQ(fg::to_hex(fg::sha256(bytes_of("abc"))),
>             "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
>   EXPECT_EQ(
>       fg::to_hex(fg::sha256(bytes_of("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq"))),
>       "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1");
>   EXPECT_EQ(fg::to_hex(fg::sha256(bytes_of(std::string(1000000, 'a')))),
>             "cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0");
> }
>
> TEST(Sha256, EveryLengthAroundABlockAndEveryWayOfFeedingIt) {
>   std::string data(1000, '\0');
>   for (std::size_t i = 0; i < data.size(); ++i) {
>     data[i] = static_cast<char>((i * 131 + 89) % 251);
>   }
>   // Lengths where the padding changes shape: 55 fits with its length in one block, 56 does not.
>   EXPECT_EQ(fg::to_hex(fg::sha256(bytes_of(data.substr(0, 55)))),
>             "e8296aebb70900b1ef7938f8df63253deb7ccc0f66cca2016a6259b5e75e55a5");
>   EXPECT_EQ(fg::to_hex(fg::sha256(bytes_of(data.substr(0, 56)))),
>             "2d79d37c54f983d58660e4f733e1cb63c01112fb2c06ecf39a4b169462552b80");
>   EXPECT_EQ(fg::to_hex(fg::sha256(bytes_of(data.substr(0, 64)))),
>             "0a2facf8ddb502368710385a0f4ea853e906798b46449c8340fcb438938691b7");
>   const std::string whole = "8549331a358f99ce4f1d3749f3626beba27304b650ae1d0391f59e366961b41a";
>   EXPECT_EQ(fg::to_hex(fg::sha256(bytes_of(data))), whole);
>   // Fed in pieces of any size, the digest is the same.
>   for (const std::size_t piece : {1U, 3U, 63U, 64U, 65U, 127U, 999U}) {
>     fg::Sha256 h;
>     for (std::size_t at = 0; at < data.size(); at += piece) {
>       h.update(bytes_of(data.substr(at, piece)));
>     }
>     EXPECT_EQ(fg::to_hex(h.finish()), whole) << "pieces of " << piece;
>   }
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[TEST()_29]] - `contains` [EXTRACTED]
- [[brepmodel.h]] - `imports` [EXTRACTED]
- [[bytes_of()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[diagnostic.h]] - `imports` [EXTRACTED]
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report, CLI, interval, primitive, graph, compile, evaluator, kernel, face set, solid leaf, assembly, determinism, s_6b2dce06]] - `references` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[random_vec()]] - `contains` [EXTRACTED]
- [[sha256.h]] - `imports` [EXTRACTED]
- [[source.h]] - `imports` [EXTRACTED]
- [[span_33]] - `imports` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[uniform()_1]] - `contains` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_284