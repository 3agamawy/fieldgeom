---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# service_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/service_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp) · 1,560 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-09 · `20a7aac99` · Engine, fg and the service take --overlap-check all|freeform
- 2026-12-09 · `bc8ab78ba` · service test: keep the answer a pointer points into
- 2026-12-09 · `56949f3df` · engine, service, page: open files share the memory for bricks, and say how much
- 2026-12-09 · `d1fc275f6` · Service: share on the local network with --listen (item 11)
- 2026-12-09 · `8d708072c` · Viewer: a picked face gives the numbers of the file (item 10)
- 2026-12-09 · `2d14c9c46` · Drawing: time each step, an honest bar, a picture on the way
- 2026-12-09 · `442bf44c0` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-08 · `c645b8dea` · service: the engine behind a local web interface, with jobs, probes and comparisons

Opening comment:

```cpp
// The service behind the web viewer, asked over HTTP as the page asks it (docs/specs/P4.md, marks
// 43 and 45 to 48).
```

> [!abstract]- Full source (1,560 lines)
> ```cpp
> // The service behind the web viewer, asked over HTTP as the page asks it (docs/specs/P4.md, marks
> // 43 and 45 to 48).
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <bit>
> #include <chrono>
> #include <cmath>
> #include <cstdint>
> #include <cstring>
> #include <fstream>
> #include <iostream>
> #include <iterator>
> #include <limits>
> #include <map>
> #include <memory>
> #include <random>
> #include <set>
> #include <sstream>
> #include <string>
> #include <thread>
> #include <vector>
>
> #include "cli.h"
> #include "features_command.h"
> #include "fieldgeom/api/checks.h"
> #include "fieldgeom/api/document.h"
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/core/json.h"
> #include "fieldgeom/core/json_value.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/io/stl.h"
> #include "fieldgeom/view/camera.h"
> #include "fingerprint.h"
> #include "http.h"
> #include "service.h"
>
> namespace {
>
> using fg::JsonValue;
> using fg::Vec3;
>
> std::string slurp(const std::string& path) {
>   std::ifstream in(path, std::ios::binary);
>   return {std::istreambuf_iterator<char>(in), {}};
> }
> std::string step(const std::string& name) {
>   return slurp(std::string(FG_TEST_DATA_DIR) + "/step/" + name);
> }
>
> JsonValue parse(const std::string& text) {
>   JsonValue v;
>   fg::JsonError e;
>   EXPECT_TRUE(fg::parse_json(text, v, e)) << e.message << "\n" << text.substr(0, 300);
>   return v;
> }
>
> // A finished result, taken apart.
> struct Unpacked {
>   JsonValue header;
>   std::string data;
>   template <typename T>
>   std::vector<T> array(const char* name) const {
>     const JsonValue* a = header.get("arrays")->get(name);
>     if (a == nullptr) return {};
>     std::vector<T> out(a->get("count")->count);
>     std::memcpy(out.data(), data.data() + a->get("offset")->count, out.size() * sizeof(T));
>     return out;
>   }
>   const JsonValue& meta(const char* name) const { return *header.get("meta")->get(name); }
> };
> Unpacked unpack(const std::string& bytes) {
>   Unpacked out;
>   EXPECT_GT(bytes.size(), 8u);
>   EXPECT_EQ(bytes.substr(0, 4), "FGB1");
>   std::uint32_t length = 0;
>   std::memcpy(&length, bytes.data() + 4, 4);
>   EXPECT_EQ((8 + length) % 8, 0u);
>   out.header = parse(bytes.substr(8, length));
>   out.data = bytes.substr(8 + length);
>   return out;
> }
>
> class ServiceTest : public ::testing::Test {
>  protected:
>   void SetUp() override {
>     fg::service::Config config;
>     config.threads = 2;
>     config.most_bytes = 4 << 20;
>     configure(config);
>     service_ = std::make_unique<fg::service::Service>(config);
>     ASSERT_TRUE(service_->start());
>     http_ = std::make_unique<httplib::Client>("127.0.0.1", service_->port());
>     http_->set_default_headers({{"X-FG-Key", service_->key()}});
>     http_->set_read_timeout(60);
>   }
>
>   virtual void configure(fg::service::Config&) {}
>
>   std::string post(const std::string& path, const std::string& body, int expect = 200) {
>     const auto r = http_->Post("/api/v1" + path, body, "application/octet-stream");
>     EXPECT_TRUE(r) << path;
>     if (!r) return "null";
>     EXPECT_EQ(r->status, expect) << path << " " << r->body;
>     return r->body;
>   }
>   std::string get(const std::string& path, int expect = 200) {
>     const auto r = http_->Get("/api/v1" + path);
>     EXPECT_TRUE(r) << path;
>     if (!r) return "null";
>     EXPECT_EQ(r->status, expect) << path << " " << r->body.substr(0, 300);
>     return r->body;
>   }
>   void drop(const std::string& path, int expect = 200) {
>     const auto r = http_->Delete("/api/v1" + path);
>     ASSERT_TRUE(r);
>     EXPECT_EQ(r->status, expect) << path;
>   }
>   static std::string id_of(const std::string& answer) {
>     const JsonValue v = parse(answer);
>     const JsonValue* id = v.get("id");
>     return id == nullptr ? "0" : std::to_string(id->count);
>   }
>   // Waits for a model ("models") or a job ("jobs") and says how it ended.
>   std::string ended(const char* list, const std::string& id) {
>     for (int i = 0; i < 3000; ++i) {
>       const JsonValue state = parse(get("/state"));
>       bool there = false;
>       for (const JsonValue& x : state.get(list)->items) {
>         if (std::to_string(x.get("id")->count) != id) continue;
>         there = true;
>         const std::string s = x.get("state")->text;
>         if (s != "queued" && s != "running") return s;
>       }
>       if (!there) return "gone";
>       std::this_thread::sleep_for(std::chrono::milliseconds(20));
>     }
>     return "still running";
>   }
>   std::string load(const std::string& name) {
>     const std::string id = id_of(post("/models?name=" + name, step(name)));
>     EXPECT_EQ(ended("models", id), "succeeded") << name;
>     return id;
>   }
>   Unpacked result(const std::string& job) {
>     EXPECT_EQ(ended("jobs", job), "succeeded");
>     return unpack(get("/jobs/" + job + "/result"));
>   }
>
>   std::unique_ptr<fg::service::Service> service_;
>   std::unique_ptr<httplib::Client> http_;
> };
>
> std::uint64_t bits(double v) { return std::bit_cast<std::uint64_t>(v); }
> // Over HTTP an endless bound is null.
> double number(const JsonValue& v) {
>   return v.type == JsonValue::Type::Null ? std::numeric_limits<double>::infinity() : v.number;
> }
>
> // Mark 43.
> TEST_F(ServiceTest, AProbeGivesTheEnginesOwnNumbersBitForBit) {
>   const auto engine = fg::api::Engine::create();
>   std::mt19937_64 rng(43);
>   int compared = 0;
>   for (const char* name : {"box.stp", "bracket.stp", "torus.stp", "cone_frustum.stp"}) {
>     const std::string id = load(name);
>     const auto job = engine->load_file(std::string(FG_TEST_DATA_DIR) + "/step/" + name);
>     ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded);
>     const auto field = job->scene()->field();
>     const fg::Box3 box = field->bounds;
>     const Vec3 size = box.hi - box.lo;
>     std::uniform_real_distribution<double> u(-0.3, 1.3);
>     std::vector<Vec3> points;
>     fg::JsonWriter w;
>     w.begin_object().key("points").begin_array();
>     for (int i = 0; i < 2500; ++i) {
>       points.push_back(box.lo + Vec3{u(rng) * size.x, u(rng) * size.y, u(rng) * size.z});
>       const Vec3& p = points.back();
>       w.begin_array(true).exact(p.x).exact(p.y).exact(p.z).end_array();
>     }
>     w.end_array().end_object();
>     const JsonValue answer = parse(post("/models/" + id + "/probe", w.take()));
>     const std::vector<JsonValue>& got = answer.get("points")->items;
>     ASSERT_EQ(got.size(), points.size());
>     for (std::size_t i = 0; i < got.size(); ++i, ++compared) {
>       const fg::eval::Sample s = fg::eval::evaluate(*field, points[i]).sample;
>       ASSERT_EQ(bits(number(*got[i].get("value"))), bits(s.value)) << name << " " << i;
>       ASSERT_EQ(bits(number(*got[i].get("error_bound"))), bits(s.error_bound)) << name << " " << i;
>       ASSERT_EQ(got[i].get("status")->text, fg::eval::to_string(s.status));
>       const std::vector<JsonValue>& g = got[i].get("gradient")->items;
>       ASSERT_EQ(bits(number(g[0])), bits(s.gradient.x));
>       ASSERT_EQ(bits(number(g[1])), bits(s.gradient.y));
>       ASSERT_EQ(bits(number(g[2])), bits(s.gradient.z));
>     }
>   }
>   EXPECT_EQ(compared, 10'000);
> }
>
> TEST_F(ServiceTest, AClickFindsTheFaceAndRespectsTheCut) {
>   const std::string id = load("box.stp");
>   const std::string path = "/models/" + id + "/pick";
>   // From above onto the top, at z = 12.7.
>   JsonValue hit = parse(post(path, R"({"origin":[10,10,100],"direction":[0,0,-1]})"));
>   EXPECT_TRUE(hit.get("hit")->flag);
>   EXPECT_TRUE(hit.get("certain")->flag);
>   EXPECT_FALSE(hit.get("cut")->flag);
>   const JsonValue* sample = hit.get("sample");
>   ASSERT_NE(sample, nullptr);
>   EXPECT_NEAR(sample->get("point")->items[2].number, 12.7, 1e-5);
>   EXPECT_EQ(sample->get("face")->get("surface")->text, "plane");
>   // The face has the number it has in the results.
>   const JsonValue patches = parse(get("/models/" + id + "/patches?from=1"));
>   const std::uint64_t number_of = hit.get("patch")->count;
>   ASSERT_GE(number_of, 1u);
>   ASSERT_LE(number_of, patches.get("patches")->items.size());
>   EXPECT_EQ(patches.get("patches")->items[number_of - 1].get("id")->count,
>             sample->get("face")->get("entity")->count);
>   // With everything above z = 5 cut away, the click lands on the cut, inside the material.
>   hit = parse(post(path, R"({"origin":[10,10,100],"direction":[0,0,-1],
>                              "keep":{"point":[0,0,5],"normal":[0,0,-1]}})"));
>   EXPECT_TRUE(hit.get("hit")->flag);
>   EXPECT_TRUE(hit.get("cut")->flag);
>   EXPECT_NEAR(hit.get("sample")->get("point")->items[2].number, 5.0, 1e-12);
>   EXPECT_NEAR(hit.get("sample")->get("value")->number, -5.0, 1e-9);
>   // From below, with everything below cut away, and looking past the part.
>   hit = parse(post(path, R"({"origin":[10,10,100],"direction":[0,0,1]})"));
>   EXPECT_FALSE(hit.get("hit")->flag);
>   hit = parse(post(path, R"({"origin":[10,10,-9],"direction":[0,0,-1],
>                              "keep":{"point":[0,0,5],"normal":[0,0,1]}})"));
>   EXPECT_FALSE(hit.get("hit")->flag);
>   for (const char* bad : {"", "{}", "[1,2]", R"({"origin":[1,2],"direction":[0,0,1]})",
>                           R"({"origin":[1,2,3],"direction":[0,0,0]})",
>                           R"({"origin":[1,2,"x"],"direction":[0,0,1]})"}) {
>     EXPECT_NE(parse(post(path, bad, 400)).get("error"), nullptr) << bad;
>   }
> }
>
> TEST_F(ServiceTest, ACutAndTheSolidComeAsPacks) {
>   const std::string id = load("box.stp");
>   const std::string cut_job = id_of(post("/models/" + id + "/slice",
>                                          R"({"origin":[20,15,5],"u":[1,0,0],"v":[0,1,0],
>                                              "width":60,"height":40,"nx":61,"ny":41})"));
>   const Unpacked cut = result(cut_job);
>   get("/jobs/" + cut_job + "/picture", 409);  // only a drawing has pictures
>   const std::vector<double> value = cut.array<double>("value");
>   const std::vector<float> bound = cut.array<float>("bound");
>   ASSERT_EQ(value.size(), 61u * 41u);
>   ASSERT_EQ(bound.size(), value.size());
>   ASSERT_EQ(cut.array<std::uint8_t>("status").size(), value.size());
>   EXPECT_NEAR(value[20 * 61 + 30], -5.0, 1e-9);      // the middle, 5 mm above the bottom
>   EXPECT_NEAR(value[20 * 61 + 0], 10.0, 1e-9);       // 10 mm beside it
>   for (const float b : bound) ASSERT_LE(b, 0.001F);  // what a cut may be off by
>
>   const std::string solid_job = id_of(post("/models/" + id + "/surface", "{}"));
>   const Unpacked solid = result(solid_job);
>   get("/jobs/" + solid_job + "/picture", 409);  // the drawing is over: the solid is there
>   EXPECT_GE(solid.meta("times").get("rounds")->count, 1u);
>   const std::vector<float> points = solid.array<float>("points");
>   const std::vector<std::uint32_t> triangles = solid.array<std::uint32_t>("triangles");
>   EXPECT_GE(triangles.size(), 36u);
>   EXPECT_EQ(solid.array<std::int8_t>("normals").size(), points.size() / 3 * 4);
>   EXPECT_EQ(solid.array<std::uint32_t>("patch").size(), points.size() / 3);
>   EXPECT_EQ(solid.meta("note").text, "");
>   for (const std::uint32_t t : triangles) ASSERT_LT(t, points.size() / 3);
>   for (const char* bad :
>        {"{}", R"({"origin":[0,0,0],"u":[1,0,0],"v":[0,1,0],"width":1,"height":1,"nx":1,"ny":5})",
>         R"({"origin":[0,0,0],"u":[1,0,0],"v":[0,1,0],"width":1,"height":1,"nx":9999,"ny":9999})",
>         R"({"origin":[0,0,0],"u":[1,0,0],"v":[1,0,0],"width":1,"height":1,"nx":9,"ny":9})"}) {
>     post("/models/" + id + "/slice", bad, 400);
>   }
> }
>
> // An STL of the box, its top raised by `step` mm where x is above 20.
> std::string stl(double step) {
>   std::ostringstream out;
>   out.precision(17);
>   out << "solid box\n";
>   const auto quad = [&](Vec3 a, Vec3 b, Vec3 c, Vec3 d) {
>     for (const std::vector<Vec3>& t : {std::vector<Vec3>{a, b, c}, std::vector<Vec3>{a, c, d}}) {
>       out << "facet normal 0 0 0\nouter loop\n";
>       for (const Vec3& p : t) out << "vertex " << p.x << " " << p.y << " " << p.z << "\n";
>       out << "endloop\nendfacet\n";
>     }
>   };
>   const double x = 40;
>   const double y = 30.5;
>   const double z = 12.7;
>   const double h = z + step;
>   quad({0, 0, 0}, {0, y, 0}, {x, y, 0}, {x, 0, 0});
>   quad({0, 0, z}, {20, 0, z}, {20, y, z}, {0, y, z});
>   quad({20, 0, z}, {20, 0, h}, {20, y, h}, {20, y, z});
>   quad({20, 0, h}, {x, 0, h}, {x, y, h}, {20, y, h});
>   quad({0, 0, 0}, {0, 0, z}, {0, y, z}, {0, y, 0});
>   quad({x, 0, 0}, {x, y, 0}, {x, y, h}, {x, 0, h});
>   out << "endsolid box\n";
>   return out.str();
> }
>
> // Mark 47.
> TEST_F(ServiceTest, TheMapFindsAStepOfATenthOfAMillimetre) {
>   const std::string id = load("box.stp");
>   for (const double step : {0.0, 0.1, -0.1}) {
>     const Unpacked map = result(id_of(post("/models/" + id + "/deviation?name=a.stl", stl(step))));
>     const std::vector<double> value = map.array<double>("value");
>     const std::vector<float> points = map.array<float>("points");
>     ASSERT_EQ(points.size(), 3 * value.size());
>     ASSERT_GT(value.size(), 1000u);
>     double most = 0.0;
>     for (std::size_t i = 0; i < value.size(); ++i) {
>       if (std::abs(value[i]) > std::abs(most)) most = value[i];
>       // Away from the step nothing is off.
>       if (points[3 * i] < 19.0F) ASSERT_NEAR(value[i], 0.0, 0.001);
>     }
>     EXPECT_NEAR(most, step, 0.001);
>     EXPECT_NEAR(map.meta("worst").number, step, 0.001);
>     std::cout << "[ measured ] step " << step << " mm shows as " << most << " mm, " << value.size()
>               << " points\n";
>   }
>   const std::string why = post("/models/" + id + "/deviation?name=a.stl", "not an stl", 400);
>   EXPECT_NE(why.find("STL"), std::string::npos) << why;
> }
>
> // Mark 48: what the reader did not convert is in what the page is given, with the reason.
> TEST_F(ServiceTest, WhatWasNotReadIsSaid) {
>   const std::string id =
>       id_of(post("/models?name=box_missing_face.stp", step("box_missing_face.stp")));
>   ended("models", id);
>   const JsonValue view = parse(get("/models/" + id + "/view"));
>   const JsonValue* report = view.get("report");
>   ASSERT_NE(report, nullptr);
>   ASSERT_NE(report->get("diagnostics"), nullptr);
>   ASSERT_NE(view.get("outline"), nullptr);
>   ASSERT_NE(view.get("field"), nullptr);
>   ASSERT_FALSE(view.get("field")->get("diagnostics")->items.empty());
>   EXPECT_FALSE(view.get("field")->get("diagnostics")->items[0].get("message")->text.empty());
>   // Not a model at all: the load ends, and the reason is there.
>   const std::string junk = id_of(post("/models?name=notes.txt", "hello"));
>   const std::string how = ended("models", junk);
>   if (how == "failed") {
>     const JsonValue state = parse(get("/state"));
>     EXPECT_FALSE(state.get("models")->items.back().get("failure")->text.empty());
>   } else {
>     EXPECT_FALSE(
>         parse(get("/models/" + junk + "/view")).get("report")->get("diagnostics")->items.empty());
>   }
> }
>
> // --overlap-check (plans/P6.md, item 4): the service gives its choice to the engine.
> // box_overlapping.stp holds two boxes in one shell, with exact faces only.
> class ServiceFreeformCheckTest : public ServiceTest {
>  protected:
>   void configure(fg::service::Config& config) override {
>     config.overlap_check = fg::brep::OverlapCheck::Freeform;
>   }
> };
>
> std::size_t crossings(const JsonValue& view) {
>   std::size_t n = 0;
>   for (const JsonValue& d : view.get("field")->get("diagnostics")->items) {
>     n += d.get("code")->text == "face_set.crossing" ? 1 : 0;
>   }
>   return n;
> }
>
> TEST_F(ServiceTest, EverySolidIsSearchedForASurfaceThroughItself) {
>   const std::string id = load("box_overlapping.stp");
>   EXPECT_EQ(crossings(parse(get("/models/" + id + "/view"))), 1U);
> }
>
> TEST_F(ServiceFreeformCheckTest, OnlyFreeformSolidsAreSearchedWhenSoConfigured) {
>   const std::string id = load("box_overlapping.stp");
>   EXPECT_EQ(crossings(parse(get("/models/" + id + "/view"))), 0U);
> }
>
> // plans/VIEWER_FIXES.md, item 5, E4: the page is given the loosest seams of the file, each with its
> // edge, its faces and its gap, loosest first.
> // The numbers of a picked face are the generator's (tools/gen_step_fixtures.py), at full precision
> // (plans/VIEWER_FIXES.md, item 10).
> TEST_F(ServiceTest, APickedFaceGivesTheNumbersOfTheFile) {
>   // The face a ray meets first, by its number in the results.
>   const auto face_hit = [&](const std::string& id, const char* ray) {
>     const JsonValue hit = parse(post("/models/" + id + "/pick", ray));
>     EXPECT_TRUE(hit.get("hit")->flag) << ray;
>     return parse(get("/models/" + id + "/face?patch=" + std::to_string(hit.get("patch")->count)));
>   };
>   const auto vec_of = [](const JsonValue* v) {
>     return Vec3{v->items[0].number, v->items[1].number, v->items[2].number};
>   };
>   const auto same = [](const Vec3& a, const Vec3& b) {
>     return a.x == b.x && a.y == b.y && a.z == b.z;
>   };
>
>   // A cylinder of radius 7.5 and height 22 on (5, -3, 2), its seam a line.
>   const std::string cylinder = load("cylinder_seam.stp");
>   JsonValue f = face_hit(cylinder, R"({"origin":[30,-3,13],"direction":[-1,0,0]})");
>   const JsonValue* s = f.get("surface");
>   ASSERT_NE(s, nullptr);
>   EXPECT_EQ(s->get("kind")->text, "cylinder");
>   EXPECT_EQ(s->get("radius")->number, 7.5);
>   EXPECT_EQ(s->get("diameter")->number, 15.0);
>   EXPECT_TRUE(same(vec_of(s->get("axis")->get("point")), {5.0, -3.0, 2.0}));
>   EXPECT_TRUE(same(vec_of(s->get("axis")->get("direction")), {0.0, 0.0, 1.0}));
>   EXPECT_FALSE(f.get("placed")->flag);
>   // The face carries its provenance record (step #1): a face of the file, placed by nothing.
>   const auto record = fg::api::patch_from_json(*f.get("provenance"));
>   ASSERT_TRUE(record.has_value());
>   EXPECT_EQ(record->role(), fg::SurfaceRole::ImportedFace);
>   EXPECT_EQ(record->parent_b(), 0U);
>   EXPECT_EQ(f.get("provenance")->get("id")->text, fg::to_text(*record));
>   int circles = 0;
>   int lines = 0;
>   for (const JsonValue& e : f.get("edges")->items) {
>     if (e.get("kind")->text == "circle") {
>       ++circles;
>       EXPECT_EQ(e.get("radius")->number, 7.5);
>       EXPECT_DOUBLE_EQ(e.get("length")->number, 15.0 * 3.141592653589793);
>     } else if (e.get("kind")->text == "line") {
>       ++lines;
>       EXPECT_EQ(e.get("length")->number, 22.0);
>     }
>   }
>   EXPECT_EQ(circles, 2);
>   EXPECT_EQ(lines, 1);
>   ASSERT_EQ(f.get("neighbours")->items.size(), 2U);
>   for (const JsonValue& n : f.get("neighbours")->items) EXPECT_EQ(n.get("surface")->text, "plane");
>
>   // A frustum from radius 6 at z = 0 to 11 at z = 15: its apex at z = -18.
>   const std::string frustum = load("cone_frustum.stp");
>   f = face_hit(frustum, R"({"origin":[50,0,7.5],"direction":[-1,0,0]})");
>   s = f.get("surface");
>   ASSERT_NE(s, nullptr);
>   EXPECT_EQ(s->get("kind")->text, "cone");
>   EXPECT_DOUBLE_EQ(s->get("half_angle")->number, std::atan(5.0 / 15.0));
>   EXPECT_EQ(s->get("radii_at_ends")->items[0].number, 6.0);
>   EXPECT_EQ(s->get("radii_at_ends")->items[1].number, 11.0);
>   const Vec3 apex = vec_of(s->get("apex"));
>   EXPECT_NEAR(norm(apex - Vec3{0.0, 0.0, -18.0}), 0.0, 1e-12);
>
>   // A torus of radii 20 and 6 about (0, 0, 5), and a sphere of radius 12.5 about (1, 2, 3).
>   const std::string torus = load("torus.stp");
>   f = face_hit(torus, R"({"origin":[20,0,100],"direction":[0,0,-1]})");
>   s = f.get("surface");
>   ASSERT_NE(s, nullptr);
>   EXPECT_EQ(s->get("kind")->text, "torus");
>   EXPECT_EQ(s->get("major_radius")->number, 20.0);
>   EXPECT_EQ(s->get("minor_radius")->number, 6.0);
>   EXPECT_TRUE(same(vec_of(s->get("axis")->get("point")), {0.0, 0.0, 5.0}));
>   const std::string sphere = load("sphere_seam.stp");
>   f = face_hit(sphere, R"({"origin":[1,2,100],"direction":[0,0,-1]})");
>   s = f.get("surface");
>   ASSERT_NE(s, nullptr);
>   EXPECT_EQ(s->get("kind")->text, "sphere");
>   EXPECT_EQ(s->get("radius")->number, 12.5);
>   EXPECT_TRUE(same(vec_of(s->get("centre")), {1.0, 2.0, 3.0}));
>
>   // The top of the box, 12.7 high: it looks up.
>   const std::string box = load("box.stp");
>   f = face_hit(box, R"({"origin":[10,10,100],"direction":[0,0,-1]})");
>   s = f.get("surface");
>   ASSERT_NE(s, nullptr);
>   EXPECT_EQ(s->get("kind")->text, "plane");
>   EXPECT_EQ(vec_of(s->get("point")).z, 12.7);
>   EXPECT_TRUE(same(vec_of(s->get("normal")), {0.0, 0.0, 1.0}));
>   ASSERT_EQ(f.get("edges")->items.size(), 4U);
>   EXPECT_EQ(f.get("neighbours")->items.size(), 4U);
>
>   get("/models/" + box + "/face?patch=0", 400);
>   get("/models/" + box + "/face?patch=x", 400);
>   get("/models/" + box + "/face?patch=999", 404);
> }
>
> // A picked face of a design gives the sizes of the shape behind it as the design states them,
> // each with its parameter, the feature that names the face, and the face as it is on the part.
> TEST_F(ServiceTest, APickedFaceOfADesignGivesItsSizes) {
>   // A 40 x 30 x 12 block minus a hole of 10, the parameter "hole_diameter", declared as "H1".
>   const std::string name = "block_with_hole_feature.shape.json";
>   const std::string id =
>       id_of(post("/models?name=" + name, slurp(std::string(FG_TEST_DATA_DIR) + "/shape/" + name)));
>   ASSERT_EQ(ended("models", id), "succeeded");
>   const auto face_hit = [&](const char* ray) {
>     const JsonValue hit = parse(post("/models/" + id + "/pick", ray));
>     EXPECT_TRUE(hit.get("hit")->flag) << ray;
>     return parse(get("/models/" + id + "/face?patch=" + std::to_string(hit.get("patch")->count)));
>   };
>
>   // From the middle of the hole to its wall.
>   const JsonValue wall = face_hit(R"({"origin":[0,0,0],"direction":[1,0,0]})");
>   EXPECT_EQ(wall.get("kind")->text, "cylinder");
>   EXPECT_EQ(wall.get("name")->text, "drill");
>   EXPECT_EQ(wall.get("side")->text, "side");
>   const auto record = fg::api::patch_from_json(*wall.get("provenance"));
>   ASSERT_TRUE(record.has_value());
>   EXPECT_EQ(record->role(), fg::SurfaceRole::PrimitiveFace);
>   const JsonValue* sizes = wall.get("shape")->get("sizes");
>   ASSERT_EQ(sizes->items.size(), 2U);
>   EXPECT_EQ(sizes->items[0].get("what")->text, "diameter");
>   EXPECT_EQ(sizes->items[0].get("value")->number, 10.0);
>   EXPECT_EQ(sizes->items[0].get("param")->text, "hole_diameter");
>   EXPECT_EQ(sizes->items[1].get("what")->text, "height");
>   EXPECT_EQ(sizes->items[1].get("value")->number, 20.0);
>   EXPECT_EQ(sizes->items[1].get("param"), nullptr);
>   const JsonValue* feature = wall.get("feature");
>   ASSERT_NE(feature, nullptr);
>   EXPECT_EQ(feature->get("name")->text, "H1");
>   EXPECT_EQ(feature->get("kind")->text, "hole");
>   EXPECT_EQ(feature->get("role")->text, "wall");
>   EXPECT_EQ(feature->get("note")->text, "clearance hole for a pin");
>   // On the part the wall is a cylinder of radius 5 that ends in two circles, on the block's top
>   // and bottom. The block is 12 high, so each circle is 10 pi long.
>   const JsonValue* s = wall.get("surface");
>   ASSERT_NE(s, nullptr);
>   EXPECT_EQ(s->get("kind")->text, "cylinder");
>   EXPECT_DOUBLE_EQ(s->get("radius")->number, 5.0);
>   EXPECT_DOUBLE_EQ(s->get("diameter")->number, 10.0);
>   int circles = 0;
>   for (const JsonValue& e : wall.get("edges")->items) {
>     if (e.get("kind")->text != "circle") continue;
>     ++circles;
>     EXPECT_DOUBLE_EQ(e.get("radius")->number, 5.0);
>     EXPECT_DOUBLE_EQ(e.get("diameter")->number, 10.0);
>   }
>   EXPECT_EQ(circles, 2);
>   std::set<std::string> beside;
>   for (const JsonValue& n : wall.get("neighbours")->items) {
>     EXPECT_EQ(n.get("name")->text, "block");
>     EXPECT_EQ(n.get("kind")->text, "box");
>     EXPECT_EQ(n.get("surface")->text, "plane");
>     beside.insert(n.get("side")->text);
>   }
>   EXPECT_EQ(beside, (std::set<std::string>{"z-", "z+"}));
>
>   // The top of the block: a face of the base, a plane at z = 6 that faces up.
>   const JsonValue top = face_hit(R"({"origin":[15,10,30],"direction":[0,0,-1]})");
>   EXPECT_EQ(top.get("kind")->text, "box");
>   EXPECT_EQ(top.get("side")->text, "z+");
>   ASSERT_EQ(top.get("shape")->get("sizes")->items.size(), 3U);
>   EXPECT_EQ(top.get("shape")->get("sizes")->items[0].get("value")->number, 40.0);
>   EXPECT_EQ(top.get("shape")->get("sizes")->items[1].get("value")->number, 30.0);
>   EXPECT_EQ(top.get("shape")->get("sizes")->items[2].get("value")->number, 12.0);
>   EXPECT_EQ(top.get("feature")->get("role")->text, "top");
>   ASSERT_NE(top.get("surface"), nullptr);
>   EXPECT_EQ(top.get("surface")->get("kind")->text, "plane");
>   EXPECT_DOUBLE_EQ(top.get("surface")->get("point")->items[2].number, 6.0);
>   EXPECT_DOUBLE_EQ(top.get("surface")->get("normal")->items[2].number, 1.0);
> }
>
> TEST_F(ServiceTest, TheLoosestSeamsAreListed) {
>   const std::string id =
>       id_of(post("/models?name=box_displaced_vertex.stp", step("box_displaced_vertex.stp")));
>   ended("models", id);
>   const JsonValue view = parse(get("/models/" + id + "/view"));
>   const JsonValue* seams = view.get("field")->get("seams");
>   ASSERT_NE(seams, nullptr);
>   ASSERT_EQ(seams->items.size(), 3U);  // the three edges that end at the loose corner
>   // The corner moved 0.01 mm: each edge's curve misses it by the part of that square to the edge.
>   EXPECT_NEAR(seams->items[0].get("gap")->number, 0.01, 1e-9);
>   double last = 1e300;
>   for (const JsonValue& seam : seams->items) {
>     EXPECT_GT(seam.get("edge")->number, 0.0);
>     EXPECT_EQ(seam.get("faces")->items.size(), 2U);
>     const double gap = seam.get("gap")->number;
>     EXPECT_GT(gap, 0.001);
>     EXPECT_LE(gap, last);
>     last = gap;
>   }
>   // A file without gaps lists none.
>   const std::string box = id_of(post("/models?name=box.stp", step("box.stp")));
>   ended("models", box);
>   // The answer is kept: `none` points into it.
>   const JsonValue plain = parse(get("/models/" + box + "/view"));
>   const JsonValue* none = plain.get("field")->get("seams");
>   ASSERT_NE(none, nullptr);
>   EXPECT_TRUE(none->items.empty());
> }
>
> // Mark 45.
> TEST_F(ServiceTest, AClosedModelLeavesNothingBehind) {
>   const std::string one = id_of(post("/models?name=bracket.stp", step("bracket.stp")));
>   drop("/models/" + one);  // while it loads
>   EXPECT_EQ(ended("models", one), "gone");
>   get("/models/" + one + "/view", 404);
>   const std::string two = load("bracket.stp");
>   const std::string job = id_of(post("/models/" + two + "/surface", R"({"tolerance":0.001})"));
>   get("/jobs/" + job + "/result", 409);  // not finished
>   drop("/models/" + two);
>   EXPECT_EQ(ended("jobs", job), "gone");
>   const JsonValue state = parse(get("/state"));
>   EXPECT_TRUE(state.get("models")->items.empty());
>   EXPECT_TRUE(state.get("jobs")->items.empty());
>   drop("/models/99", 404);
>   drop("/jobs/99", 404);
>   // Too large: refused, and the service goes on.
>   const auto r = http_->Post("/api/v1/models?name=big.stp", std::string(5 << 20, ' '), "a/b");
>   if (r) EXPECT_EQ(r->status, 413);
>   get("/info");
> }
>
> // The bytes the bricks of a test part take on the card, with no limit. 0: there is no card.
> std::uint64_t bricks_of(const std::string& name) {
>   fg::api::EngineConfig with;
>   with.gpu = true;
>   const auto engine = fg::api::Engine::create(with);
>   const auto load = engine->load_file(std::string(FG_TEST_DATA_DIR) + "/step/" + name);
>   if (load->wait() != fg::api::JobState::Succeeded) return 0;
>   fg::eval::EvalOptions quick;
>   quick.within_mm = 1e-3;
>   const auto job = engine->evaluate(load->scene(), {{0.0, 0.0, 0.0}}, quick);
>   job->wait();
>   return job->gpu().used ? job->gpu().memory : 0;
> }
>
> // The service with the card, allowed what the bracket's bricks take whole.
> class ServiceCardTest : public ServiceTest {
>  protected:
>   void configure(fg::service::Config& config) override {
>     config.gpu = true;
>     config.gpu_memory = bricks_of("bracket.stp");
>   }
> };
>
> // The open files share the memory for bricks, the state says how much, and closing a file gives
> // its memory back (plans/P6.md, item 1).
> TEST_F(ServiceCardTest, OpenFilesShareTheMemoryAndTheStateSaysHowMuch) {
>   const auto memory = [&] {
>     const JsonValue state = parse(get("/state"));
>     const JsonValue* m = state.get("memory");
>     EXPECT_NE(m, nullptr);
>     return m == nullptr ? std::pair<std::uint64_t, std::uint64_t>{}
>                         : std::pair{m->get("used")->count, m->get("allowed")->count};
>   };
>   const auto [none, allowed] = memory();
>   if (allowed == 0) GTEST_SKIP() << "no graphics card";
>   EXPECT_EQ(none, 0U);
>   const char* cut = R"({"origin":[20,15,5],"u":[1,0,0],"v":[0,1,0],
>                         "width":60,"height":40,"nx":31,"ny":21})";
>   const std::string large = load("bracket.stp");
>   const Unpacked a = result(id_of(post("/models/" + large + "/slice", cut)));
>   EXPECT_TRUE(a.meta("gpu").get("used")->flag) << a.meta("gpu").get("why")->text;
>   EXPECT_GT(a.meta("gpu").get("groups")->count, 1U);
>   EXPECT_EQ(a.meta("gpu").get("needed")->count, 0U);
>   const std::uint64_t after_large = memory().first;
>   const std::string small = load("box.stp");
>   const Unpacked b = result(id_of(post("/models/" + small + "/slice", cut)));
>   EXPECT_TRUE(b.meta("gpu").get("used")->flag) << b.meta("gpu").get("why")->text;
>   EXPECT_EQ(b.meta("gpu").get("groups")->count, 1U);
>   const std::uint64_t both = memory().first;
>   EXPECT_GT(after_large, 0U);
>   EXPECT_GT(both, after_large);
>   EXPECT_LE(both, allowed);
>   drop("/models/" + large);
>   EXPECT_EQ(memory().first, both - after_large);
>   drop("/models/" + small);
>   EXPECT_EQ(memory().first, 0U);
>   std::cout << "[ measured ] allowed " << allowed << " bytes; used with the bracket " << after_large
>             << ", with the box too " << both << ", after closing both " << memory().first << "\n";
> }
>
> // Mark 46.
> TEST_F(ServiceTest, OnlyItsOwnPageMayAsk) {
>   const std::string here = "127.0.0.1:" + std::to_string(service_->port());
>   const std::string cookie = "fg_key_" + std::to_string(service_->port()) + "=";
>   httplib::Client other("127.0.0.1", service_->port());
>   const auto status = [&](const httplib::Headers& headers, const char* path = "/api/v1/state") {
>     const auto r = other.Get(path, headers);
>     return r ? r->status : -1;
>   };
>   EXPECT_EQ(status({}), 403);
>   EXPECT_EQ(status({}, "/"), 403);
>   EXPECT_EQ(status({}, "/?key=wrong"), 403);
>   EXPECT_EQ(status({{"X-FG-Key", "wrong"}}), 403);
>   EXPECT_EQ(status({{"X-FG-Key", ""}}), 403);
>   EXPECT_EQ(status({{"Cookie", cookie}}), 403);
>   EXPECT_EQ(status({{"X-FG-Key", service_->key()}}), 200);
>   EXPECT_EQ(status({{"Cookie", "a=b; " + cookie + service_->key()}}), 200);
>   // Another page, or a name that only leads here.
>   EXPECT_EQ(status({{"X-FG-Key", service_->key()}, {"Origin", "http://example.com"}}), 403);
>   EXPECT_EQ(status({{"X-FG-Key", service_->key()}, {"Origin", "null"}}), 403);
>   EXPECT_EQ(status({{"X-FG-Key", service_->key()}, {"Host", "example.com"}}), 403);
>   EXPECT_EQ(status({{"X-FG-Key", service_->key()}, {"Origin", "http://" + here}}), 200);
>   // A file sent without the key is not taken in, and the next request is read as one.
>   const auto sent = other.Post("/api/v1/models?name=a", std::string(1 << 20, 'x'), "text/plain");
>   if (sent) EXPECT_EQ(sent->status, 403);
>   EXPECT_TRUE(parse(get("/state")).get("models")->items.empty());
>   // The start link gives the key to the browser and nowhere else.
>   const auto first = other.Get("/?key=" + service_->key());
>   ASSERT_TRUE(first);
>   EXPECT_EQ(first->status, 303);
>   EXPECT_EQ(first->get_header_value("Location"), "/");
>   const std::string set = first->get_header_value("Set-Cookie");
>   EXPECT_NE(set.find("HttpOnly"), std::string::npos);
>   EXPECT_NE(set.find("SameSite=Strict"), std::string::npos);
>   EXPECT_FALSE(first->get_header_value("Content-Security-Policy").empty());
>   EXPECT_GE(service_->key().size(), 32u);
>   fg::service::Service second({});
>   EXPECT_NE(second.key(), service_->key());
> }
>
> // Item 11 of docs/plans/VIEWER_FIXES.md. Without --listen: this computer only, as before (mark 46).
> // 127.0.0.2 stands for an address on the network: Windows answers on all of 127.x.x.x.
> TEST_F(ServiceTest, WithoutAnAddressOnlyThisComputerIsServed) {
>   const std::string port = std::to_string(service_->port());
>   EXPECT_EQ(service_->url(), "http://127.0.0.1:" + port + "/?key=" + service_->key());
>   const std::string banner = service_->banner();
>   EXPECT_NE(banner.find(service_->url()), std::string::npos);
>   EXPECT_EQ(banner.find("Everyone with the link"), std::string::npos);
>   const auto r = http_->Get("/api/v1/state", httplib::Headers{{"Host", "127.0.0.2:" + port}});
>   ASSERT_TRUE(r);
>   EXPECT_EQ(r->status, 403);
>   httplib::Client away("127.0.0.2", service_->port());
>   away.set_connection_timeout(2);
>   const bool answered =
>       static_cast<bool>(away.Get("/api/v1/info", httplib::Headers{{"X-FG-Key", service_->key()}}));
>   EXPECT_FALSE(answered);
> }
>
> // With --listen: that address, with the key, from a page of that address; nothing else.
> TEST(ServiceListen, AnAddressToListenOnIsServedWithTheKeyOnly) {
>   fg::service::Config config;
>   config.listen = "127.0.0.2";
>   fg::service::Service service(config);
>   ASSERT_TRUE(service.start());
>   const std::string port = std::to_string(service.port());
>   const std::string there = "127.0.0.2:" + port;
>   const std::string key = service.key();
>   EXPECT_EQ(service.url(), "http://" + there + "/?key=" + key);
>   // The link to send, and one line that says what it shows.
>   const std::string banner = service.banner();
>   EXPECT_NE(banner.find(service.url()), std::string::npos);
>   EXPECT_NE(banner.find("Everyone with the link sees every open file.\n"), std::string::npos);
>   httplib::Client client("127.0.0.2", service.port());
>   const auto status = [&](const httplib::Headers& headers, const char* path = "/api/v1/state") {
>     const auto r = client.Get(path, headers);
>     return r ? r->status : -1;
>   };
>   EXPECT_EQ(status({{"X-FG-Key", key}}), 200);
>   EXPECT_EQ(status({{"X-FG-Key", key}, {"Origin", "http://" + there}}), 200);
>   EXPECT_EQ(status({{"Cookie", "fg_key_" + port + "=" + key}}), 200);
>   const auto first = client.Get("/?key=" + key);
>   ASSERT_TRUE(first);
>   EXPECT_EQ(first->status, 303);
>   // Without the key.
>   EXPECT_EQ(status({}), 403);
>   EXPECT_EQ(status({}, "/"), 403);
>   EXPECT_EQ(status({{"X-FG-Key", "wrong"}}), 403);
>   EXPECT_EQ(status({}, "/?key=wrong"), 403);
>   // With another Host.
>   EXPECT_EQ(status({{"X-FG-Key", key}, {"Host", "example.com:" + port}}), 403);
>   EXPECT_EQ(status({{"X-FG-Key", key}, {"Host", "127.0.0.3:" + port}}), 403);
>   EXPECT_EQ(status({{"X-FG-Key", key}, {"Host", "127.0.0.2"}}), 403);
>   // From another Origin.
>   EXPECT_EQ(status({{"X-FG-Key", key}, {"Origin", "http://example.com"}}), 403);
>   EXPECT_EQ(status({{"X-FG-Key", key}, {"Origin", "http://127.0.0.1:" + port}}), 403);
>   EXPECT_EQ(status({{"X-FG-Key", key}, {"Origin", "null"}}), 403);
>   // Bound to that address only: nothing answers on this port at 127.0.0.1.
>   httplib::Client here("127.0.0.1", service.port());
>   here.set_connection_timeout(2);
>   const bool answered =
>       static_cast<bool>(here.Get("/api/v1/info", httplib::Headers{{"X-FG-Key", key}}));
>   EXPECT_FALSE(answered);
> }
>
> // Every address at once would answer on every network, and no Host could be checked.
> TEST(ServiceListen, EveryAddressAtOnceIsNotTaken) {
>   for (const char* any : {"0.0.0.0", "::", "[::]", "fe80::1"}) {
>     EXPECT_FALSE(fg::service::listen_problem(any).empty()) << any;
>     fg::service::Config config;
>     config.listen = any;
>     fg::service::Service service(config);
>     EXPECT_FALSE(service.start()) << any;
>   }
>   EXPECT_EQ(fg::service::listen_problem("192.168.1.20"), "");
>   EXPECT_EQ(fg::service::listen_problem("127.0.0.2"), "");
> }
>
> // ------------------------------------------------------------------------------------------
> // Phase 1.5 through the service (docs/specs/PHASE_1_5.md): the model as a document, a change in
> // place, results that an edit made stale, the scan read-out, the checks and the three ways to a
> // picture. The page asks exactly these requests.
>
> class ServiceDocumentTest : public ServiceTest {
>  protected:
>   static std::string shape_path(const std::string& name) {
>     return std::string(FG_TEST_DATA_DIR) + "/shape/" + name;
>   }
>   static std::string step_path(const std::string& name) {
>     return std::string(FG_TEST_DATA_DIR) + "/step/" + name;
>   }
>   std::string load_text(const std::string& name, const std::string& text) {
>     const std::string id = id_of(post("/models?name=" + name, text));
>     EXPECT_EQ(ended("models", id), "succeeded") << name;
>     return id;
>   }
>   std::string load_shape(const std::string& name) {
>     return load_text(name, slurp(shape_path(name)));
>   }
>   // A model or a job as the state lists it.
>   JsonValue listed(const char* list, const std::string& id) {
>     const JsonValue state = parse(get("/state"));
>     for (const JsonValue& x : state.get(list)->items) {
>       if (std::to_string(x.get("id")->count) == id) return x;
>     }
>     ADD_FAILURE() << list << " " << id << " is not listed";
>     return {};
>   }
>   std::uint64_t change(const std::string& model) {
>     return listed("models", model).get("change")->count;
>   }
>   // The service's answers at these points.
>   std::vector<JsonValue> probe(const std::string& model, const std::vector<Vec3>& points) {
>     fg::JsonWriter w;
>     w.begin_object().key("points").begin_array();
>     for (const Vec3& p : points) w.begin_array(true).exact(p.x).exact(p.y).exact(p.z).end_array();
>     w.end_array().end_object();
>     return parse(post("/models/" + model + "/probe", w.take())).get("points")->items;
>   }
>   static bool same(const JsonValue& got, const fg::eval::Sample& s) {
>     return bits(number(*got.get("value"))) == bits(s.value) &&
>            bits(number(*got.get("error_bound"))) == bits(s.error_bound) &&
>            got.get("status")->text == fg::eval::to_string(s.status);
>   }
>   static std::vector<Vec3> scattered(const fg::Box3& box, int count, std::uint64_t seed) {
>     std::mt19937_64 rng(seed);
>     std::uniform_real_distribution<double> u(-0.1, 1.1);
>     const Vec3 size = box.hi - box.lo;
>     std::vector<Vec3> out;
>     for (int i = 0; i < count; ++i) {
>       out.push_back(box.lo + Vec3{u(rng) * size.x, u(rng) * size.y, u(rng) * size.z});
>     }
>     return out;
>   }
>   // The index of the round feature of this kind at (x, y) in the document's list.
>   static const JsonValue* round_at(const JsonValue& document, const char* kind, double x,
>                                    double y) {
>     for (const JsonValue& f : document.get("features")->get("round")->get("features")->items) {
>       const std::vector<JsonValue>& from = f.get("from")->items;
>       if (f.get("kind")->text == kind && std::abs(from[0].number - x) < 1e-9 &&
>           std::abs(from[1].number - y) < 1e-9) {
>         return &f;
>       }
>     }
>     return nullptr;
>   }
>   std::string edit(const std::string& model, const JsonValue& feature, const std::string& what,
>                    int expect = 200) {
>     return post("/models/" + model + "/edit",
>                 "{\"solid\":" + std::to_string(feature.get("solid")->count) +
>                     ",\"index\":" + std::to_string(feature.get("index")->count) + "," + what + "}",
>                 expect);
>   }
> };
>
> // Marks 125 and 131: the page's numbers are the engine's and the command line's.
> TEST_F(ServiceDocumentTest, TheDocumentIsWhatTheEngineAndTheCommandLineGive) {
>   const auto engine = fg::api::Engine::create();
>   {
>     // An imported part: its round features, each with what it is now.
>     const std::string id = load("plate_features.stp");
>     const std::string answer = get("/models/" + id + "/document");
>     const auto job = engine->load_file(step_path("plate_features.stp"));
>     ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded);
>     const auto doc = fg::api::Document::open(job->scene());
>     std::string features;
>     fg::cli::features_json(doc->scene(), doc, features);
>     const std::string key = ",\"features\":";
>     const std::size_t at = answer.find(key);
>     ASSERT_NE(at, std::string::npos);
>     // The engine's own text, inside the answer.
>     EXPECT_EQ(answer.substr(at + key.size(), answer.size() - at - key.size() - 1), features);
>     // And what `fg features --json` prints.
>     std::string out;
>     std::string err;
>     EXPECT_EQ(fg::cli::run({"features", step_path("plate_features.stp"), "--json"}, out, err), 0)
>         << err;
>     EXPECT_EQ(out, features);
>     const JsonValue v = parse(answer);
>     EXPECT_EQ(v.get("history")->get("state")->count, 0U);
>     EXPECT_EQ(v.get("history")->get("at")->count, 0U);
>     EXPECT_EQ(v.get("history")->get("size")->count, 1U);
>     EXPECT_FALSE(v.get("history")->get("design")->flag);
>     const JsonValue* round = v.get("features")->get("round");
>     ASSERT_NE(round, nullptr);
>     const JsonValue api_list = parse(doc->round_features_json());
>     EXPECT_EQ(round->get("features")->items.size(), doc->round_features().size());
>     EXPECT_EQ(round->get("features")->items.size(), api_list.get("features")->items.size());
>     for (const char* count : {"recognized", "ambiguous", "unsupported"}) {
>       EXPECT_EQ(round->get(count)->count, api_list.get(count)->count) << count;
>     }
>     EXPECT_GE(round->get("recognized")->count, 6U);
>     std::cout << "[ measured ] plate_features.stp through the service: "
>               << round->get("features")->items.size() << " round features, "
>               << round->get("recognized")->count << " recognized, "
>               << round->get("ambiguous")->count << " ambiguous, "
>               << round->get("unsupported")->count
>               << " unsupported: the text of fg features --json\n";
>   }
>   {
>     // A design: its parameter, its features with state, reason and remedy, its datum and note.
>     const std::string name = "block_with_hole_feature.shape.json";
>     const std::string id = load_shape(name);
>     const JsonValue v = parse(get("/models/" + id + "/document"));
>     EXPECT_TRUE(v.get("history")->get("design")->flag);
>     const JsonValue* f = v.get("features");
>     ASSERT_EQ(f->get("parameters")->items.size(), 1U);
>     EXPECT_EQ(f->get("parameters")->items[0].get("name")->text, "hole_diameter");
>     EXPECT_EQ(f->get("parameters")->items[0].get("value")->number, 10.0);
>     bool hole = false;
>     for (const JsonValue& x : f->get("features")->items) {
>       EXPECT_EQ(x.get("state")->text, "ok") << x.get("name")->text;
>       for (const char* member : {"what", "where", "remedy", "note"}) {
>         EXPECT_NE(x.get(member), nullptr) << member;
>       }
>       if (x.get("name")->text == "H1") {
>         hole = true;
>         EXPECT_EQ(x.get("note")->text, "clearance hole for a pin");
>       }
>     }
>     EXPECT_TRUE(hole);
>     ASSERT_EQ(f->get("datums")->items.size(), 1U);
>     EXPECT_EQ(f->get("datums")->items[0].get("name")->text, "hole axis");
>     EXPECT_EQ(f->get("round"), nullptr) << "round features are recognised on imports only";
>
>     // The fingerprint and its check: the lines of `fg fingerprint --check`.
>     const auto job = engine->load_file(shape_path(name));
>     ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded);
>     std::string lines;
>     const int code = fg::cli::fingerprint_lines(*job->scene(), false, true, lines);
>     const JsonValue print = parse(post("/models/" + id + "/fingerprint", "{}"));
>     EXPECT_EQ(print.get("lines")->text, lines);
>     EXPECT_EQ(print.get("holds")->flag, code != 1);
>     EXPECT_EQ(print.get("complete")->flag, code == 0);
>     EXPECT_FALSE(print.get("edits_left_out")->flag);
>     EXPECT_EQ(print.get("state")->count, 0U);
>
>     // The record of a face: all 64 bits, taken apart, with the feature that owns the face.
>     const JsonValue hit =
>         parse(post("/models/" + id + "/pick", R"({"origin":[0,0,0],"direction":[1,0,0]})"));
>     ASSERT_TRUE(hit.get("hit")->flag);
>     const std::string patch = std::to_string(hit.get("patch")->count);
>     const JsonValue record = parse(get("/models/" + id + "/record?patch=" + patch));
>     const fg::eval::Sample there =
>         fg::eval::evaluate(*job->scene()->program, Vec3{5.0, 0.0, 0.0}).sample;
>     EXPECT_EQ(record.get("record")->text, to_text(there.patch));
>     EXPECT_EQ(record.get("record")->text.size(), 16U);
>     EXPECT_EQ(record.get("node")->count, there.patch.node());
>     EXPECT_EQ(record.get("face")->count, there.patch.face());
>     EXPECT_EQ(record.get("placement")->count, there.patch.instance());
>     ASSERT_NE(record.get("feature"), nullptr);
>     ASSERT_EQ(record.get("feature")->type, JsonValue::Type::Object);
>     EXPECT_EQ(record.get("feature")->get("name")->text, "H1");
>     EXPECT_EQ(record.get("feature")->get("role")->text, "wall");
>     get("/models/" + id + "/record?patch=0", 400);
>     get("/models/" + id + "/record?patch=99999", 404);
>   }
> }
>
> // Marks 135 to 137: a change in place answers as the same file read cold with that value, the
> // model keeps its number, and the time of both is measured.
> TEST_F(ServiceDocumentTest, AChangeInPlaceAnswersAsAColdReloadAndKeepsTheModel) {
>   const std::string name = "milled_part.shape.json";
>   const std::string id = load_shape(name);
>   EXPECT_EQ(change(id), 0U);
>   const std::size_t models_before = parse(get("/state")).get("models")->items.size();
>
>   const auto start = std::chrono::steady_clock::now();
>   const JsonValue step =
>       parse(post("/models/" + id + "/set", R"({"sizes":{"bore":23.5,"hole":7}})"));
>   const double warm =
>       std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
>   EXPECT_EQ(step.get("state")->count, 1U);
>   EXPECT_EQ(step.get("at")->count, 1U);
>   EXPECT_EQ(step.get("size")->count, 2U);
>   EXPECT_EQ(change(id), 1U);
>   // The same model, and no other: nothing was opened again.
>   EXPECT_EQ(parse(get("/state")).get("models")->items.size(), models_before);
>   EXPECT_EQ(listed("models", id).get("name")->text, name);
>   const JsonValue document = parse(get("/models/" + id + "/document"));
>   for (const JsonValue& p : document.get("features")->get("parameters")->items) {
>     if (p.get("name")->text == "bore") EXPECT_EQ(p.get("value")->number, 23.5);
>     if (p.get("name")->text == "hole") EXPECT_EQ(p.get("value")->number, 7.0);
>   }
>
>   // The same file with the two values written into it, opened as a new file.
>   std::string text = slurp(shape_path(name));
>   const auto put = [&](const std::string& from, const std::string& to) {
>     const std::size_t at = text.find(from);
>     ASSERT_NE(at, std::string::npos) << from;
>     text.replace(at, from.size(), to);
>   };
>   put("\"name\": \"bore\", \"value\": 20", "\"name\": \"bore\", \"value\": 23.5");
>   put("\"name\": \"hole\", \"value\": 6.6", "\"name\": \"hole\", \"value\": 7");
>   const auto cold_start = std::chrono::steady_clock::now();
>   const std::string cold = load_text("cold.shape.json", text);
>   const double cold_seconds =
>       std::chrono::duration<double>(std::chrono::steady_clock::now() - cold_start).count();
>
>   const JsonValue view = parse(get("/models/" + cold + "/view"));
>   const std::vector<JsonValue>& box = view.get("field")->get("box")->items;
>   const fg::Box3 bounds{{box[0].items[0].number, box[0].items[1].number, box[0].items[2].number},
>                         {box[1].items[0].number, box[1].items[1].number, box[1].items[2].number}};
>   const std::vector<Vec3> points = scattered(bounds, 2000, 135);
>   const std::vector<JsonValue> a = probe(id, points);
>   const std::vector<JsonValue> b = probe(cold, points);
>   ASSERT_EQ(a.size(), points.size());
>   ASSERT_EQ(b.size(), points.size());
>   std::uint64_t differ = 0;
>   for (std::size_t i = 0; i < points.size(); ++i) {
>     const bool equal =
>         bits(number(*a[i].get("value"))) == bits(number(*b[i].get("value"))) &&
>         bits(number(*a[i].get("error_bound"))) == bits(number(*b[i].get("error_bound"))) &&
>         a[i].get("status")->text == b[i].get("status")->text;
>     differ += equal ? 0 : 1;
>   }
>   EXPECT_EQ(differ, 0U);
>   // A value that the design cannot take is refused, and the model stays as it is.
>   post("/models/" + id + "/set", R"({"sizes":{"no_such_size":1}})", 409);
>   post("/models/" + id + "/set", R"({"sizes":{}})", 400);
>   EXPECT_EQ(change(id), 1U);
>   std::cout << "[ measured ] a change of two sizes in place: " << warm << " s for the request ("
>             << step.get("seconds")->number
>             << " s in the engine); the same file opened cold: " << cold_seconds << " s; "
>             << points.size() << " points, " << differ << " differ bit for bit\n";
> }
>
> // Mark 132: after a row of edits, undoing all of them gives the part back. And redo the edits.
> TEST_F(ServiceDocumentTest, UndoThroughTheServiceGivesThePartBack) {
>   const std::string id = load("plate_features.stp");
>   const auto engine = fg::api::Engine::create();
>   const auto job = engine->load_file(step_path("plate_features.stp"));
>   ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded);
>   const std::vector<Vec3> points = scattered(job->scene()->field()->bounds, 600, 132);
>   const auto answers = [&] {
>     std::vector<std::string> out;
>     for (const JsonValue& s : probe(id, points)) {
>       out.push_back(std::to_string(bits(number(*s.get("value")))) + " " +
>                     std::to_string(bits(number(*s.get("error_bound")))) + " " +
>                     s.get("status")->text);
>     }
>     return out;
>   };
>   const std::string print_before =
>       parse(post("/models/" + id + "/fingerprint", "{}")).get("lines")->text;
>   const std::vector<std::string> before = answers();
>   const JsonValue document = parse(get("/models/" + id + "/document"));
>   const JsonValue* hole = round_at(document, "hole", 12.0, 12.0);
>   const JsonValue* second = round_at(document, "hole", 30.0, 12.0);
>   const JsonValue* boss = round_at(document, "boss", 48.0, 34.0);
>   ASSERT_NE(hole, nullptr);
>   ASSERT_NE(second, nullptr);
>   ASSERT_NE(boss, nullptr);
>
>   std::vector<std::vector<std::string>> after;
>   edit(id, *hole, R"("op":"resize","radius":4.5)");
>   after.push_back(answers());
>   edit(id, *second, R"("op":"move","by":[2,3,0])");
>   after.push_back(answers());
>   edit(id, *boss, R"("op":"remove")");
>   after.push_back(answers());
>   EXPECT_NE(after[0], before);
>   EXPECT_NE(after[1], after[0]);
>   EXPECT_NE(after[2], after[1]);
>   const JsonValue edited = parse(get("/models/" + id + "/document"));
>   EXPECT_EQ(edited.get("history")->get("at")->count, 3U);
>   EXPECT_EQ(edited.get("history")->get("labels")->items.size(), 4U);
>   EXPECT_EQ(round_at(edited, "hole", 12.0, 12.0)->get("now")->get("radius")->number, 4.5);
>   EXPECT_TRUE(round_at(edited, "boss", 48.0, 34.0)->get("now")->get("removed")->flag);
>   EXPECT_TRUE(parse(post("/models/" + id + "/fingerprint", "{}")).get("edits_left_out")->flag);
>
>   // Back, step by step, then forward again.
>   post("/models/" + id + "/undo", "{}");
>   EXPECT_EQ(answers(), after[1]);
>   post("/models/" + id + "/undo", "{}");
>   EXPECT_EQ(answers(), after[0]);
>   const JsonValue last = parse(post("/models/" + id + "/undo", "{}"));
>   EXPECT_EQ(last.get("at")->count, 0U);
>   EXPECT_EQ(answers(), before);
>   const JsonValue print = parse(post("/models/" + id + "/fingerprint", "{}"));
>   EXPECT_EQ(print.get("lines")->text, print_before);
>   EXPECT_FALSE(print.get("edits_left_out")->flag);
>   const JsonValue back = parse(get("/models/" + id + "/document"));
>   EXPECT_FALSE(round_at(back, "hole", 12.0, 12.0)->get("now")->get("edited")->flag);
>   post("/models/" + id + "/undo", "{}", 409);  // nothing before
>   for (std::size_t i = 0; i < after.size(); ++i) {
>     post("/models/" + id + "/redo", "{}");
>     EXPECT_EQ(answers(), after[i]) << i;
>   }
>   post("/models/" + id + "/redo", "{}", 409);  // nothing after
>   // The number of the state never comes back: three edits, three undos, three redos.
>   EXPECT_EQ(change(id), 9U);
>
>   // What cannot be edited is refused with the reason, and what is asked wrongly too.
>   bool refused = false;
>   for (const JsonValue& f : document.get("features")->get("round")->get("features")->items) {
>     if (f.get("state")->text == "recognized") continue;
>     const JsonValue why = parse(edit(id, f, R"("op":"remove")", 409));
>     EXPECT_FALSE(why.get("error")->text.empty());
>     refused = true;
>     break;
>   }
>   EXPECT_TRUE(refused) << "the plate has a feature that is not recognized for sure";
>   edit(id, *hole, R"("op":"enlarge")", 400);
>   edit(id, *hole, R"("op":"resize")", 400);
>   EXPECT_EQ(change(id), 9U);
>   std::cout << "[ measured ] three edits, undone and redone through the service: " << points.size()
>             << " points give the same bits at every step back and forward\n";
> }
>
> // Marks 138 to 141: after an edit every earlier result is marked, none is hidden, none is run
> // again by itself, a new run is current, and an undo clears no mark.
> TEST_F(ServiceDocumentTest, ResultsMadeBeforeAnEditAreMarkedUntilTheyAreRunAgain) {
>   const std::string id = load("plate_features.stp");
>   const std::string other = load("box.stp");
>   const auto run = [&] {
>     std::vector<std::string> jobs;
>     jobs.push_back(id_of(post("/models/" + id + "/deviation?name=scan.stl", stl(0.0))));
>     jobs.push_back(
>         id_of(post("/models/" + id + "/dfm", "{\"check\":\"clearance\",\"other\":" + other + "}")));
>     jobs.push_back(
>         id_of(post("/models/" + id + "/dfm", R"({"check":"walls","under":2.5,"spacing":2})")));
>     for (const std::string& j : jobs) EXPECT_EQ(ended("jobs", j), "succeeded") << j;
>     return jobs;
>   };
>   const auto marks = [&](const std::vector<std::string>& jobs) {
>     std::vector<bool> out;
>     for (const std::string& j : jobs) out.push_back(listed("jobs", j).get("stale")->flag);
>     return out;
>   };
>   const std::vector<bool> none{false, false, false};
>   const std::vector<bool> all{true, true, true};
>
>   const std::vector<std::string> first = run();
>   EXPECT_EQ(marks(first), none);
>   const JsonValue document = parse(get("/models/" + id + "/document"));
>   const JsonValue* hole = round_at(document, "hole", 12.0, 12.0);
>   ASSERT_NE(hole, nullptr);
>   const std::size_t jobs_before = parse(get("/state")).get("jobs")->items.size();
>   edit(id, *hole, R"("op":"resize","radius":4.5)");
>
>   // Mark 138: all three are marked. Mark 141: they are still there, with their results, and
>   // nothing was run in their place.
>   EXPECT_EQ(marks(first), all);
>   EXPECT_EQ(parse(get("/state")).get("jobs")->items.size(), jobs_before);
>   for (const std::string& j : first) {
>     EXPECT_EQ(listed("jobs", j).get("made_on")->count, 0U);
>     const Unpacked still = unpack(get("/jobs/" + j + "/result"));
>     EXPECT_EQ(still.meta("made_on").count, 0U);
>   }
>   // The feature check of the page is the document: it says which state it is of.
>   EXPECT_EQ(document.get("history")->get("state")->count, 0U);
>   EXPECT_EQ(parse(get("/models/" + id + "/document")).get("history")->get("state")->count, 1U);
>
>   // Mark 139: run again, each is current. The old ones stay marked.
>   const std::vector<std::string> second = run();
>   EXPECT_EQ(marks(second), none);
>   EXPECT_EQ(marks(first), all);
>   for (const std::string& j : second) EXPECT_EQ(listed("jobs", j).get("made_on")->count, 1U);
>
>   // Mark 140: back on the part the first results were made of, they are still marked. So are
>   // the ones made on the edit.
>   post("/models/" + id + "/undo", "{}");
>   EXPECT_EQ(change(id), 2U);
>   EXPECT_EQ(marks(first), all);
>   EXPECT_EQ(marks(second), all);
>   const std::vector<std::string> third = run();
>   EXPECT_EQ(marks(third), none);
>   std::cout
>       << "[ measured ] a scan overlay, a clearance check and a wall check: after an edit 3 of "
>          "3 marked, 0 shown as current; after a new run 0 of 3 marked; after an undo the "
>          "earlier 6 of 6 still marked\n";
> }
>
> // Mark 106: the read-out of a scan is the engine's, with certified apart from bound-only, and
> // the coverage of every face.
> TEST_F(ServiceDocumentTest, TheScanReadOutIsTheEnginesOwn) {
>   const std::string id = load("box.stp");
>   const Unpacked map = result(id_of(post("/models/" + id + "/deviation?name=a.stl", stl(0.1))));
>   const JsonValue& scan = map.meta("scan");
>   const std::uint64_t samples = scan.get("samples")->count;
>   EXPECT_EQ(samples, map.array<double>("value").size());
>   EXPECT_EQ(scan.get("certified")->get("count")->count +
>                 scan.get("bound_only")->get("count")->count + scan.get("unknown")->count,
>             samples);
>   EXPECT_NEAR(scan.get("certified")->get("most_out")->number, 0.1, 0.001);
>
>   // The engine, asked the same.
>   const auto engine = fg::api::Engine::create();
>   const auto job = engine->load_file(step_path("box.stp"));
>   ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded);
>   fg::api::ScanRequest asked;
>   std::string why;
>   ASSERT_TRUE(fg::io::read_stl(stl(0.1), asked.mesh, why)) << why;
>   Vec3 lo = asked.mesh.points.front();
>   Vec3 hi = lo;
>   for (const Vec3& p : asked.mesh.points) {
>     lo = {std::min(lo.x, p.x), std::min(lo.y, p.y), std::min(lo.z, p.z)};
>     hi = {std::max(hi.x, p.x), std::max(hi.y, p.y), std::max(hi.z, p.z)};
>   }
>   fg::io::refine(asked.mesh, norm(hi - lo) / 100.0, 400'000);
>   asked.options.within_mm = 0.001;
>   asked.report.spacing = norm(hi - lo) / 100.0;
>   const auto scanned = engine->scan(job->scene(), std::move(asked));
>   ASSERT_EQ(scanned->wait(), fg::api::JobState::Succeeded) << scanned->failure();
>   fg::JsonWriter w;
>   fg::api::write_json(scanned->report(), w);
>   const JsonValue own = parse(w.take());
>   for (const char* part : {"certified", "bound_only"}) {
>     for (const fg::JsonMember& member : own.get(part)->members) {
>       const JsonValue* got = scan.get(part)->get(member.first);
>       ASSERT_NE(got, nullptr) << member.first;
>       EXPECT_EQ(bits(number(*got)), bits(number(member.second))) << part << " " << member.first;
>     }
>   }
>   EXPECT_EQ(scan.get("unknown")->count, own.get("unknown")->count);
>   const JsonValue* cover = scan.get("coverage");
>   const JsonValue* own_cover = own.get("coverage");
>   for (const char* count : {"points", "covered", "flagged"}) {
>     EXPECT_EQ(cover->get(count)->count, own_cover->get(count)->count) << count;
>   }
>   ASSERT_EQ(cover->get("faces")->items.size(), own_cover->get("faces")->items.size());
>   ASSERT_EQ(cover->get("faces")->items.size(), 6U);
>   // The page's number for each face of the list.
>   ASSERT_EQ(map.meta("scan_faces").items.size(), 6U);
>   std::uint64_t flagged = 0;
>   for (std::size_t i = 0; i < 6; ++i) {
>     const JsonValue& f = cover->get("faces")->items[i];
>     EXPECT_EQ(f.get("face")->text, own_cover->get("faces")->items[i].get("face")->text);
>     EXPECT_EQ(f.get("covered")->count, own_cover->get("faces")->items[i].get("covered")->count);
>     EXPECT_GE(map.meta("scan_faces").items[i].count, 1U);
>     flagged += f.get("flagged")->flag ? 1 : 0;
>   }
>   // The STL of the test has no side at y = 0 and none at y = 30.5: two faces are never seen.
>   EXPECT_EQ(flagged, 2U);
>   EXPECT_EQ(cover->get("flagged")->count, 2U);
>   std::cout << "[ measured ] scan of the box with a step of 0.1 mm: " << samples << " samples, "
>             << scan.get("certified")->get("count")->count << " certified, "
>             << scan.get("bound_only")->get("count")->count << " bound only, "
>             << scan.get("unknown")->count << " unknown; coverage " << cover->get("covered")->count
>             << " of " << cover->get("points")->count << " points, " << flagged
>             << " of 6 faces not seen\n";
> }
>
> // Marks 111 and 117: curvature and the checks are the engine's own answers, and every number
> // of a check has its status.
> TEST_F(ServiceDocumentTest, CurvatureAndTheChecksAreTheEnginesOwnAnswers) {
>   const auto engine = fg::api::Engine::create();
>   {
>     // On the wall of the hole of radius 3 at (12, 12): from its axis to the wall.
>     const std::string id = load("plate_features.stp");
>     const auto job = engine->load_file(step_path("plate_features.stp"));
>     ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded);
>     const JsonValue hit =
>         parse(post("/models/" + id + "/pick", R"({"origin":[12,12,5],"direction":[1,0,0]})"));
>     ASSERT_TRUE(hit.get("hit")->flag);
>     const std::vector<JsonValue>& at = hit.get("sample")->get("point")->items;
>     const Vec3 p{at[0].number, at[1].number, at[2].number};
>     EXPECT_NEAR(p.x, 15.0, 1e-6);
>     fg::JsonWriter body;
>     body.begin_object().key("point").begin_array(true).exact(p.x).exact(p.y).exact(p.z);
>     body.end_array().end_object();
>     const std::string got = post("/models/" + id + "/curvature", body.take());
>     fg::JsonWriter w;
>     fg::api::write_json(fg::api::curvature(*job->scene(), p), w);
>     EXPECT_EQ(got, w.take());
>     const JsonValue c = parse(got);
>     EXPECT_TRUE(c.get("found")->flag);
>     EXPECT_EQ(c.get("by")->text, "closed form");
>     // One radius is that of the hole, and along the hole the wall is flat.
>     const double k1 = std::abs(c.get("k1")->number);
>     const double k2 = std::abs(c.get("k2")->number);
>     EXPECT_NEAR(std::max(k1, k2), 1.0 / 3.0, 1e-12);
>     EXPECT_EQ(std::min(k1, k2), 0.0);
>     std::cout << "[ measured ] curvature on the wall of the hole of radius 3: " << k1 << " and "
>               << k2 << " per mm, " << c.get("by")->text << ", the engine's own text\n";
>     post("/models/" + id + "/curvature", "{}", 400);
>   }
>   {
>     const std::string id = load("plate_features.stp");
>     const std::string other = load("box.stp");
>     const auto job = engine->load_file(step_path("plate_features.stp"));
>     const auto other_job = engine->load_file(step_path("box.stp"));
>     ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded);
>     ASSERT_EQ(other_job->wait(), fg::api::JobState::Succeeded);
>     struct Case {
>       std::string body;
>       fg::api::DfmRequest asked;
>       const char* list;  // the list of the answer whose items each carry a status
>     };
>     std::vector<Case> cases(4);
>     cases[0].body = R"({"check":"walls","under":4.5,"spacing":1.5})";
>     cases[0].asked.check = fg::api::DfmCheck::Walls;
>     cases[0].asked.under = 4.5;
>     cases[0].list = "thin";
>     cases[1].body = R"({"check":"corners","tool_radius":3,"spacing":1.5})";
>     cases[1].asked.check = fg::api::DfmCheck::Corners;
>     cases[1].asked.tool_radius = 3.0;
>     cases[1].list = "corners";
>     cases[2].body = R"({"check":"reach","way":[0,0,1],"spacing":1.5})";
>     cases[2].asked.check = fg::api::DfmCheck::Reach;
>     cases[2].list = "faces";
>     cases[3].body = "{\"check\":\"clearance\",\"other\":" + other + "}";
>     for (std::size_t i = 0; i < 3; ++i) cases[i].asked.spacing = 1.5;
>     cases[3].asked.check = fg::api::DfmCheck::Clearance;
>     cases[3].asked.other = other_job->scene();
>     cases[3].list = nullptr;
>     for (const Case& c : cases) {
>       const std::string job_id = id_of(post("/models/" + id + "/dfm", c.body));
>       ASSERT_EQ(ended("jobs", job_id), "succeeded") << c.body;
>       const std::string bytes = get("/jobs/" + job_id + "/result");
>       fg::JsonWriter w;
>       fg::api::write_json(fg::api::dfm(*job->scene(), c.asked, 2, fg::null_job_context()), w);
>       const std::string own = w.take();
>       // The engine's text is in the result as it is.
>       EXPECT_NE(bytes.find("\"dfm\":" + own), std::string::npos) << c.body << "\n"
>                                                                  << own.substr(0, 400);
>       const Unpacked answer = unpack(bytes);
>       const JsonValue& dfm = answer.meta("dfm");
>       EXPECT_EQ(listed("jobs", job_id).get("kind")->text, "dfm");
>       std::uint64_t numbers = 0;
>       if (c.list == nullptr) {
>         EXPECT_TRUE(dfm.get("status")->text == "certified" ||
>                     dfm.get("status")->text == "bound_only" ||
>                     dfm.get("status")->text == "unknown");
>         numbers = 1;
>       } else {
>         ASSERT_NE(dfm.get(c.list), nullptr) << c.body;
>         for (const JsonValue& item : dfm.get(c.list)->items) {
>           ASSERT_NE(item.get("status"), nullptr) << c.body;
>           EXPECT_FALSE(item.get("status")->text.empty());
>           ++numbers;
>         }
>       }
>       // The faces the answer names, as the page numbers them.
>       const std::vector<std::uint32_t> patch = answer.array<std::uint32_t>("patch");
>       for (const std::uint32_t p : patch) EXPECT_GE(p, 1U);
>       std::cout << "[ measured ] " << c.body << ": the engine's own text, " << numbers
>                 << " numbers each with a status, " << patch.size() << " faces named\n";
>     }
>     post("/models/" + id + "/dfm", R"({"check":"strength"})", 400);
>     post("/models/" + id + "/dfm", R"({"check":"clearance","other":999})", 404);
>   }
> }
>
> // Step #8 through the service: the three ways to a picture of the same part, each asked for by
> // its own request, each with its labels.
> TEST_F(ServiceDocumentTest, TheThreeWaysToAPictureComeFromOneService) {
>   const JsonValue info = parse(get("/info"));
>   ASSERT_EQ(info.get("surface_paths")->items.size(), 3U);
>   EXPECT_EQ(info.get("surface_paths")->items[0].text, "mesh");
>   EXPECT_EQ(info.get("surface_paths")->items[1].text, "direct");
>   EXPECT_EQ(info.get("surface_paths")->items[2].text, "witnesses");
>
>   const std::string id = load("plate_features.stp");
>   const auto engine = fg::api::Engine::create();
>   const auto job = engine->load_file(step_path("plate_features.stp"));
>   ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded);
>   const auto field = job->scene()->field();
>
>   // Today's path: the triangles.
>   const Unpacked mesh = result(id_of(post("/models/" + id + "/surface", "{}")));
>   EXPECT_GT(mesh.array<std::uint32_t>("triangles").size(), 100U);
>
>   // Plan A: one view. Every pixel labelled certified is on the surface within what it states.
>   const char* camera = R"({"camera":{"eye":[140,-90,120],"target":[39,23,5],"up":[0,0,1],
>                                        "height":110,"width":96,"rows":72}})";
>   const Unpacked direct = result(id_of(post("/models/" + id + "/direct", camera)));
>   EXPECT_EQ(direct.meta("path").text, "direct");
>   const std::vector<std::uint8_t> hit = direct.array<std::uint8_t>("hit");
>   const std::vector<float> t = direct.array<float>("t");
>   const std::vector<float> within = direct.array<float>("within");
>   const std::vector<std::uint32_t> patch = direct.array<std::uint32_t>("patch");
>   ASSERT_EQ(hit.size(), 96U * 72U);
>   ASSERT_EQ(t.size(), hit.size());
>   ASSERT_EQ(direct.array<std::int8_t>("normals").size(), 4 * hit.size());
>   fg::view::Camera eye;
>   eye.eye = {140, -90, 120};
>   eye.target = {39, 23, 5};
>   eye.height = 110;
>   eye.width = 96;
>   eye.rows = 72;
>   std::uint64_t certified = 0;
>   std::uint64_t off = 0;
>   for (std::size_t i = 0; i < hit.size(); ++i) {
>     if (hit[i] != 1) continue;
>     ++certified;
>     EXPECT_GE(patch[i], 1U);
>     const fg::view::Ray ray =
>         fg::view::ray(eye, static_cast<double>(i % 96) + 0.5, static_cast<double>(i / 96) + 0.5);
>     const fg::eval::Sample s =
>         fg::eval::evaluate(*field, ray.origin + static_cast<double>(t[i]) * ray.way).sample;
>     // `t` came as a single-precision number: that rounding is allowed for on top.
>     const double rounding = 1e-6 * (1.0 + std::abs(static_cast<double>(t[i])));
>     if (!(std::abs(s.value) <= static_cast<double>(within[i]) + s.error_bound + rounding)) ++off;
>   }
>   EXPECT_GT(certified, 500U);
>   EXPECT_EQ(off, 0U);
>   EXPECT_EQ(direct.meta("certified").count, certified);
>   // A turn of the camera: the coarse cells are not made again.
>   const char* turned = R"({"camera":{"eye":[-60,-90,120],"target":[39,23,5],"up":[0,0,1],
>                                        "height":110,"width":96,"rows":72}})";
>   const Unpacked second = result(id_of(post("/models/" + id + "/direct", turned)));
>   EXPECT_EQ(second.meta("seconds_cells").number, 0.0);
>   post("/models/" + id + "/direct", R"({"camera":{"eye":[1,1,1],"target":[1,1,1],"height":1,
>                                                    "width":4,"rows":4}})",
>        400);
>   post("/models/" + id + "/direct", R"({"camera":{"eye":[9,9,9],"target":[1,1,1],"height":1,
>                                                    "width":4000,"rows":4000}})",
>        400);
>
>   // With a cut only the side that is kept is in the picture, and a ray that comes in through the
>   // material ends on the cut (hit 4).
>   const char* halved = R"({"camera":{"eye":[140,-90,120],"target":[39,23,5],"up":[0,0,1],
>                                        "height":110,"width":96,"rows":72},
>                            "cut":{"normal":[1,0,0],"offset":39}})";
>   const Unpacked cut = result(id_of(post("/models/" + id + "/direct", halved)));
>   const std::vector<std::uint8_t> cut_hit = cut.array<std::uint8_t>("hit");
>   const std::vector<float> cut_t = cut.array<float>("t");
>   ASSERT_EQ(cut_hit.size(), hit.size());
>   std::uint64_t on_cut = 0;
>   std::uint64_t off_the_cut = 0;
>   std::uint64_t cut_away = 0;
>   for (std::size_t i = 0; i < cut_hit.size(); ++i) {
>     if (cut_hit[i] != 1 && cut_hit[i] != 4) continue;
>     const fg::view::Ray ray =
>         fg::view::ray(eye, static_cast<double>(i % 96) + 0.5, static_cast<double>(i / 96) + 0.5);
>     const Vec3 at = ray.origin + static_cast<double>(cut_t[i]) * ray.way;
>     if (cut_hit[i] == 4) {
>       ++on_cut;
>       if (std::abs(at.x - 39.0) > 1e-3) ++off_the_cut;
>     } else if (at.x > 39.0 + 1e-3) {
>       ++cut_away;
>     }
>   }
>   EXPECT_GT(on_cut, 50U);
>   EXPECT_EQ(off_the_cut, 0U);
>   EXPECT_EQ(cut_away, 0U);
>   EXPECT_EQ(cut.meta("on_cut").count, on_cut);
>   EXPECT_EQ(direct.meta("on_cut").count, 0U);
>   post("/models/" + id + "/direct",
>        R"({"camera":{"eye":[140,-90,120],"target":[39,23,5],"height":110,
>                                                    "width":96,"rows":72},
>                                         "cut":{"normal":[0,0,0],"offset":1}})",
>        400);
>
>   // Plan B: the points, each on the surface within its bound.
>   const Unpacked points =
>       result(id_of(post("/models/" + id + "/witnesses", R"({"spacing":0.75})")));
>   EXPECT_EQ(points.meta("path").text, "witnesses");
>   EXPECT_FALSE(points.meta("refilled").flag);
>   const std::vector<float> place = points.array<float>("points");
>   const std::vector<float> bound = points.array<float>("bound");
>   const std::vector<std::uint8_t> status = points.array<std::uint8_t>("status");
>   ASSERT_GT(bound.size(), 500U);
>   ASSERT_EQ(place.size(), 3 * bound.size());
>   ASSERT_EQ(points.array<float>("footprint").size(), bound.size());
>   ASSERT_EQ(points.array<std::uint32_t>("patch").size(), bound.size());
>   std::uint64_t astray = 0;
>   for (std::size_t i = 0; i < bound.size(); ++i) {
>     if (status[i] != 0) continue;
>     const Vec3 p{place[3 * i], place[3 * i + 1], place[3 * i + 2]};
>     const fg::eval::Sample s = fg::eval::evaluate(*field, p).sample;
>     // The place came as three single-precision numbers.
>     const double rounding = 2e-5;
>     if (!(std::abs(s.value) <= static_cast<double>(bound[i]) + s.error_bound + rounding)) ++astray;
>   }
>   EXPECT_EQ(astray, 0U);
>   // The piece of each point: two ends to a point, and an end that is not in use is all zeros.
>   const std::vector<std::int8_t> ends = points.array<std::int8_t>("ends");
>   const std::vector<float> ends_at = points.array<float>("ends_at");
>   const std::vector<float> footprint = points.array<float>("footprint");
>   ASSERT_EQ(ends.size(), 8 * bound.size());
>   ASSERT_EQ(ends_at.size(), 2 * bound.size());
>   std::uint64_t ended = 0;
>   std::uint64_t odd_ends = 0;
>   for (std::size_t i = 0; i < bound.size(); ++i) {
>     bool any = false;
>     for (std::size_t n = 0; n < 2; ++n) {
>       const std::int8_t* e = &ends[8 * i + 4 * n];
>       const double length = std::hypot(e[0], e[1], e[2]) / 127.0;
>       const float at = ends_at[2 * i + n];
>       if (length == 0.0) {
>         if (at != 0.0F) ++odd_ends;
>         continue;
>       }
>       any = true;
>       if (std::abs(length - 1.0) > 0.02 || !(at > 0.0F) || !(at <= footprint[i])) ++odd_ends;
>     }
>     ended += any;
>   }
>   EXPECT_GT(ended, 0U);
>   EXPECT_EQ(odd_ends, 0U);
>   EXPECT_EQ(points.meta("ended").count, ended);
>
>   // After an edit the points are filled again only where the edit changed something.
>   const JsonValue document = parse(get("/models/" + id + "/document"));
>   const JsonValue* hole = round_at(document, "hole", 12.0, 12.0);
>   ASSERT_NE(hole, nullptr);
>   edit(id, *hole, R"("op":"resize","radius":4.5)");
>   const Unpacked again = result(id_of(post("/models/" + id + "/witnesses", R"({"spacing":0.75})")));
>   EXPECT_TRUE(again.meta("refilled").flag);
>   EXPECT_GT(again.meta("refilled_cells").count, 0U);
>   EXPECT_LT(again.meta("refilled_cells").count, again.meta("cells").count / 4);
>   EXPECT_GE(again.meta("dirty").items.size(), 1U);
>   EXPECT_EQ(again.meta("made_on").count, 1U);
>   std::cout << "[ measured ] plate_features.stp through the service: triangles "
>             << mesh.array<std::uint32_t>("triangles").size() / 3 << "; direct 96 x 72 pixels, "
>             << certified << " certified hits, " << off << " off their bound, cells "
>             << direct.meta("seconds_cells").number << " s, rays "
>             << direct.meta("seconds_rays").number << " s, after a turn cells "
>             << second.meta("seconds_cells").number << " s, rays "
>             << second.meta("seconds_rays").number << " s; with a cut " << on_cut
>             << " pixels on the cut; points " << bound.size() << ", " << ended
>             << " of them end at an edge of their face, " << astray << " off their bound, made in "
>             << points.meta("seconds").number << " s; after a resize of one hole "
>             << again.meta("refilled_cells").count << " of " << again.meta("cells").count
>             << " cells filled again in " << again.meta("seconds").number << " s\n";
> }
>
> // Mark 133: what the service can be asked. Sweeps over many versions, tool sweeps of a fixture
> // and bulk batches of points stay with the command line, Python and background jobs.
> TEST_F(ServiceDocumentTest, TheRequestsAreListedAndNoneIsASweepOrABatch) {
>   const std::vector<std::string> expected = {
>       "GET /api/v1/info",
>       "GET /api/v1/state",
>       "POST /api/v1/models",
>       "DELETE /api/v1/models/ID",
>       "GET /api/v1/models/ID/view",
>       "GET /api/v1/models/ID/patches",
>       "GET /api/v1/models/ID/face",
>       "GET /api/v1/models/ID/record",
>       "GET /api/v1/models/ID/document",
>       "POST /api/v1/models/ID/set",
>       "POST /api/v1/models/ID/edit",
>       "POST /api/v1/models/ID/undo",
>       "POST /api/v1/models/ID/redo",
>       "POST /api/v1/models/ID/fingerprint",
>       "POST /api/v1/models/ID/probe",
>       "POST /api/v1/models/ID/pick",
>       "POST /api/v1/models/ID/curvature",
>       "POST /api/v1/models/ID/surface",
>       "POST /api/v1/models/ID/direct",
>       "POST /api/v1/models/ID/witnesses",
>       "POST /api/v1/models/ID/slice",
>       "POST /api/v1/models/ID/deviation",
>       "POST /api/v1/models/ID/dfm",
>       "GET /api/v1/jobs/ID/result",
>       "GET /api/v1/jobs/ID/picture",
>       "DELETE /api/v1/jobs/ID",
>   };
>   EXPECT_EQ(service_->requests(), expected);
>   for (const std::string& request : service_->requests()) {
>     for (const char* kept_out : {"sweep", "batch", "versions", "bulk"}) {
>       EXPECT_EQ(request.find(kept_out), std::string::npos) << request;
>     }
>   }
>   // One request sets the sizes of one model once: a list of versions is refused.
>   const std::string id = load_shape("block_with_hole_feature.shape.json");
>   post("/models/" + id + "/set", R"({"sizes":[{"hole_diameter":8},{"hole_diameter":9}]})", 400);
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Memory_4]] - `imports` [EXTRACTED]
- [[ServiceCardTest]] - `contains` [EXTRACTED]
- [[ServiceDocumentTest]] - `contains` [EXTRACTED]
- [[ServiceFreeformCheckTest]] - `contains` [EXTRACTED]
- [[ServiceTest]] - `contains` [EXTRACTED]
- [[TEST()_34]] - `contains` [EXTRACTED]
- [[TEST_F()]] - `contains` [EXTRACTED]
- [[Unpacked]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[bit]] - `imports` [EXTRACTED]
- [[bits()_1]] - `contains` [EXTRACTED]
- [[bricks_of()]] - `contains` [EXTRACTED]
- [[camera.h]] - `imports` [EXTRACTED]
- [[checks.h]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cli.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[crossings()_1]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[document.h]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[features_command.h]] - `imports` [EXTRACTED]
- [[fgfingerprint.h]] - `imports` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[http.h]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[iterator]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[json_value.h]] - `imports` [EXTRACTED]
- [[limits_2]] - `imports` [EXTRACTED]
- [[map_21]] - `imports` [EXTRACTED]
- [[number()_9]] - `contains` [EXTRACTED]
- [[parse()]] - `contains` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[service.h]] - `imports` [EXTRACTED]
- [[set_12]] - `imports` [EXTRACTED]
- [[slurp()]] - `contains` [EXTRACTED]
- [[sstream]] - `imports` [EXTRACTED]
- [[step()]] - `contains` [EXTRACTED]
- [[stl()]] - `contains` [EXTRACTED]
- [[stl.h]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[unpack()_1]] - `contains` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344