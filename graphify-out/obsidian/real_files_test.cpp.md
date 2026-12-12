---
source_file: "tests/real_files_test.cpp"
type: "code"
community: "Community 327"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_327
---

# real_files_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/real_files_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/real_files_test.cpp) · 712 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-09 · `9511bdf3d` · The fingerprint covers freeform faces (viewer fixes, item 6)
- 2026-12-09 · `442bf44c0` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-06 · `321c07f86` · tests: real files report why faces are not evaluated and a second widest bound
- 2026-12-05 · `2a15449e4` · tests: real files in two tiers, and one failure for each file where the signs disagree
- 2026-12-05 · `002511fa1` · tests: real files, the sign against rays and the statuses measured
- 2026-12-03 · `1f4a21ed9` · P1: inspection report, engine facade, fg inspect and fg view
- 2026-12-03 · `104182317` · P1: exchange-file test on the real sample files

Opening comment:

```cpp
// Real STEP files. Everything under samples/ is read, whatever it is. The folder is never
// committed (docs/DECISIONS.md, P9), so these tests skip themselves when it holds no STEP file.
//
// The quick tier reads at most 100 files of each top folder, evenly spaced through its sorted
// names, so that a large set of files does not slow every run. FG_TEST_TIER=full reads them all.
```

> [!abstract]- Full source (712 lines)
> ```cpp
> // Real STEP files. Everything under samples/ is read, whatever it is. The folder is never
> // committed (docs/DECISIONS.md, P9), so these tests skip themselves when it holds no STEP file.
> //
> // The quick tier reads at most 100 files of each top folder, evenly spaced through its sorted
> // names, so that a large set of files does not slow every run. FG_TEST_TIER=full reads them all.
> #include <algorithm>
> #include <chrono>
> #include <cmath>
> #include <cstdio>
> #include <cstdlib>
> #include <filesystem>
> #include <map>
> #include <memory>
> #include <random>
> #include <set>
> #include <sstream>
> #include <string>
> #include <system_error>
> #include <thread>
> #include <vector>
>
> #include <gtest/gtest.h>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/brep/brick_kernel.h"
> #include "fieldgeom/brep/bricks.h"
> #include "fieldgeom/brep/check.h"
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/brep/fingerprint.h"
> #include "fieldgeom/brep/tessellate.h"
> #include "fieldgeom/core/diagnostic.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/feature/recognise.h"
> #include "fieldgeom/io/report.h"
> #include "fieldgeom/io/source.h"
> #include "fieldgeom/step/part21.h"
>
> #include "brep_support.h"
>
> namespace {
>
> namespace fs = std::filesystem;
>
> constexpr std::size_t kQuickFiles = 100;
>
> std::string top_folder(const fs::path& path) {
>   const fs::path relative = path.lexically_relative(FG_SAMPLES_DIR);
>   return relative.has_parent_path() ? relative.begin()->string() : "(top)";
> }
>
> std::vector<fs::path> sample_files() {
>   std::vector<fs::path> files;
>   std::error_code ec;
>   const fs::path root = FG_SAMPLES_DIR;
>   if (!fs::is_directory(root, ec)) return files;
>   for (fs::recursive_directory_iterator it(root, ec), end; !ec && it != end; it.increment(ec)) {
>     if (!it->is_regular_file(ec)) continue;
>     std::string ext = it->path().extension().string();
>     for (char& c : ext) c = (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
>     if (ext == ".stp" || ext == ".step" || ext == ".p21") files.push_back(it->path());
>   }
>   std::sort(files.begin(), files.end());
>   if (fg::test::full_tier()) return files;
>   std::map<std::string, std::vector<fs::path>> folders;
>   for (const fs::path& path : files) folders[top_folder(path)].push_back(path);
>   files.clear();
>   for (const auto& [name, all] : folders) {
>     const std::size_t n = all.size();
>     for (std::size_t k = 0; k < std::min(n, kQuickFiles); ++k) {
>       files.push_back(all[n <= kQuickFiles ? k : k * n / kQuickFiles]);
>     }
>   }
>   std::sort(files.begin(), files.end());
>   return files;
> }
>
> TEST(RealFiles, ExchangeFileLayer) {
>   const auto files = sample_files();
>   if (files.empty()) GTEST_SKIP() << "no STEP files under samples/";
>   for (const fs::path& path : files) {
>     SCOPED_TRACE(path.string());
>     fg::io::FileSource source(path.string());
>     ASSERT_TRUE(source.ok());
>     std::string bytes;
>     ASSERT_TRUE(fg::io::read_all(source, 1ull << 31, bytes));
>     fg::Diagnostics diags;
>     const auto t0 = std::chrono::steady_clock::now();
>     const auto file = fg::step::parse_exchange_file(bytes, diags, fg::null_job_context());
>     const double seconds =
>         std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
>     std::string codes;
>     for (const auto& c : diags.by_code()) {
>       codes += " " + c.code + "=" + std::to_string(c.total);
>     }
>     std::printf("[ measured ] %-44s %8.2f MB %8zu instances %6.3f s%s\n",
>                 std::string(fg::io::base_name(source.name())).c_str(),
>                 static_cast<double>(bytes.size()) / 1e6, file.instances.size(), seconds,
>                 codes.c_str());
>     EXPECT_TRUE(file.is_step);
>     EXPECT_TRUE(file.complete);
>     // These files come from released CAD systems: the text layer must take all of them whole.
>     EXPECT_EQ(diags.count("step.syntax"), 0u);
>     EXPECT_EQ(diags.count("step.truncated"), 0u);
>     EXPECT_EQ(diags.count("step.duplicate_id"), 0u);
>     for (const auto& d : diags.items()) {
>       if (d.severity != fg::Severity::Info) {
>         std::printf("             %s line %u: %s\n", d.code.c_str(), d.line, d.message.c_str());
>       }
>     }
>   }
> }
>
> // P1 criterion 12: every file is read to the end through the engine, as a client reads it,
> // without a crash or a hang, and every instance in it is accounted for (criterion 7). What the
> // reader made of each file is printed: the P1 report quotes these lines.
> TEST(RealFiles, WholeImport) {
>   const auto files = sample_files();
>   if (files.empty()) GTEST_SKIP() << "no STEP files under samples/";
>   const auto engine = fg::api::Engine::create();
>   std::uint64_t solids = 0, closed = 0, edges = 0, not_drawn = 0, errors = 0;
>   double slowest = 0.0;
>   for (const fs::path& path : files) {
>     SCOPED_TRACE(path.string());
>     const auto t0 = std::chrono::steady_clock::now();
>     const auto job = engine->import_file(path.string());
>     ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded) << job->failure();
>     const fg::io::ImportResult& r = job->result();
>     const fg::io::ModelExtent extent = fg::io::measure(r);
>     const double seconds =
>         std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
>     slowest = std::max(slowest, seconds);
>     EXPECT_LT(seconds, 60.0) << "reading took far longer than a file of this size should";
>
>     // Nothing is skipped silently: every instance is read, ignored by a rule, or reported.
>     const fg::io::Accounting& a = r.accounting;
>     EXPECT_GT(a.instances, 0u);
>     EXPECT_EQ(a.instances, a.used + a.ignored + a.reported);
>     fg::io::Accounting sum;
>     for (const fg::io::CensusEntry& c : r.census) {
>       EXPECT_EQ(c.count, c.used + c.ignored + c.reported) << c.type;
>       sum.instances += c.count;
>       sum.used += c.used;
>       sum.ignored += c.ignored;
>       sum.reported += c.reported;
>     }
>     EXPECT_EQ(sum.instances, a.instances);
>     EXPECT_EQ(sum.used, a.used);
>     EXPECT_EQ(sum.ignored, a.ignored);
>     EXPECT_EQ(sum.reported, a.reported);
>
>     // Every solid can be measured, and every edge is drawn or counted as not drawn.
>     std::uint64_t file_solids = 0, file_closed = 0, file_edges = 0, file_not_drawn = 0;
>     std::vector<fg::Vec3> points;
>     for (std::size_t p = 0; p < r.parts.size(); ++p) {
>       const fg::brep::Model& m = r.parts[p].model;
>       ASSERT_EQ(extent.solids[p].size(), m.solids.size());
>       for (std::size_t s = 0; s < m.solids.size(); ++s) {
>         ++file_solids;
>         const fg::brep::Extent& box = extent.solids[p][s];
>         if (box.valid) {
>           for (const double v :
>                {box.min.x, box.min.y, box.min.z, box.max.x, box.max.y, box.max.z}) {
>             EXPECT_TRUE(std::isfinite(v));
>           }
>         }
>         const bool is_closed = s < r.parts[p].check.solids.size() &&
>                                std::all_of(r.parts[p].check.solids[s].shells.begin(),
>                                            r.parts[p].check.solids[s].shells.end(),
>                                            [](const fg::brep::ShellCheck& c) { return c.closed; });
>         file_closed += is_closed ? 1 : 0;
>       }
>       for (const fg::brep::Edge& e : m.edges) {
>         points.clear();
>         ++file_edges;
>         if (!fg::brep::edge_polyline(m, e, 0.01, points)) {
>           ++file_not_drawn;
>           EXPECT_TRUE(points.empty());
>         } else {
>           EXPECT_GE(points.size(), 2u);
>         }
>       }
>     }
>     std::printf(
>         "[ measured ] %-44s %2zu parts %3llu solids (%llu closed) %5llu edges "
>         "(%llu not drawn) %llu errors %4llu warnings %6.3f s\n",
>         std::string(fg::io::base_name(path.string())).c_str(), r.parts.size(),
>         static_cast<unsigned long long>(file_solids), static_cast<unsigned long long>(file_closed),
>         static_cast<unsigned long long>(file_edges),
>         static_cast<unsigned long long>(file_not_drawn),
>         static_cast<unsigned long long>(r.diagnostics.total(fg::Severity::Error)),
>         static_cast<unsigned long long>(r.diagnostics.total(fg::Severity::Warning)), seconds);
>     solids += file_solids;
>     closed += file_closed;
>     edges += file_edges;
>     not_drawn += file_not_drawn;
>     errors += r.diagnostics.total(fg::Severity::Error);
>   }
>   std::printf(
>       "[ measured ] %zu files: %llu solids, %llu closed, %llu edges, %llu not drawn, "
>       "%llu errors, slowest file %.3f s (read and measured)\n",
>       files.size(), static_cast<unsigned long long>(solids),
>       static_cast<unsigned long long>(closed), static_cast<unsigned long long>(edges),
>       static_cast<unsigned long long>(not_drawn), static_cast<unsigned long long>(errors), slowest);
> }
>
> // P2 criterion 22: on real exporter output the sign found from the nearest face, edge or vertex
> // agrees with the sign found by counting crossings along rays, which uses no face normal. The
> // shares of certified, bound-only and unknown results are measured over each model's field.
> //
> // One line is printed per folder under samples/, never per file: the folder of the user's own
> // files is private (docs/DECISIONS.md, U16), and a line of totals says nothing about a part.
> TEST(RealFiles, TheSignAgreesWithRaysAndTheStatusesAreMeasured) {
>   const auto files = sample_files();
>   if (files.empty()) GTEST_SKIP() << "no STEP files under samples/";
>   const bool full = fg::test::full_tier();
>   const int per_solid = full ? 2000 : 150;
>   const int per_field = full ? 4000 : 300;
>   constexpr std::uint64_t kSeed = 0x5eed'f11e;
>
>   struct Folder {
>     std::uint64_t files = 0, solids = 0, answerable = 0, exact = 0;
>     std::uint64_t compared = 0, disagree = 0, rays_undecided = 0, by_rays = 0;
>     std::uint64_t certified = 0, bound_only = 0, unknown = 0, no_field = 0;
>     double widest = 0.0;
>     // The widest bound among the certified points whose side is known too. A point can be
>     // certified with the side open: then only "no farther than this from the surface" is known,
>     // and the bound is that distance.
>     double widest_sided = 0.0;
>     double seconds = 0.0;
>     // Why faces are not evaluated, in the face set's own words, and how many faces each reason
>     // holds back.
>     std::map<std::string, std::uint64_t> reasons;
>   };
>   std::map<std::string, Folder> folders;
>   fg::api::EngineConfig config;
>   config.threads = std::max(1U, std::thread::hardware_concurrency());
>   const auto engine = fg::api::Engine::create(config);
>   std::uint64_t disagreements = 0;
>   int files_shown = 0;
>
>   for (const fs::path& path : files) {
>     SCOPED_TRACE(path.string());
>     Folder& f = folders[top_folder(path)];
>     ++f.files;
>     const auto t0 = std::chrono::steady_clock::now();
>     const auto job = engine->load_file(path.string());
>     ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded) << job->failure();
>     const std::shared_ptr<const fg::api::Scene> scene = job->scene();
>     ASSERT_NE(scene, nullptr);
>
>     // Criterion 33: which reasons keep faces from being evaluated. The scene keeps the words of
>     // 50 faces a file, so each solid is prepared once more here, with room for every face.
>     for (const fg::api::SceneSolid& solid : scene->solids) {
>       const fg::io::Part& part = scene->import.parts[solid.part];
>       const double tolerance = solid.solid < part.check.solids.size()
>                                    ? part.check.solids[solid.solid].measured_tolerance
>                                    : part.check.measured_tolerance;
>       fg::Diagnostics all(std::size_t{1} << 24);
>       const auto again = fg::brep::FaceSet::build(part.model, solid.solid, tolerance, all);
>       EXPECT_EQ(again->info().bound_only, solid.set->info().bound_only);
>       EXPECT_EQ(again->info().unbounded, solid.set->info().unbounded);
>       std::uint64_t told = 0;
>       for (const fg::Diagnostic& d : all.items()) {
>         if (d.code != "face_set.bound_only" && d.code != "face_set.unbounded") continue;
>         ++told;
>         // "face #12 cannot be evaluated: why" and "face #12 cannot be evaluated (why) and ...".
>         std::string why = d.message;
>         const std::size_t start = why.find("cannot be evaluated");
>         if (start != std::string::npos) why = why.substr(start + 19);
>         if (why.rfind(": ", 0) == 0) why = why.substr(2);
>         if (why.rfind(" (", 0) == 0) why = why.substr(2, why.find(") and nothing") - 2);
>         ++f.reasons[why];
>       }
>       // Never fail silently: every face that is not evaluated has its reason in words.
>       EXPECT_EQ(told, again->info().bound_only + again->info().unbounded);
>     }
>
>     // Each solid by itself: the two ways of finding the sign.
>     const std::uint64_t disagree_before = f.disagree;
>     std::string first;
>     std::mt19937_64 rng(kSeed);
>     std::uniform_real_distribution<double> unit(-1.0, 1.0);
>     for (const fg::api::SceneSolid& solid : scene->solids) {
>       ++f.solids;
>       const fg::brep::FaceSetInfo& info = solid.set->info();
>       if (!info.closed || info.unbounded != 0) continue;
>       ++f.answerable;
>       f.exact += info.bound_only == 0 ? 1 : 0;
>       const fg::Vec3 centre = 0.5 * (info.bounds.lo + info.bounds.hi);
>       const fg::Vec3 half = info.bounds.hi - centre;
>       for (int i = 0; i < per_solid; ++i) {
>         const fg::Vec3 p = centre + fg::Vec3{1.2 * half.x * unit(rng), 1.2 * half.y * unit(rng),
>                                              1.2 * half.z * unit(rng)};
>         const fg::brep::FaceSetSample s = solid.set->eval(p);
>         // Away from faces that are not evaluated, and off the surface.
>         if (!s.lower_ok || !s.upper_ok || s.value.contains(0.0)) continue;
>         f.by_rays += s.sign_by == fg::brep::SignBy::Rays ? 1 : 0;
>         const fg::brep::Tri rays = solid.set->inside_by_rays(p);
>         if (rays == fg::brep::Tri::Maybe) {
>           ++f.rays_undecided;
>           continue;
>         }
>         ++f.compared;
>         const bool inside = s.value.hi() < 0.0;
>         if (inside != (rays == fg::brep::Tri::Yes)) {
>           ++disagreements;
>           if (++f.disagree == disagree_before + 1) {
>             std::ostringstream text;
>             text << "solid " << solid.solid << " of part " << solid.part << " at (" << p.x << ", "
>                  << p.y << ", " << p.z << "): the nearest feature says "
>                  << (inside ? "inside" : "outside") << ", the rays say the opposite";
>             first = text.str();
>           }
>         }
>       }
>     }
>     // One failure for each file, with its count, so that one bad file does not hide the others.
>     // It is a failure and not a measured line: no line is printed for a file that passes (F15).
>     if (f.disagree != disagree_before && ++files_shown <= 25) {
>       ADD_FAILURE() << (f.disagree - disagree_before) << " points disagree. The first: " << first;
>     }
>
>     // The whole model: how much of its field is certified.
>     const fg::compile::Program* program = scene->program.get();
>     const bool has_box = program != nullptr && std::isfinite(program->bounds.lo.x) &&
>                          std::isfinite(program->bounds.hi.x);
>     if (!has_box) {
>       ++f.no_field;
>     } else {
>       const fg::Vec3 centre = 0.5 * (program->bounds.lo + program->bounds.hi);
>       const fg::Vec3 half = program->bounds.hi - centre;
>       std::vector<fg::Vec3> points;
>       for (int i = 0; i < per_field; ++i) {
>         points.push_back(centre + fg::Vec3{2 * half.x * unit(rng), 2 * half.y * unit(rng),
>                                            2 * half.z * unit(rng)});
>       }
>       const auto eval = engine->evaluate(scene, points);
>       ASSERT_EQ(eval->wait(), fg::api::JobState::Succeeded) << eval->failure();
>       for (const fg::eval::Sample& s : eval->samples()) {
>         if (s.status == fg::eval::Status::Certified) {
>           ++f.certified;
>           f.widest = std::max(f.widest, s.error_bound);
>           if (std::abs(s.value) > s.error_bound) {
>             f.widest_sided = std::max(f.widest_sided, s.error_bound);
>           }
>           EXPECT_TRUE(std::isfinite(s.error_bound));
>         } else if (s.status == fg::eval::Status::BoundOnly) {
>           ++f.bound_only;
>         } else {
>           ++f.unknown;
>         }
>       }
>     }
>     f.seconds += std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
>   }
>
>   for (const auto& [name, f] : folders) {
>     const double total = static_cast<double>(f.certified + f.bound_only + f.unknown);
>     const auto share = [&](std::uint64_t n) { return total > 0 ? 100.0 * n / total : 0.0; };
>     std::printf(
>         "[ measured ] folder %s: %llu files, %llu solids (%llu answerable, %llu of them exact); "
>         "sign: %llu points compared, %llu disagree, %llu rays undecided, %llu signed by rays; "
>         "field: %.1f%% certified, %.1f%% bound-only, %.1f%% unknown of %.0f points, widest "
>         "certified bound %.3g mm (%.3g mm where the side is known too), %llu files without a "
>         "field box; %.1f s\n",
>         name.c_str(), static_cast<unsigned long long>(f.files),
>         static_cast<unsigned long long>(f.solids), static_cast<unsigned long long>(f.answerable),
>         static_cast<unsigned long long>(f.exact), static_cast<unsigned long long>(f.compared),
>         static_cast<unsigned long long>(f.disagree),
>         static_cast<unsigned long long>(f.rays_undecided),
>         static_cast<unsigned long long>(f.by_rays), share(f.certified), share(f.bound_only),
>         share(f.unknown), total, f.widest, f.widest_sided,
>         static_cast<unsigned long long>(f.no_field), f.seconds);
>     std::string why;
>     for (const auto& [reason, faces] : f.reasons) {
>       why += (why.empty() ? "" : "; ") + std::to_string(faces) + " " + reason;
>     }
>     std::printf("[ measured ] folder %s: faces not evaluated, by reason: %s\n", name.c_str(),
>                 why.empty() ? "none" : why.c_str());
>   }
>   if (!full) {
>     std::printf("[ measured ] quick tier: at most %zu files of each folder\n", kQuickFiles);
>   }
>   EXPECT_EQ(disagreements, 0u);
> }
>
> // plans/VIEWER_FIXES.md, item 5, mark E3 on public files: on the files of samples/benchcad (100
> // of them in the quick tier), every exact solid of planes, cylinders and cones, which a brute-force
> // search can sample without a twin, is asked by the reference and by the bricks (the bits the card
> // gives). With the gaps that can matter at each point no answer may miss the brute-force distance
> // where it does not miss it with the gaps of the whole solid too: those misses come from the
> // samples, and are counted apart. One line of totals is printed, never a line per file.
> TEST(RealFiles, ABoundForEachPlaceHoldsOnPublicParts) {
>   std::vector<fs::path> files;
>   for (const fs::path& path : sample_files()) {
>     if (top_folder(path) == "benchcad") files.push_back(path);
>   }
>   if (files.empty()) GTEST_SKIP() << "no STEP files under samples/benchcad";
>   constexpr std::uint64_t kSeed = 0x5eed'e3e3;
>   const int per_solid = fg::test::full_tier() ? 2000 : 200;
>   fg::api::EngineConfig config;
>   config.threads = 4;
>   const auto engine = fg::api::Engine::create(config);
>   std::uint64_t solids = 0, points = 0, narrower = 0, missed = 0, missed_whole = 0;
>   std::uint64_t bricks_points = 0, bricks_missed = 0, bricks_missed_whole = 0;
>   double most_narrower = 0.0;
>   for (const fs::path& path : files) {
>     const auto job = engine->load_file(path.string());
>     ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded) << job->failure();
>     const std::shared_ptr<const fg::api::Scene> scene = job->scene();
>     for (const fg::api::SceneSolid& solid : scene->solids) {
>       const fg::brep::FaceSetInfo& info = solid.set->info();
>       const fg::brep::Model& m = scene->import.parts[solid.part].model;
>       if (!info.closed || info.unbounded != 0 || info.bound_only != 0 || info.crossing ||
>           info.faces > 200) {
>         continue;
>       }
>       bool plain = true;
>       for (const fg::brep::Shell& shell : m.solids[solid.solid].shells) {
>         for (const std::uint32_t f : shell.faces) {
>           const fg::brep::SurfaceKind k = m.surfaces[m.faces[f].surface].kind;
>           plain =
>               plain && (k == fg::brep::SurfaceKind::Plane || k == fg::brep::SurfaceKind::Cylinder ||
>                         k == fg::brep::SurfaceKind::Cone);
>         }
>       }
>       if (!plain) continue;
>       ++solids;
>       const fg::test::FaceCloud cloud = fg::test::face_cloud(m, solid.solid, {}, 24);
>       if (cloud.points.empty()) continue;
>       const auto brute = [&](const fg::Vec3& p) {
>         double least = 1e300;
>         for (const fg::test::FacePoint& fp : cloud.points) {
>           least = std::min(least, fg::dot(p - fp.point, p - fp.point));
>         }
>         return std::sqrt(least);
>       };
>       const auto misses = [&](double lo, double hi, double d) {
>         return lo > d + 1e-9 || hi < d - cloud.cover - 1e-9;
>       };
>       std::mt19937_64 rng(kSeed + solids);
>       const std::vector<fg::Vec3> asked =
>           fg::test::solid_points(m, cloud, info.bounds, rng, per_solid);
>       std::vector<double> truth(asked.size());
>       for (std::size_t i = 0; i < asked.size(); ++i) {
>         truth[i] = brute(asked[i]);
>         const fg::brep::FaceSetSample s = solid.set->eval(asked[i]);
>         const fg::brep::FaceSetSample w = solid.set->eval(asked[i], {true, false, true, false});
>         if (!s.lower_ok || !s.upper_ok) continue;
>         ++points;
>         const fg::Interval size = fg::abs(s.value);
>         const fg::Interval was = fg::abs(w.value);
>         const bool miss = misses(size.lo(), size.hi(), truth[i]);
>         const bool miss_whole = misses(was.lo(), was.hi(), truth[i]);
>         missed += miss && !miss_whole ? 1 : 0;
>         missed_whole += miss_whole ? 1 : 0;
>         const double less = w.value.rad() - s.value.rad();
>         narrower += less > 1e-12 ? 1 : 0;
>         most_narrower = std::max(most_narrower, less);
>       }
>       fg::brep::BrickOptions options;
>       options.threads = 4;
>       const std::shared_ptr<const fg::brep::Bricks> bricks =
>           fg::brep::build_bricks(solid.set, options);
>       if (bricks == nullptr) continue;
>       std::vector<fg::brep::brick::Answer> answers(asked.size());
>       fg::brep::evaluate(*bricks, asked, answers, 4);
>       for (std::size_t i = 0; i < asked.size(); ++i) {
>         const fg::brep::brick::Answer& a = answers[i];
>         if (a.state != fg::brep::brick::kCertified) continue;
>         ++bricks_points;
>         const double size = std::fabs(static_cast<double>(a.value));
>         const double here = a.bound + solid.set->gaps_near(asked[i], size + a.bound);
>         const double whole = a.bound + bricks->slack;
>         const bool miss = misses(size - here, size + here, truth[i]);
>         const bool miss_whole = misses(size - whole, size + whole, truth[i]);
>         bricks_missed += miss && !miss_whole ? 1 : 0;
>         bricks_missed_whole += miss_whole ? 1 : 0;
>       }
>     }
>   }
>   std::printf(
>       "[ measured ] E3 on %zu public files: %llu solids of planes, cylinders and cones. Reference: "
>       "%llu points, %llu missed with the gaps of the place only, %llu missed with the gaps of the "
>       "whole solid too; %llu bounds narrower, by up to %.3g mm. Bricks: %llu points, %llu missed "
>       "with the gaps of the place only, %llu with those of the whole solid too\n",
>       files.size(), static_cast<unsigned long long>(solids),
>       static_cast<unsigned long long>(points), static_cast<unsigned long long>(missed),
>       static_cast<unsigned long long>(missed_whole), static_cast<unsigned long long>(narrower),
>       most_narrower, static_cast<unsigned long long>(bricks_points),
>       static_cast<unsigned long long>(bricks_missed),
>       static_cast<unsigned long long>(bricks_missed_whole));
>   EXPECT_EQ(missed, 0U);
>   EXPECT_EQ(bricks_missed, 0U);
> }
>
> // plans/VIEWER_FIXES.md, item 6, on public files. Of the solids of samples/benchcad with a freeform
> // face, every one that is closed and has all its faces evaluated gets a full code. On the first 10
> // of those with at most 300 faces, in the order of the names: 20 moves each keep the code; every
> // control point (at most 40 a solid) moved by 0.001 mm changes it; and the equation, read back,
> // gives the engine's distances within both stated bounds and 0.000001 mm more (the text gives
> // places to that) at 1,000 points. One line of totals, never a line per file.
> TEST(RealFiles, FreeformPublicPartsHaveAFullFingerprint) {
>   // Few of these files have freeform faces: all of them are read, in order, until 10 are found.
>   std::vector<fs::path> files;
>   std::error_code ec;
>   const fs::path root = fs::path(FG_SAMPLES_DIR) / "benchcad";
>   for (fs::recursive_directory_iterator it(root, ec), end; !ec && it != end; it.increment(ec)) {
>     const std::string ext = it->path().extension().string();
>     if (it->is_regular_file(ec) && (ext == ".step" || ext == ".stp")) files.push_back(it->path());
>   }
>   std::sort(files.begin(), files.end());
>   if (files.empty()) GTEST_SKIP() << "no STEP files under samples/benchcad";
>   std::size_t read_files = 0;
>   namespace brep = fg::brep;
>   constexpr double kChange = 0.001;
>   constexpr double kText = 1e-6;
>   std::mt19937_64 rng(0x5eed'f6f6);
>   const auto any = [&] { return static_cast<double>(rng() >> 11) * 0x1.0p-52 - 1.0; };
>   const auto place = [&] {
>     fg::Frame3 f;
>     double skew = 0.0;
>     while (!fg::make_frame({1000.0 * any(), 1000.0 * any(), 1000.0 * any()}, {any(), any(), any()},
>                            {any(), any(), any()}, f, skew)) {
>     }
>     return f;
>   };
>   const auto engine = fg::api::Engine::create();
>   std::uint64_t freeform = 0, whole = 0, full = 0, chosen = 0, moves = 0, moved_other = 0;
>   std::uint64_t changes = 0, missed = 0, points = 0, outside = 0, same_back = 0;
>   double worst = 0.0;
>   for (const fs::path& path : files) {
>     if (chosen == 10) break;
>     ++read_files;
>     const auto job = engine->import_file(path.string());
>     ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded) << job->failure();
>     const fg::io::ImportResult& r = job->result();
>     for (const fg::io::Part& part : r.parts) {
>       const brep::Model& m = part.model;
>       for (std::uint32_t solid = 0; solid < m.solids.size(); ++solid) {
>         std::size_t faces = 0;
>         bool any_freeform = false;
>         bool all_told = true;
>         bool closed = true;
>         std::set<std::uint32_t> surfaces;
>         for (const brep::Shell& shell : m.solids[solid].shells) {
>           closed = closed && shell.closed;
>           for (const std::uint32_t f : shell.faces) {
>             ++faces;
>             const brep::Surface& s = m.surfaces[m.faces[f].surface];
>             any_freeform = any_freeform || brep::is_freeform(m, s);
>             all_told = all_told && brep::is_exact(m, m.faces[f]);
>             if (brep::is_freeform(m, s)) surfaces.insert(m.faces[f].surface);
>           }
>         }
>         if (!any_freeform) continue;
>         ++freeform;
>         const brep::Fingerprint print = brep::fingerprint(m, solid);
>         if (!closed || !all_told) continue;
>         ++whole;
>         full += print.complete && !print.code.starts_with("FG1-PART-") ? 1 : 0;
>         if (!print.complete || chosen == 10 || faces > 300) continue;
>         ++chosen;
>         for (int i = 0; i < 20; ++i, ++moves) {
>           const brep::Model there = brep::in_frame(m, solid, place());
>           moved_other += brep::fingerprint(there, 0).code != print.code ? 1 : 0;
>         }
>         // Control points of the surfaces and of the curves they sweep.
>         std::size_t here = 0;
>         for (const std::uint32_t i : surfaces) {
>           const brep::Surface& s = m.surfaces[i];
>           brep::Model c = m;
>           std::vector<fg::Vec3>* list = nullptr;
>           if (s.kind == brep::SurfaceKind::BSpline) {
>             list = &c.spline_surfaces[s.spline].points;
>           } else if (m.curves[s.curve].kind == brep::CurveKind::BSpline) {
>             list = &c.splines[m.curves[s.curve].spline].points;
>           }
>           if (list == nullptr) continue;
>           const fg::Vec3 way = fg::Vec3{any(), any(), any()};
>           for (std::size_t k = 0; k < list->size() && here < 40; k += 1 + list->size() / 8) {
>             const fg::Vec3 was = (*list)[k];
>             (*list)[k] = was + (kChange / fg::norm(way)) * way;
>             ++changes;
>             ++here;
>             missed += brep::fingerprint(c, solid).code == print.code ? 1 : 0;
>             (*list)[k] = was;
>           }
>         }
>         brep::Model read;
>         std::string why;
>         ASSERT_TRUE(brep::read_equation(print.equation, read, why)) << why;
>         fg::Diagnostics about;
>         const brep::ModelCheck check = brep::check(read, -1.0, about);
>         const auto equation =
>             brep::FaceSet::build(read, 0, check.solids[0].measured_tolerance, about);
>         fg::Diagnostics found;
>         const auto reference =
>             brep::FaceSet::build(m, solid, part.check.solids[solid].measured_tolerance, found);
>         same_back += brep::fingerprint(read, 0).code == print.code ? 1 : 0;
>         const fg::Box3 box = reference->info().bounds;
>         const fg::Vec3 size = box.hi - box.lo;
>         for (int i = 0; i < 1000; ++i) {
>           const fg::Vec3 p =
>               0.5 * (box.lo + box.hi) +
>               fg::Vec3{0.8 * size.x * any(), 0.8 * size.y * any(), 0.8 * size.z * any()};
>           const brep::FaceSetSample a = reference->eval(p);
>           const brep::FaceSetSample b = equation->eval(fg::to_local(print.frame, p));
>           if (!(a.lower_ok && a.upper_ok)) continue;
>           ++points;
>           const bool apart = !(b.lower_ok && b.upper_ok) || a.value.lo() > b.value.hi() + kText ||
>                              b.value.lo() - kText > a.value.hi();
>           outside += apart ? 1 : 0;
>           if (b.lower_ok && b.upper_ok) {
>             worst = std::max(worst, std::fabs(a.value.mid() - b.value.mid()));
>           }
>         }
>       }
>     }
>   }
>   std::printf(
>       "[ measured ] item 6 on %zu public files: %llu solids with a freeform face, %llu of them "
>       "closed with every face evaluated, %llu of those with a full code. On %llu solids: %llu "
>       "moves, %llu with another code; %llu control points moved by 0.001 mm, %llu missed; the "
>       "equation at %llu points, %llu outside the stated bounds, largest difference %.3g mm; read "
>       "back, %llu of %llu give the same code\n",
>       read_files, static_cast<unsigned long long>(freeform), static_cast<unsigned long long>(whole),
>       static_cast<unsigned long long>(full), static_cast<unsigned long long>(chosen),
>       static_cast<unsigned long long>(moves), static_cast<unsigned long long>(moved_other),
>       static_cast<unsigned long long>(changes), static_cast<unsigned long long>(missed),
>       static_cast<unsigned long long>(points), static_cast<unsigned long long>(outside), worst,
>       static_cast<unsigned long long>(same_back), static_cast<unsigned long long>(chosen));
>   EXPECT_EQ(full, whole);
>   EXPECT_EQ(chosen, 10U);
>   EXPECT_EQ(moved_other, 0U);
>   EXPECT_GT(changes, 0U);
>   EXPECT_EQ(missed, 0U);
>   EXPECT_EQ(outside, 0U);
> }
>
> // docs/specs/PHASE_1_5.md, mark 123 on public files. Of the files of NIST, STEPcode, SolidCraft
> // and BenchCAD that are on this computer (100 a folder in the quick tier), every solid is read
> // for its round features. Each `recognized` hole and boss is then checked a second way, which
> // uses neither the recogniser nor a face's normal: by counting crossings along rays, the middle of
> // a hole's axis is outside the material and that of a boss is inside. The private folder is not
> // read. One line of totals is printed, never a line per file.
> TEST(RealFiles, RecognizedRoundFeaturesOfPublicPartsPassTheRayCheck) {
>   std::vector<fs::path> files;
>   for (const fs::path& path : sample_files()) {
>     const std::string folder = top_folder(path);
>     if (folder == "benchcad" || folder == "nist" || folder == "solidcraft" ||
>         folder == "stepcode-data") {
>       files.push_back(path);
>     }
>   }
>   if (files.empty()) GTEST_SKIP() << "no public STEP files under samples/";
>   fg::api::EngineConfig config;
>   config.threads = 4;
>   const auto engine = fg::api::Engine::create(config);
>   std::uint64_t read = 0, not_read = 0, solids = 0;
>   std::uint64_t recognized = 0, ambiguous = 0, unsupported = 0;
>   std::uint64_t holes = 0, bosses = 0, checked = 0, no_answer = 0, wrong = 0;
>   for (const fs::path& path : files) {
>     const auto job = engine->load_file(path.string());
>     if (job->wait() != fg::api::JobState::Succeeded || job->scene() == nullptr) {
>       ++not_read;
>       continue;
>     }
>     ++read;
>     const std::shared_ptr<const fg::api::Scene> scene = job->scene();
>     for (const fg::api::SceneSolid& solid : scene->solids) {
>       if (solid.set == nullptr) continue;
>       ++solids;
>       const fg::feature::RoundFeatures found =
>           fg::feature::recognise(scene->import.parts[solid.part].model, solid.solid, *solid.set);
>       for (const fg::feature::RoundFeature& f : found.list) {
>         recognized += f.state == fg::feature::Recognition::Recognized;
>         ambiguous += f.state == fg::feature::Recognition::Ambiguous;
>         unsupported += f.state == fg::feature::Recognition::Unsupported;
>         if (f.state != fg::feature::Recognition::Recognized) continue;
>         const bool hole = f.kind == fg::feature::RoundKind::Hole;
>         const bool boss = f.kind == fg::feature::RoundKind::Boss;
>         if (!hole && !boss) continue;
>         holes += hole;
>         bosses += boss;
>         const fg::brep::Tri inside = solid.set->inside_by_rays(0.5 * (f.from + f.to));
>         if (inside == fg::brep::Tri::Maybe) {
>           ++no_answer;
>           continue;
>         }
>         ++checked;
>         wrong += inside != (f.material ? fg::brep::Tri::Yes : fg::brep::Tri::No);
>       }
>     }
>     engine->forget(scene);
>   }
>   std::printf(
>       "[ measured ] mark 123 on %zu public files: %llu read, %llu not read, %llu solids; round "
>       "walls: %llu recognized, %llu ambiguous, %llu unsupported; of the recognized %llu holes and "
>       "%llu bosses, %llu checked by rays, %llu without an answer from the rays, %llu wrong\n",
>       files.size(), static_cast<unsigned long long>(read),
>       static_cast<unsigned long long>(not_read), static_cast<unsigned long long>(solids),
>       static_cast<unsigned long long>(recognized), static_cast<unsigned long long>(ambiguous),
>       static_cast<unsigned long long>(unsupported), static_cast<unsigned long long>(holes),
>       static_cast<unsigned long long>(bosses), static_cast<unsigned long long>(checked),
>       static_cast<unsigned long long>(no_answer), static_cast<unsigned long long>(wrong));
>   EXPECT_GT(checked, 0U);
>   EXPECT_EQ(wrong, 0U);
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[A7 a closed shell that is not the boundary of a solid (faces cross or overlap) is still answered as certified a known gap, found in three files of the BenchCAD edit set]] - `conceptually_related_to` [INFERRED]
- [[Criterion 33 passes 0 disagreements at 3,158,380 points; certified points on the 1,588 public files from 81.8% to 90.3%, fully certified files from 1,248 to 1,399, none lost]] - `references` [INFERRED]
- [[E12 the test on real files reports two widest bounds of all certified points, and of those whose side is known too]] - `rationale_for` [INFERRED]
- [[E15 the test on real files counts why every face is not evaluated by preparing each solid once more with room for all the words]] - `rationale_for` [INFERRED]
- [[F15 the test on real files prints one line per folder under samples, never a line per file]] - `rationale_for` [INFERRED]
- [[F17 the test on real files reads at most 100 files of each top folder in the quick run and all of them in the full run; a file where the two signs disagree gives one failure with its count]] - `rationale_for` [INFERRED]
- [[Fingerprint_3]] - `imports` [EXTRACTED]
- [[Memory_5]] - `imports` [EXTRACTED]
- [[P1 criterion 12 every real file under samples loads]] - `implements` [INFERRED]
- [[P1.12 real files (37 public files and two of the user's)]] - `implements` [INFERRED]
- [[Process P9 the public sample files are 33 NIST PMI test cases and files from the implementor forum's test rounds]] - `references` [INFERRED]
- [[Real files (criterion 22) 0 disagreements between the sign and the ray count]] - `references` [INFERRED]
- [[TEST()_7]] - `contains` [EXTRACTED]
- [[The tests are told where samples and the test data live]] - `references` [INFERRED]
- [[Why the remaining faces are not evaluated 8,312 for their surface kind, 49 for an open boundary, 6 for a hyperbola that is all but two lines, 2 for an edge without a curve; none only for a B-_707224ab]] - `references` [INFERRED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[brick_kernel.h]] - `imports` [EXTRACTED]
- [[bricks.h]] - `imports` [EXTRACTED]
- [[check_7]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[diagnostic.h]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report, CLI, interval, primitive, graph, compile, evaluator, kernel, face set, solid leaf, assembly, determinism, s_6b2dce06]] - `references` [EXTRACTED]
- [[filesystem]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[map_20]] - `imports` [EXTRACTED]
- [[part21.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[recognise.h]] - `imports` [EXTRACTED]
- [[report.h]] - `imports` [EXTRACTED]
- [[sample_files()]] - `contains` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[set_12]] - `imports` [EXTRACTED]
- [[source.h]] - `imports` [EXTRACTED]
- [[sstream]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[system_error]] - `imports` [EXTRACTED]
- [[tessellate.h]] - `imports` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[top_folder()]] - `contains` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_327