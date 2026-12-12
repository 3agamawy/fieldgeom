// Requirements as code (docs/specs/STEP_34.md, marks 176 to 183 and 185): a file of
// requirements beside a design, and one call that answers each with yes, no or cannot say.
#include <gtest/gtest.h>

#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#include "fieldgeom/api/document.h"
#include "fieldgeom/api/requirements.h"
#include "fieldgeom/api/scene.h"
#include "fieldgeom/core/verdict.h"
#include "fieldgeom/graph/feature.h"
#include "fieldgeom/graph/history.h"
#include "fieldgeom/graph/shape.h"

namespace {

using fg::Answer;
using fg::Proof;
using fg::Vec3;
using fg::api::NamedBody;
using fg::api::Outcome;
using fg::api::RequirementReport;
using fg::api::Requirements;
using fg::graph::Feature;
using fg::graph::Kind;
using fg::graph::NodeId;
using fg::graph::ParamId;
using fg::graph::Scalar;
using fg::graph::Shape;

// ------------------------------------------------------------------------------ the test part
// A plate of 60 x 40 x 20 about the origin, its top at z = 10, with
//   H1  a hole along z, `hole_d` across, at x = `hole_x`: a tool longer than the plate is thick
//   P1  a pocket from the top, 24 x 16 with corners rounded at `corner`, `depth` deep, its
//       middle at x = 8 and y = `pocket_y`
// and, when asked for, a strap of 6 x 40 x 4 that lies on the top across the pocket.
// Named sizes, for versions of it: hole_d, hole_x, pocket_y, pocket_z (the height of the middle
// of the pocket's tool, 25 - depth).
struct Plan {
  double hole_d = 6.0;
  double hole_x = -20.0;
  double pocket_y = 0.0;
  double depth = 8.0;
  double corner = 3.0;
  bool strap = false;
  bool hole = true;  // false: no hole and no feature H1
};
constexpr double kPocketX = 8.0;
constexpr double kTop = 10.0;
constexpr double kThick = 20.0;

struct Plate {
  Shape shape;
  NodeId block;
  NodeId drill;
  NodeId long_way;
  NodeId short_way;
  std::array<NodeId, 4> rounds;
};

Plate plate(const Plan& plan) {
  Plate out;
  fg::graph::Graph& g = out.shape.graph;
  const ParamId hole_d = g.add_param("hole_d", plan.hole_d);
  const ParamId hole_x = g.add_param("hole_x", plan.hole_x);
  const ParamId pocket_y = g.add_param("pocket_y", plan.pocket_y);
  const ParamId pocket_z = g.add_param("pocket_z", 25.0 - plan.depth);
  const double c = plan.corner;

  out.block = g.add(Kind::Box, {}, {60.0, 40.0, kThick}, "block");
  std::vector<NodeId> cuts{out.block};
  if (plan.hole) {
    out.drill = g.add(Kind::Cylinder, {}, {Scalar(hole_d), 30.0}, "drill");
    cuts.push_back(g.add(Kind::Transform, {out.drill}, {Scalar(hole_x), 0.0, 0.0}));
  }
  out.long_way = g.add(Kind::Box, {}, {24.0, 16.0 - 2.0 * c, 30.0}, "pocket, long way");
  out.short_way = g.add(Kind::Box, {}, {24.0 - 2.0 * c, 16.0, 30.0}, "pocket, short way");
  std::vector<NodeId> pieces{out.long_way, out.short_way};
  int k = 0;
  for (const double x : {-1.0, 1.0}) {
    for (const double y : {-1.0, 1.0}) {
      out.rounds[k] = g.add(Kind::Cylinder, {}, {2.0 * c, 30.0}, "pocket corner");
      pieces.push_back(
          g.add(Kind::Transform, {out.rounds[k]}, {x * (12.0 - c), y * (8.0 - c), 0.0}));
      ++k;
    }
  }
  const NodeId tool = g.add(Kind::Union, pieces, {}, "pocket tool");
  cuts.push_back(g.add(Kind::Transform, {tool}, {kPocketX, Scalar(pocket_y), Scalar(pocket_z)}));
  NodeId root = g.add(Kind::Difference, cuts, {}, "plate");
  if (plan.strap) {
    const NodeId strap = g.add(Kind::Box, {}, {6.0, 40.0, 4.0}, "strap");
    const NodeId placed = g.add(Kind::Transform, {strap}, {kPocketX, 0.0, kTop + 2.0});
    root = g.add(Kind::Union, {root, placed}, {}, "plate with a strap");
  }
  out.shape.root = root;

  std::vector<fg::graph::Command> commands;
  Feature base;
  base.name = "plate";
  base.kind = "base";
  base.makers = {out.block};
  base.faces = {{"top", 1, {out.block, 5}}, {"bottom", 1, {out.block, 4}}};
  commands.push_back(fg::graph::DeclareFeature{base});
  if (plan.hole) {
    Feature hole;
    hole.name = "H1";
    hole.kind = "hole";
    hole.makers = {out.drill};
    hole.faces = {
        {"wall", 1, {out.drill, 0}}, {"entry", 1, {out.drill, 2}}, {"exit", 1, {out.drill, 1}}};
    commands.push_back(fg::graph::DeclareFeature{hole});
  }
  Feature pocket;
  pocket.name = "P1";
  pocket.kind = "pocket";
  pocket.makers = {tool};
  pocket.faces = {{"floor", 1, {out.long_way, 4}}, {"floor", 2, {out.short_way, 4}},
                  {"wall", 1, {out.long_way, 0}},  {"wall", 2, {out.long_way, 1}},
                  {"wall", 3, {out.short_way, 2}}, {"wall", 4, {out.short_way, 3}}};
  for (std::uint32_t i = 0; i < 4; ++i) {
    pocket.faces.push_back({"floor", 3 + i, {out.rounds[i], 1}});
    pocket.faces.push_back({"wall", 5 + i, {out.rounds[i], 0}});
  }
  commands.push_back(fg::graph::DeclareFeature{pocket});
  fg::Diagnostics found;
  EXPECT_TRUE(fg::graph::apply(out.shape, commands, found))
      << (found.items().empty() ? "" : found.items()[0].message);
  return out;
}

std::shared_ptr<const fg::api::Scene> scene_of(const Shape& shape, unsigned threads = 2) {
  std::shared_ptr<const fg::api::Scene> scene = fg::api::shape_scene(
      fg::graph::to_json(shape), "plate.shape.json", fg::null_job_context(), threads);
  EXPECT_NE(scene, nullptr);
  if (scene != nullptr) {
    EXPECT_NE(scene->program, nullptr)
        << (scene->diagnostics.items().empty() ? "" : scene->diagnostics.items()[0].message);
  }
  return scene;
}

// A jaw of 10 x 40 x 20 beside the plate, `gap` from its face at x = -30.
Shape jaw_shape(double gap) {
  Shape s;
  const NodeId box = s.graph.add(Kind::Box, {}, {10.0, 40.0, kThick}, "jaw");
  s.root = s.graph.add(Kind::Transform, {box}, {-35.0 - gap, 0.0, 0.0});
  return s;
}
std::shared_ptr<const fg::api::Scene> jaw(double gap) { return scene_of(jaw_shape(gap)); }

// A round nose of 10 across, `gap` from the same face. Its nearest place is one point, which
// the search for the least distance narrows quickly; two flat faces are its slow case.
Shape nose_shape(double gap) {
  Shape s;
  const NodeId ball = s.graph.add(Kind::Sphere, {}, {10.0}, "nose");
  s.root = s.graph.add(Kind::Transform, {ball}, {-35.0 - gap, 0.0, 0.0});
  return s;
}

// The requirements of the plate, in the one form of the file.
const char* const kFile = R"({
  "schema_version": 1,
  "units": "mm",
  "spacing": 1.25,
  "requirements": [
    {"name": "walls", "kind": "wall_thickness", "at_least": 2},
    {"name": "jaw gap", "kind": "clearance", "other": "jaw", "at_least": 1},
    {"name": "corners", "kind": "corner_radius", "tool_radius": 1.5, "tool_axis": [0, 0, 1]},
    {"name": "pocket from above", "kind": "reach", "feature": "P1", "from": [0, 0, 1], "at_least": 0.95},
    {"name": "H1 stays a through hole", "kind": "feature_state", "feature": "H1", "state": "ok"},
    {"name": "P1 depth", "kind": "pocket_depth", "feature": "P1", "at_most": 1},
    {"name": "holes", "kind": "hole_depth", "at_most": 4}
  ]
}
)";

Requirements read(const std::string& text) {
  Requirements r;
  fg::Diagnostics found;
  EXPECT_TRUE(fg::api::from_json(text, r, found))
      << (found.items().empty() ? "" : found.items()[0].message);
  return r;
}

RequirementReport judged(const fg::api::Scene& scene, const Requirements& r, double gap = 2.0,
                         unsigned threads = 2) {
  const std::vector<NamedBody> others{{"jaw", jaw(gap)}};
  return fg::api::judge(scene, r, others, threads, fg::null_job_context());
}

const Outcome& outcome(const RequirementReport& report, const std::string& name) {
  for (const Outcome& o : report.outcomes) {
    if (o.name == name) return o;
  }
  ADD_FAILURE() << "no verdict called " << name;
  static const Outcome none;
  return none;
}

std::string line(const Outcome& o) {
  const fg::Verdict& v = o.verdict;
  std::string s = o.name + ": " + (o.target ? fg::to_string(v.answer) : "no target") + " (" +
                  fg::to_string(v.proof) + ")";
  if (v.has_value) s += ", value " + std::to_string(v.value) + " +- " + std::to_string(v.bound);
  if (o.has_limit) s += ", limit " + std::to_string(o.limit);
  if (v.has_place) {
    s += ", at (" + std::to_string(v.at.x) + ", " + std::to_string(v.at.y) + ", " +
         std::to_string(v.at.z) + ")";
  }
  if (!v.record.none()) s += ", face " + fg::to_text(v.record);
  if (v.points != 0) s += ", " + std::to_string(v.points) + " points";
  return s + ". " + v.why;
}

// What a yes or a no must rest on: a proof, and where a value is given, a bound that clears
// the limit. `least`: the kind asks for at least its limit.
void expect_proven(const Outcome& o) {
  const fg::Verdict& v = o.verdict;
  if (v.answer == Answer::CannotSay) {
    EXPECT_FALSE(v.why.empty()) << o.name << ": cannot say, and not why";
    return;
  }
  EXPECT_TRUE(o.target) << o.name;
  EXPECT_NE(v.proof, Proof::None) << o.name << ": " << fg::to_string(v.answer) << " with no proof";
  if (v.proof == Proof::AtPoints && v.answer == Answer::Yes) {
    EXPECT_GT(v.points, 0U) << o.name << ": a yes at points, and no points";
  }
  if (!v.has_value || !o.has_limit) return;
  EXPECT_GE(v.bound, 0.0) << o.name;
  using fg::api::RequirementKind;
  const bool least = o.kind == RequirementKind::WallThickness ||
                     o.kind == RequirementKind::Clearance ||
                     o.kind == RequirementKind::CornerRadius || o.kind == RequirementKind::Reach;
  if (o.kind == RequirementKind::Clearance) {
    // The value is the distance of two real points: the least distance is not above it.
    if (v.answer == Answer::Yes) EXPECT_GE(v.value - v.bound, o.limit) << o.name;
    if (v.answer == Answer::No) EXPECT_LT(v.value, o.limit) << o.name;
  } else if (least) {
    if (v.answer == Answer::Yes) EXPECT_GE(v.value - v.bound, o.limit) << o.name;
    if (v.answer == Answer::No) EXPECT_LT(v.value + v.bound, o.limit) << o.name;
  } else {
    if (v.answer == Answer::Yes) EXPECT_LE(v.value + v.bound, o.limit) << o.name;
    if (v.answer == Answer::No) EXPECT_GT(v.value - v.bound, o.limit) << o.name;
  }
}

double seconds_since(std::chrono::steady_clock::time_point t) {
  return std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count();
}

std::uint64_t hash_of(const std::string& bytes) {
  std::uint64_t h = 0xcbf29ce484222325ULL;
  for (const char c : bytes) {
    h ^= static_cast<unsigned char>(c);
    h *= 0x100000001b3ULL;
  }
  return h;
}

// ---------------------------------------------------------------------------------- mark 176
TEST(Requirements, AFileIsReadAndWrittenBackWithTheSameBytes) {
  const Requirements r = read(kFile);
  ASSERT_EQ(r.list.size(), 7U);
  EXPECT_EQ(fg::api::to_json(r), kFile);
  // With every optional member.
  const std::string more = R"({
  "schema_version": 1,
  "units": "mm",
  "spacing": 0.75,
  "requirements": [
    {"name": "a", "kind": "reach", "faces": ["0200001000000000", "0200001000040000"], "from": [1, 0, 0], "other": "jaw", "at_least": 0.95},
    {"name": "b", "kind": "hole_depth", "feature": "H1", "at_most": 4.5},
    {"name": "c", "kind": "clearance", "other": "jaw", "at_least": 0}
  ]
}
)";
  const Requirements m = read(more);
  EXPECT_EQ(m.spacing, 0.75);
  EXPECT_EQ(fg::api::to_json(m), more);
}

TEST(Requirements, WhatAFileMayNotHoldIsRefusedWithTheNameAndTheReason) {
  struct Case {
    const char* what;
    const char* requirement;  // the text of one requirement
    const char* name;         // what the message must hold
  };
  const Case cases[] = {
      {"an unknown kind", R"({"name": "r1", "kind": "flatness", "at_most": 1})", "r1"},
      {"a limit that is not a number",
       R"({"name": "r2", "kind": "wall_thickness", "at_least": "two"})", "r2"},
      {"no limit", R"({"name": "r3", "kind": "wall_thickness"})", "r3"},
      {"a member the kind does not take",
       R"({"name": "r4", "kind": "wall_thickness", "at_least": 2, "tool_radius": 1})", "r4"},
      {"a member nobody knows",
       R"({"name": "r5", "kind": "hole_depth", "at_most": 4, "colour": "red"})", "r5"},
      {"the wrong limit", R"({"name": "r6", "kind": "hole_depth", "at_least": 4})", "r6"},
      {"a limit below zero", R"({"name": "r7", "kind": "wall_thickness", "at_least": -1})", "r7"},
      {"no feature", R"({"name": "r8", "kind": "feature_state", "state": "ok"})", "r8"},
      {"a state that is none",
       R"({"name": "r9", "kind": "feature_state", "feature": "H1", "state": "fine"})", "r9"},
      {"no other body", R"({"name": "r10", "kind": "clearance", "at_least": 1})", "r10"},
      {"a direction of no length",
       R"({"name": "r11", "kind": "reach", "feature": "P1", "from": [0, 0, 0]})", "r11"},
      {"no faces to reach", R"({"name": "r12", "kind": "reach", "from": [0, 0, 1]})", "r12"},
      {"a record that is none",
       R"({"name": "r13", "kind": "reach", "faces": ["12"], "from": [0, 0, 1]})", "r13"},
      {"no tool", R"({"name": "r14", "kind": "corner_radius", "tool_axis": [0, 0, 1]})", "r14"},
  };
  for (const Case& c : cases) {
    const std::string text =
        std::string(R"({"schema_version": 1, "units": "mm", "requirements": [)") +
        R"({"name": "first", "kind": "hole_depth", "at_most": 4}, )" + c.requirement + "]}";
    Requirements out;
    out.spacing = 7.0;
    fg::Diagnostics found;
    EXPECT_FALSE(fg::api::from_json(text, out, found)) << c.what;
    EXPECT_EQ(out.spacing, 7.0) << c.what << ": a refused file changed what it was read into";
    EXPECT_TRUE(out.list.empty()) << c.what;
    ASSERT_FALSE(found.items().empty()) << c.what;
    const fg::Diagnostic& d = found.items()[0];
    EXPECT_EQ(d.severity, fg::Severity::Error) << c.what;
    EXPECT_EQ(d.code.rfind("requirements.", 0), 0U) << c.what << ": " << d.code;
    EXPECT_NE(d.message.find(std::string("\"") + c.name + "\""), std::string::npos)
        << c.what << ": " << d.message;
    EXPECT_EQ(d.line, 1U) << c.what;
  }
  // Of the file as a whole.
  const char* const files[] = {
      R"({"schema_version": 2, "units": "mm", "requirements": []})",
      R"({"schema_version": 1, "units": "inch", "requirements": []})",
      R"({"schema_version": 1, "units": "mm"})",
      R"({"schema_version": 1, "units": "mm", "requirements": [], "limits": {}})",
      R"({"schema_version": 1, "units": "mm", "spacing": -1, "requirements": []})",
      R"({"schema_version": 1, "units": "mm", "requirements": [{"kind": "hole_depth", "at_most": 4}]})",
      R"({"schema_version": 1, "units": "mm", "requirements": [{"name": "x", "kind": "hole_depth", "at_most": 4}, {"name": "x", "kind": "hole_depth", "at_most": 5}]})",
      "not JSON at all",
  };
  for (const char* const text : files) {
    Requirements out;
    fg::Diagnostics found;
    EXPECT_FALSE(fg::api::from_json(text, out, found)) << text;
    EXPECT_TRUE(found.has_errors()) << text;
  }
}

TEST(Requirements, ATargetThatDoesNotExistIsNamedAndNothingIsSkipped) {
  const Plate p = plate({});
  const auto scene = scene_of(p.shape);
  ASSERT_NE(scene, nullptr);
  const Requirements r = read(R"({
  "schema_version": 1,
  "units": "mm",
  "requirements": [
    {"name": "no such hole", "kind": "feature_state", "feature": "H7", "state": "ok"},
    {"name": "no such body", "kind": "clearance", "other": "clamp", "at_least": 1},
    {"name": "no such pocket", "kind": "pocket_depth", "feature": "P9", "at_most": 1},
    {"name": "a hole is no pocket", "kind": "pocket_depth", "feature": "H1", "at_most": 1},
    {"name": "no such face", "kind": "reach", "feature": "P9", "from": [0, 0, 1]},
    {"name": "holes", "kind": "hole_depth", "at_most": 4}
  ]
}
)");
  const RequirementReport report = judged(*scene, r);
  ASSERT_EQ(report.outcomes.size(), r.list.size()) << "requirements skipped silently";
  EXPECT_EQ(report.no_target, 5U);
  EXPECT_EQ(report.yes, 1U);
  const char* const wanted[] = {"H7", "clamp", "P9", "H1", "P9"};
  for (std::size_t i = 0; i < 5; ++i) {
    const Outcome& o = report.outcomes[i];
    EXPECT_EQ(o.name, r.list[i].name);
    EXPECT_FALSE(o.target) << o.name;
    EXPECT_EQ(o.verdict.answer, Answer::CannotSay) << o.name;
    EXPECT_NE(o.verdict.why.find(wanted[i]), std::string::npos) << o.name << ": " << o.verdict.why;
    std::cout << "[ measured ] " << line(o) << "\n";
  }
}

// ---------------------------------------------------------------------------------- mark 178
TEST(Requirements, ADesignThatMeetsEverythingIsAnsweredYesWithProof) {
  const Plate p = plate({});
  const auto scene = scene_of(p.shape);
  ASSERT_NE(scene, nullptr);
  Requirements r = read(kFile);
  r.spacing = 0.0;  // the engine's own choice: a 96th of the longest side
  const auto start = std::chrono::steady_clock::now();
  const RequirementReport report = judged(*scene, r);
  const double took = seconds_since(start);
  ASSERT_TRUE(report.note.empty()) << report.note;
  ASSERT_EQ(report.outcomes.size(), 7U);
  for (const Outcome& o : report.outcomes) {
    std::cout << "[ measured ] " << line(o) << "\n";
    EXPECT_TRUE(o.target) << o.name;
    EXPECT_EQ(o.verdict.answer, Answer::Yes) << line(o);
    expect_proven(o);
  }
  EXPECT_EQ(report.yes, 7U);
  EXPECT_EQ(report.no + report.cannot_say + report.no_target, 0U);
  // What is known of the plate, held against what was measured.
  const Outcome& gap = outcome(report, "jaw gap");
  EXPECT_EQ(gap.verdict.proof, Proof::Everywhere);
  EXPECT_NEAR(gap.verdict.value, 2.0, gap.verdict.bound + 1e-12);
  const Outcome& holes = outcome(report, "holes");
  EXPECT_EQ(holes.verdict.proof, Proof::Everywhere);
  EXPECT_NEAR(holes.verdict.value, kThick / 6.0, holes.verdict.bound + 1e-12);
  const Outcome& pocket = outcome(report, "P1 depth");
  EXPECT_NEAR(pocket.verdict.value, 8.0 / 16.0, pocket.verdict.bound + 1e-12);
  const Outcome& corners = outcome(report, "corners");
  EXPECT_NEAR(corners.verdict.value, 3.0, corners.verdict.bound + 1e-12);
  EXPECT_EQ(outcome(report, "walls").verdict.proof, Proof::AtPoints);
  EXPECT_GT(report.points, 0U);
  EXPECT_GT(report.spacing, 0.0);
  // Mark 185.
  std::cout << "[ measured ] one call, 7 requirements, " << report.points << " points "
            << report.spacing << " mm apart, 2 threads: " << took << " s (the call says "
            << report.seconds << " s)\n";
  EXPECT_GT(report.seconds, 0.0);
  EXPECT_LE(report.seconds, took);
}

// ---------------------------------------------------------------------------------- mark 177
TEST(Requirements, EveryPlantedViolationIsAnsweredNoByItsNameWithThePlace) {
  const Requirements r = read(kFile);
  struct Case {
    const char* what;
    const char* name;  // the requirement it breaks
    Plan plan;
    double gap = 2.0;
  };
  std::vector<Case> cases;
  {
    Case c{"a wall too thin", "walls", {}};
    c.plan.pocket_y = 11.0;  // 1 mm is left between the pocket and the side at y = 20
    cases.push_back(c);
    c = {"two bodies too near", "jaw gap", {}};
    c.gap = 0.4;
    cases.push_back(c);
    c = {"a corner too tight for the tool", "corners", {}};
    c.plan.corner = 1.0;
    cases.push_back(c);
    c = {"a face out of reach", "pocket from above", {}};
    c.plan.strap = true;
    cases.push_back(c);
    c = {"a hole that breaks out", "H1 stays a through hole", {}};
    c.plan.hole_x = -28.5;  // its wall passes the side at x = -30
    cases.push_back(c);
    c = {"a pocket too deep for its width", "P1 depth", {}};
    c.plan.depth = 17.0;  // 17 deep and 16 wide
    cases.push_back(c);
    c = {"a hole too deep for its diameter", "holes", {}};
    c.plan.hole_d = 4.0;  // 20 deep and 4 across
    cases.push_back(c);
  }
  for (const Case& c : cases) {
    SCOPED_TRACE(c.what);
    const Plate p = plate(c.plan);
    const auto scene = scene_of(p.shape);
    ASSERT_NE(scene, nullptr);
    const RequirementReport report = judged(*scene, r, c.gap);
    ASSERT_EQ(report.outcomes.size(), 7U);
    const Outcome& o = outcome(report, c.name);
    std::cout << "[ measured ] " << c.what << ". " << line(o) << "\n";
    for (const Outcome& other : report.outcomes) {
      expect_proven(other);
      if (other.name != o.name && other.verdict.answer != Answer::Yes) {
        std::cout << "[ measured ]   also: " << line(other) << "\n";
      }
    }
    const fg::Verdict& v = o.verdict;
    ASSERT_EQ(v.answer, Answer::No) << line(o);
    EXPECT_TRUE(v.has_place);
    EXPECT_FALSE(v.record.none());
    const double s = report.spacing;
    const std::string name = c.name;
    if (name == "walls") {
      EXPECT_NEAR(v.value, 1.0, v.bound + 1e-12);
      EXPECT_LE(v.bound, 1e-3);
      // On one of the two faces of the thin wall: the pocket's wall at y = 19, the side at 20.
      EXPECT_GE(v.at.y, 19.0 - 1e-6);
      EXPECT_LE(v.at.y, 20.0 + 1e-6);
      EXPECT_GE(v.at.x, kPocketX - 12.0 - s);
      EXPECT_LE(v.at.x, kPocketX + 12.0 + s);
      EXPECT_GE(v.at.z, kTop - 8.0 - s);
    } else if (name == "jaw gap") {
      // The distance of two real points, and a bound no wider than the limit needs: half of it.
      EXPECT_NEAR(v.value, 0.4, 1e-9);
      EXPECT_LE(v.bound, 0.5 + 1e-9);
      EXPECT_NEAR(v.at.x, -30.0, 0.01) << "on the face of the plate that looks at the jaw";
      EXPECT_EQ(v.record.node(), p.block.v);
      EXPECT_EQ(v.record.face(), 0U);
      EXPECT_EQ(v.proof, Proof::Everywhere);
    } else if (name == "corners") {
      EXPECT_NEAR(v.value, 1.0, v.bound + 1e-12);
      EXPECT_LE(v.bound, 1e-6);
      bool of_a_corner = false;
      for (const NodeId round : p.rounds) of_a_corner = of_a_corner || v.record.node() == round.v;
      EXPECT_TRUE(of_a_corner) << "the face is the round of one of the pocket's corners";
      // On that round: 1 mm from the axis of one of the four.
      double nearest = 1e9;
      for (const double x : {-11.0, 11.0}) {
        for (const double y : {-7.0, 7.0}) {
          nearest = std::min(nearest, std::hypot(v.at.x - (kPocketX + x), v.at.y - y));
        }
      }
      EXPECT_NEAR(nearest, 1.0, 1e-3);
    } else if (name == "pocket from above") {
      EXPECT_LT(v.value, 1.0);
      // Under the strap, which is 6 wide about x = 8, on the pocket's floor or one of its walls.
      EXPECT_LE(std::abs(v.at.x - kPocketX), 3.0 + s);
      EXPECT_LE(v.at.z, kTop + 1e-6);
      EXPECT_EQ(v.proof, Proof::AtPoints);
    } else if (name == "H1 stays a through hole") {
      EXPECT_EQ(v.record.node(), p.drill.v);
      EXPECT_EQ(v.record.face(), 0U) << "the wall of the hole";
      // A place where the wall is cut away: on the drill, 3 mm from its axis, outside the plate.
      EXPECT_NEAR(std::hypot(v.at.x + 28.5, v.at.y), 3.0, 1e-6);
      EXPECT_LE(v.at.x, -30.0 + 1e-6);
    } else if (name == "P1 depth") {
      EXPECT_NEAR(v.value, 17.0 / 16.0, v.bound + 1e-12);
      EXPECT_LE(v.bound, 1e-6);
      EXPECT_NEAR(v.at.z, kTop - 17.0, 1e-6) << "on the floor of the pocket";
      EXPECT_LE(std::hypot(v.at.x - kPocketX, v.at.y), 1.0) << "in its middle";
    } else if (name == "holes") {
      EXPECT_NEAR(v.value, 5.0, v.bound + 1e-12);
      EXPECT_LE(v.bound, 1e-6);
      EXPECT_EQ(v.record.node(), p.drill.v);
      EXPECT_NEAR(std::hypot(v.at.x + 20.0, v.at.y), 0.0, 1e-9) << "on the axis of the hole";
      EXPECT_EQ(v.proof, Proof::Everywhere);
    }
  }
}

// ---------------------------------------------------------------------------------- mark 179
TEST(Requirements, ALimitInsideTheBoundIsAnsweredCannotSay) {
  // The true values are known: the gap, 20 over the hole's diameter, the depth over 16, the
  // tightest radius, and a wall of 1 mm. A limit is put at the value itself and a little to
  // either side of it, on seeded designs. An answer against the truth, or one without proof: 0.
  using fg::api::RequirementKind;
  std::mt19937_64 seed(34);
  std::uniform_real_distribution<double> unit(0.0, 1.0);
  int wrong = 0;
  int unproven = 0;
  int at_the_value = 0;
  int cannot_say_at_the_value = 0;
  int answers = 0;
  const double shifts[] = {0.0, -1e-13, 1e-13, -0.02, 0.02};
  for (int round = 0; round < 4; ++round) {
    Plan plan;
    plan.hole_d = 4.0 + 4.0 * unit(seed);
    plan.depth = 4.0 + 8.0 * unit(seed);
    plan.corner = 2.0 + 1.5 * unit(seed);
    plan.pocket_y = 11.0;  // a wall of 1 mm
    const double gap = 0.5 + 2.0 * unit(seed);
    const Plate p = plate(plan);
    const auto scene = scene_of(p.shape);
    ASSERT_NE(scene, nullptr);
    struct Truth {
      const char* name;
      RequirementKind kind;
      bool least;  // the kind asks for at least its limit
      double value;
    };
    const Truth truths[] = {
        {"gap", RequirementKind::Clearance, true, gap},
        {"hole", RequirementKind::HoleDepth, false, kThick / plan.hole_d},
        {"pocket", RequirementKind::PocketDepth, false, plan.depth / 16.0},
        // The wall of the hole is an inside corner too, of the hole's radius.
        {"corner", RequirementKind::CornerRadius, true, std::min(plan.corner, 0.5 * plan.hole_d)},
        {"wall", RequirementKind::WallThickness, true, 1.0},
    };
    // Every limit in one call: the points of the part are found once.
    struct Asked {
      const Truth* truth;
      double shift;
      double limit;
    };
    std::vector<Asked> asked;
    Requirements r;
    r.spacing = 1.25;
    for (const Truth& t : truths) {
      for (const double shift : shifts) {
        fg::api::Requirement q;
        q.name = std::string(t.name) + " " + std::to_string(asked.size());
        q.kind = t.kind;
        const double limit = t.value * (1.0 + shift);
        if (t.kind == RequirementKind::CornerRadius) {
          q.tool_radius = limit;
        } else {
          q.limit = limit;
          q.has_limit = true;
        }
        if (t.kind == RequirementKind::Clearance) q.other = "jaw";
        if (t.kind == RequirementKind::PocketDepth) q.feature = "P1";
        r.list.push_back(q);
        asked.push_back({&t, shift, limit});
      }
    }
    const std::vector<NamedBody> others{{"jaw", scene_of(nose_shape(gap))}};
    const RequirementReport report = fg::api::judge(*scene, r, others, 2, fg::null_job_context());
    ASSERT_EQ(report.outcomes.size(), asked.size());
    for (std::size_t i = 0; i < asked.size(); ++i) {
      const Outcome& o = report.outcomes[i];
      const Truth& t = *asked[i].truth;
      const double shift = asked[i].shift;
      // What is true of the part as it was made.
      const bool holds = t.least ? t.value >= asked[i].limit : t.value <= asked[i].limit;
      ++answers;
      const fg::Verdict& v = o.verdict;
      if (v.answer != Answer::CannotSay && v.proof == Proof::None) ++unproven;
      if (std::abs(shift) > 1e-6) {
        // Clear of the value: an answer against the truth is a fault.
        if ((v.answer == Answer::Yes && !holds) || (v.answer == Answer::No && holds)) {
          ++wrong;
          ADD_FAILURE() << "round " << round << ", shift " << shift << ": " << line(o);
        }
      } else {
        // At the value, give or take rounding: nothing can prove either answer.
        ++at_the_value;
        cannot_say_at_the_value += v.answer == Answer::CannotSay ? 1 : 0;
        EXPECT_EQ(v.answer, Answer::CannotSay)
            << "round " << round << ", shift " << shift << ": " << line(o);
      }
    }
  }
  EXPECT_EQ(wrong, 0);
  EXPECT_EQ(unproven, 0);
  std::cout << "[ measured ] " << answers << " answers on 4 seeded plates: " << wrong
            << " against the truth, " << unproven << " yes or no without proof, "
            << cannot_say_at_the_value << " of " << at_the_value
            << " cannot say with the limit at the value\n";
}

// ---------------------------------------------------------------------------------- mark 181
TEST(Requirements, TheSameBytesOnEveryRunWithAnyNumberOfThreads) {
  const Plate p = plate({});
  const Requirements r = read(kFile);
  std::string first;
  for (const unsigned threads : {1U, 2U, 3U, 2U}) {
    const auto scene = scene_of(p.shape, threads);
    ASSERT_NE(scene, nullptr);
    const std::string bytes = fg::api::to_json(judged(*scene, r, 2.0, threads));
    if (first.empty()) first = bytes;
    EXPECT_EQ(bytes, first) << threads << " threads";
  }
  EXPECT_EQ(first.find("seconds"), std::string::npos) << "no time in the bytes";
  // Pinned: MSVC and clang-cl give this one number.
  std::cout << "[ measured ] " << first.size() << " bytes, hash 0x" << std::hex << hash_of(first)
            << std::dec << "\n";
  EXPECT_EQ(hash_of(first), 0xac26176c44281b12ULL) << first;
}

// ---------------------------------------------------------------------------------- mark 180
TEST(Requirements, ABatchOfVersionsGivesEachTheBytesItGivesAlone) {
  const Plate p = plate({});
  const auto scene = scene_of(p.shape);
  ASSERT_NE(scene, nullptr);
  Requirements r = read(kFile);
  r.spacing = 5.0;  // coarse: 200 calls are made here
  std::mt19937_64 seed(180);
  std::uniform_real_distribution<double> unit(0.0, 1.0);
  std::vector<std::vector<fg::api::NewSize>> versions;
  std::vector<Plan> plans;
  for (int i = 0; i < 100; ++i) {
    Plan plan;
    plan.hole_d = 3.5 + 4.0 * unit(seed);
    plan.pocket_y = -4.0 + 15.5 * unit(seed);  // up to 0.5 mm from the side
    plan.depth = 5.0 + 13.0 * unit(seed);
    plan.hole_x = -27.0 + 9.0 * unit(seed);
    plans.push_back(plan);
    versions.push_back({{"hole_d", plan.hole_d},
                        {"pocket_y", plan.pocket_y},
                        {"pocket_z", 25.0 - plan.depth},
                        {"hole_x", plan.hole_x}});
  }
  // One that cannot be built.
  versions.push_back({{"no_such_size", 1.0}});
  const std::vector<NamedBody> others{{"jaw", scene_of(nose_shape(2.0))}};
  auto start = std::chrono::steady_clock::now();
  const std::vector<RequirementReport> batch =
      fg::api::judge_versions(*scene, r, others, versions, 2, fg::null_job_context());
  const double together = seconds_since(start);
  ASSERT_EQ(batch.size(), versions.size());
  int differ = 0;
  std::uint32_t yes = 0;
  std::uint32_t no = 0;
  std::uint32_t cannot = 0;
  int all_yes = 0;
  start = std::chrono::steady_clock::now();
  for (std::size_t i = 0; i < plans.size(); ++i) {
    // Alone: the version written as a file of its own and opened from nothing.
    const auto alone = scene_of(plate(plans[i]).shape);
    ASSERT_NE(alone, nullptr);
    const std::string bytes =
        fg::api::to_json(fg::api::judge(*alone, r, others, 2, fg::null_job_context()));
    if (bytes != fg::api::to_json(batch[i])) {
      ++differ;
      if (differ == 1)
        ADD_FAILURE() << "version " << i << ":\n"
                      << bytes << "\nin the batch:\n"
                      << fg::api::to_json(batch[i]);
    }
    yes += batch[i].yes;
    no += batch[i].no;
    cannot += batch[i].cannot_say + batch[i].no_target;
    all_yes += batch[i].yes == 7 ? 1 : 0;
    ASSERT_EQ(batch[i].outcomes.size(), 7U);
  }
  const double one_by_one = seconds_since(start);
  EXPECT_EQ(differ, 0);
  const RequirementReport& refused = batch.back();
  EXPECT_FALSE(refused.note.empty());
  ASSERT_EQ(refused.outcomes.size(), 7U);
  for (const Outcome& o : refused.outcomes) EXPECT_EQ(o.verdict.answer, Answer::CannotSay);
  std::cout << "[ measured ] 100 versions in one call: " << together << " s, 2 threads; one by "
            << "one from their files: " << one_by_one << " s; versions that differ: " << differ
            << "\n[ measured ] of 700 verdicts: " << yes << " yes, " << no << " no, " << cannot
            << " cannot say or no target; versions that meet all seven: " << all_yes << "\n";
}

// ---------------------------------------------------------------------------------- mark 182
TEST(Requirements, ATargetThatAnEditRemovedIsNoTargetAndEarlierVerdictsAreStale) {
  const Requirements r = read(kFile);
  Plate p = plate({});
  {
    const auto scene = scene_of(p.shape);
    ASSERT_NE(scene, nullptr);
    const RequirementReport before = judged(*scene, r);
    EXPECT_EQ(before.yes, 7U);
  }
  // The feature H1 is taken out of the records: the hole is still cut, and nothing calls it H1.
  fg::graph::FeatureId h1;
  for (const Feature& f : p.shape.features.list) {
    if (f.name == "H1") h1 = f.id;
  }
  fg::Diagnostics found;
  const std::vector<fg::graph::Command> remove{fg::graph::RemoveFeature{h1}};
  ASSERT_TRUE(fg::graph::apply(p.shape, remove, found));
  {
    const auto scene = scene_of(p.shape);
    ASSERT_NE(scene, nullptr);
    const RequirementReport after = judged(*scene, r);
    const Outcome& state = outcome(after, "H1 stays a through hole");
    EXPECT_FALSE(state.target);
    EXPECT_NE(state.verdict.answer, Answer::Yes);
    EXPECT_NE(state.verdict.why.find("H1"), std::string::npos) << state.verdict.why;
    EXPECT_EQ(after.no_target, 1U);
    // The hole is still there, and "holes" asks about every hole: it still has its target.
    EXPECT_EQ(outcome(after, "holes").verdict.answer, Answer::Yes);
  }
  // The hole itself is taken out: the plate has no hole at all.
  Plan none;
  none.hole = false;
  {
    const auto scene = scene_of(plate(none).shape);
    ASSERT_NE(scene, nullptr);
    const RequirementReport after = judged(*scene, r);
    for (const char* const name : {"H1 stays a through hole", "holes"}) {
      const Outcome& o = outcome(after, name);
      EXPECT_FALSE(o.target) << name;
      EXPECT_NE(o.verdict.answer, Answer::Yes) << name;
      std::cout << "[ measured ] " << line(o) << "\n";
    }
    EXPECT_EQ(after.no_target, 2U);
    EXPECT_EQ(after.yes, 5U);
  }
  // An edit of a size: the verdicts made before it are stale, and those made after it are not.
  const std::shared_ptr<fg::api::Document> document =
      fg::api::Document::open(scene_of(plate({}).shape));
  const std::vector<NamedBody> others{{"jaw", jaw(2.0)}};
  const RequirementReport first = fg::api::judge(*document, r, others, 2, fg::null_job_context());
  EXPECT_EQ(first.yes, 7U);
  EXPECT_FALSE(fg::api::stale(first, *document));
  std::string why;
  const std::vector<fg::api::NewSize> thinner{{"hole_d", 4.0}};
  ASSERT_TRUE(document->set(thinner, why)) << why;
  EXPECT_TRUE(fg::api::stale(first, *document));
  const RequirementReport second = fg::api::judge(*document, r, others, 2, fg::null_job_context());
  EXPECT_FALSE(fg::api::stale(second, *document));
  EXPECT_EQ(outcome(second, "holes").verdict.answer, Answer::No);
  // Back to the size it had: the first verdicts stay stale until the call is made again (U50).
  ASSERT_TRUE(document->undo());
  EXPECT_TRUE(fg::api::stale(first, *document));
  EXPECT_TRUE(fg::api::stale(second, *document));
}

// ---------------------------------------------------------------------------------- mark 183
TEST(Requirements, OneFormOfVerdictForADesignAndForACut) {
  // Yes and no only where the bound clears the limit.
  EXPECT_EQ(fg::at_least(2.0, 0.1, 1.9).answer, Answer::Yes);
  EXPECT_EQ(fg::at_least(2.0, 0.1, 1.95).answer, Answer::CannotSay);
  EXPECT_EQ(fg::at_least(2.0, 0.1, 2.05).answer, Answer::CannotSay);
  EXPECT_EQ(fg::at_least(2.0, 0.1, 2.2).answer, Answer::No);
  EXPECT_EQ(fg::at_most(2.0, 0.1, 2.1).answer, Answer::Yes);
  EXPECT_EQ(fg::at_most(2.0, 0.1, 2.05).answer, Answer::CannotSay);
  EXPECT_EQ(fg::at_most(2.0, 0.1, 1.8).answer, Answer::No);
  EXPECT_EQ(fg::at_least(std::nan(""), 0.1, 1.0).answer, Answer::CannotSay);
  EXPECT_EQ(fg::at_most(2.0, -1.0, 3.0).answer, Answer::CannotSay);
  EXPECT_FALSE(fg::at_least(2.0, 0.1, 2.05).why.empty());

  // A verdict about a cut, made by hand as C3 will make its flags: what is left on a face after
  // a cut is at most 0.05 mm, on a surface a move of a tool made. It is written with the members
  // a verdict about a design has, and no other.
  fg::Verdict cut = fg::at_most(0.031, 0.002, 0.05);
  cut.proof = Proof::Everywhere;
  cut.has_place = true;
  cut.at = {1.0, 2.0, 3.0};
  cut.record = fg::PatchId(fg::SurfaceRole::SweptCut, 17, 0, 0);
  const auto members = [](const fg::Verdict& v) {
    fg::JsonWriter w;
    w.begin_object();
    fg::write_members(v, w);
    w.end_object();
    fg::JsonValue value;
    fg::JsonError error;
    EXPECT_TRUE(fg::parse_json(w.take(), value, error)) << error.message;
    std::vector<std::string> names;
    for (const fg::JsonMember& m : value.members) names.push_back(m.first);
    return names;
  };
  const Plate p = plate({});
  const auto scene = scene_of(p.shape);
  ASSERT_NE(scene, nullptr);
  const RequirementReport report = judged(*scene, read(kFile));
  const std::vector<std::string> wanted{"answer", "proof",  "value",   "bound", "at",
                                        "face",   "points", "spacing", "why"};
  EXPECT_EQ(members(cut), wanted);
  for (const Outcome& o : report.outcomes) EXPECT_EQ(members(o.verdict), wanted) << o.name;
}

// The plate, its jaw and its requirements as files, for the tests of the command line, Python
// and the service (mark 184). They hold the bytes these tests work with: with
// FG_WRITE_TEST_DATA set they are written, and on every run they are compared.
TEST(Requirements, TheStoredFilesAreThePlateOfTheseTests) {
  const std::filesystem::path folder = std::filesystem::path(FG_TEST_DATA_DIR) / "requirements";
  const std::pair<const char*, std::string> files[] = {
      {"plate.shape.json", fg::graph::to_json(plate({}).shape)},
      {"jaw.shape.json", fg::graph::to_json(jaw_shape(2.0))},
      {"plate.requirements.json", kFile},
  };
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4996)  // getenv: read here only, never written
#endif
  const bool write = std::getenv("FG_WRITE_TEST_DATA") != nullptr;
#ifdef _MSC_VER
#pragma warning(pop)
#endif
  for (const auto& [name, bytes] : files) {
    if (write) {
      std::filesystem::create_directories(folder);
      std::ofstream(folder / name, std::ios::binary) << bytes;
    }
    std::ifstream in(folder / name, std::ios::binary);
    std::ostringstream all;
    all << in.rdbuf();
    EXPECT_EQ(all.str(), bytes) << name;
  }
}

}  // namespace
