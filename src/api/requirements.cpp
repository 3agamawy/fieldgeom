// Requirements as code: the file, and the call that answers it (docs/specs/STEP_34.md).
#include "fieldgeom/api/requirements.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <limits>
#include <map>
#include <numbers>
#include <set>
#include <utility>

#include "fieldgeom/api/document.h"
#include "fieldgeom/brep/model.h"
#include "fieldgeom/compile/program.h"
#include "fieldgeom/core/json_value.h"
#include "fieldgeom/dfm/dfm.h"
#include "fieldgeom/eval/evaluator.h"
#include "fieldgeom/feature/check.h"
#include "fieldgeom/feature/recognise.h"
#include "fieldgeom/graph/feature.h"
#include "fieldgeom/graph/shape.h"
#include "fieldgeom/mesh/export.h"
#include "fieldgeom/query/curvature.h"
#include "fieldgeom/query/query.h"
#include "fieldgeom/view/witness.h"

namespace fg::api {
namespace {

constexpr const char* kKindNames[kRequirementKinds] = {
    "wall_thickness", "clearance",    "corner_radius", "reach",
    "feature_state",  "pocket_depth", "hole_depth",
};

// What a requirement of each kind may hold beside its name and its kind.
struct Takes {
  bool feature = false;
  bool faces = false;
  bool other = false;
  bool tool = false;  // "tool_radius" and "tool_axis"
  bool from = false;
  bool state = false;
  const char* limit = nullptr;  // "at_least" or "at_most"
  bool limit_needed = false;
};
constexpr Takes takes(RequirementKind k) {
  switch (k) {
    case RequirementKind::WallThickness:
      return {.limit = "at_least", .limit_needed = true};
    case RequirementKind::Clearance:
      return {.other = true, .limit = "at_least", .limit_needed = true};
    case RequirementKind::CornerRadius:
      return {.tool = true};
    case RequirementKind::Reach:
      return {.feature = true, .faces = true, .other = true, .from = true, .limit = "at_least"};
    case RequirementKind::FeatureState:
      return {.feature = true, .state = true};
    case RequirementKind::PocketDepth:
    case RequirementKind::HoleDepth:
      return {.feature = true, .limit = "at_most", .limit_needed = true};
  }
  return {};
}

Vec3 unit(const Vec3& v) {
  const double n = norm(v);
  return n > 0.0 ? v / n : Vec3{};
}

// A number as the files write it: the shortest form that reads back exactly.
std::string num(double value) {
  JsonWriter w;
  w.number(value);
  std::string s = w.take();
  while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
  return s;
}

bool state_of(std::string_view text, feature::State& out) {
  for (const feature::State s :
       {feature::State::Ok, feature::State::Changed, feature::State::Broken,
        feature::State::NotChecked, feature::State::Waiting, feature::State::Missing}) {
    if (feature::state_name(s) == text) {
      out = s;
      return true;
    }
  }
  return false;
}

// ------------------------------------------------------------------------------ reading a file
struct Reader {
  Diagnostics& found;
  bool refuse(std::string_view code, std::uint32_t line, std::string message) {
    found.add(Severity::Error, code, {}, line, std::move(message),
              "the file is not used: no requirement of it is answered");
    return false;
  }
};

bool number_of(const JsonValue* v, double& out) {
  if (v == nullptr || v->type != JsonValue::Type::Number || !std::isfinite(v->number)) return false;
  out = v->number;
  return true;
}
bool text_of(const JsonValue* v, std::string& out) {
  if (v == nullptr || v->type != JsonValue::Type::String || v->text.empty()) return false;
  out = v->text;
  return true;
}
bool way_of(const JsonValue* v, Vec3& out) {
  if (v == nullptr || v->type != JsonValue::Type::Array || v->items.size() != 3) return false;
  double n[3] = {0.0, 0.0, 0.0};
  for (int i = 0; i < 3; ++i) {
    if (!number_of(&v->items[static_cast<std::size_t>(i)], n[i])) return false;
  }
  out = {n[0], n[1], n[2]};
  return norm(out) > 0.0;
}

bool read_one(const JsonValue& item, std::size_t number, Requirement& q, Reader& r) {
  const std::string nth = "requirement number " + std::to_string(number);
  if (item.type != JsonValue::Type::Object) {
    return r.refuse("requirements.form", item.line, nth + " is not an object");
  }
  if (!text_of(item.get("name"), q.name)) {
    return r.refuse("requirements.name", item.line, nth + " has no name");
  }
  q.line = item.line;
  const std::string who = "requirement \"" + q.name + "\"";
  const JsonValue* kind = item.get("kind");
  if (kind == nullptr || kind->type != JsonValue::Type::String ||
      !requirement_kind(kind->text, q.kind)) {
    std::string known;
    for (const char* const name : kKindNames)
      known += std::string(known.empty() ? "" : ", ") + name;
    return r.refuse("requirements.kind", item.line,
                    who + ": its kind " +
                        (kind != nullptr && kind->type == JsonValue::Type::String
                             ? "\"" + kind->text + "\" is not known"
                             : std::string("is missing")) +
                        ". The kinds are " + known);
  }
  const Takes t = takes(q.kind);
  const std::string a_kind = std::string("a ") + to_string(q.kind);
  for (const JsonMember& m : item.members) {
    const std::string& key = m.first;
    const bool known = key == "name" || key == "kind" || (t.feature && key == "feature") ||
                       (t.faces && key == "faces") || (t.other && key == "other") ||
                       (t.tool && (key == "tool_radius" || key == "tool_axis")) ||
                       (t.from && key == "from") || (t.state && key == "state") ||
                       (t.limit != nullptr && key == t.limit);
    if (!known) {
      return r.refuse("requirements.member", m.second.line,
                      who + ": " + a_kind + " does not take \"" + key + "\"");
    }
  }
  if (t.limit != nullptr) {
    const JsonValue* limit = item.get(t.limit);
    const std::string name = std::string("\"") + t.limit + "\"";
    if (limit == nullptr && t.limit_needed) {
      return r.refuse("requirements.limit", item.line,
                      who + ": " + a_kind + " needs its limit, " + name + ", a number");
    }
    if (limit != nullptr) {
      if (!number_of(limit, q.limit)) {
        return r.refuse("requirements.limit", limit->line, who + ": " + name + " is not a number");
      }
      q.has_limit = true;
      const bool share = q.kind == RequirementKind::Reach;
      const bool zero_too = q.kind == RequirementKind::Clearance;
      if (q.limit < 0.0 || (q.limit == 0.0 && !zero_too) || (share && q.limit > 1.0)) {
        return r.refuse("requirements.limit", limit->line,
                        who + ": " + name + " is " + num(q.limit) + ", and it must be " +
                            (share      ? "a share above 0 and up to 1"
                             : zero_too ? "0 or more"
                                        : "above 0"));
      }
    }
  }
  if (item.get("feature") != nullptr && !text_of(item.get("feature"), q.feature)) {
    return r.refuse("requirements.target", item.line, who + ": \"feature\" is not a name");
  }
  if (item.get("other") != nullptr && !text_of(item.get("other"), q.other)) {
    return r.refuse("requirements.target", item.line, who + ": \"other\" is not a name");
  }
  if (const JsonValue* faces = item.get("faces"); faces != nullptr) {
    if (faces->type != JsonValue::Type::Array || faces->items.empty()) {
      return r.refuse("requirements.target", faces->line,
                      who + ": \"faces\" is not a list of records");
    }
    for (const JsonValue& f : faces->items) {
      const std::optional<PatchId> record =
          f.type == JsonValue::Type::String ? patch_from_text(f.text) : std::nullopt;
      if (!record.has_value() || record->none()) {
        return r.refuse("requirements.target", f.line,
                        who + ": " +
                            (f.type == JsonValue::Type::String ? "\"" + f.text + "\""
                                                               : "an entry of \"faces\"") +
                            " is not the record of a face (16 hexadecimal digits)");
      }
      q.faces.push_back(*record);
    }
  }
  switch (q.kind) {
    case RequirementKind::WallThickness:
    case RequirementKind::PocketDepth:
    case RequirementKind::HoleDepth:
      break;
    case RequirementKind::Clearance:
      if (q.other.empty()) {
        return r.refuse("requirements.target", item.line,
                        who + ": a clearance is between two bodies, and \"other\" names none");
      }
      break;
    case RequirementKind::CornerRadius:
      if (!number_of(item.get("tool_radius"), q.tool_radius) || !(q.tool_radius > 0.0)) {
        return r.refuse("requirements.limit", item.line,
                        who + ": a corner_radius needs \"tool_radius\", a number above 0");
      }
      if (item.get("tool_axis") != nullptr && !way_of(item.get("tool_axis"), q.way)) {
        return r.refuse("requirements.value", item.line,
                        who + ": \"tool_axis\" is not a direction: three numbers, not all 0");
      }
      break;
    case RequirementKind::Reach:
      if (q.feature.empty() == q.faces.empty()) {
        return r.refuse(
            "requirements.target", item.line,
            who +
                ": a reach names what is reached, by \"feature\" or by \"faces\", one of the two");
      }
      if (!way_of(item.get("from"), q.way)) {
        return r.refuse("requirements.value", item.line,
                        who + ": a reach needs \"from\", a direction: three numbers, not all 0");
      }
      break;
    case RequirementKind::FeatureState: {
      if (q.feature.empty()) {
        return r.refuse("requirements.target", item.line,
                        who + ": a feature_state names its feature, and \"feature\" is missing");
      }
      q.state = "ok";
      feature::State wanted = feature::State::Ok;
      const JsonValue* state = item.get("state");
      if (state != nullptr && (!text_of(state, q.state) || !state_of(q.state, wanted))) {
        return r.refuse("requirements.value", state->line,
                        who +
                            ": \"state\" is not a state of a feature: ok, changed, broken, "
                            "not checked, waiting or missing");
      }
      break;
    }
  }
  return true;
}

// --------------------------------------------------------------------------------- answering
// The share of the whole job that one requirement, or one version, has.
class Slice final : public JobContext {
 public:
  Slice(JobContext& up, double from, double to) : up_(up), from_(from), to_(to) {}
  void report(std::string_view stage, double fraction) override {
    up_.report(stage, from_ + std::clamp(fraction, 0.0, 1.0) * (to_ - from_));
  }
  bool cancelled() const override { return up_.cancelled(); }

 private:
  JobContext& up_;
  double from_;
  double to_;
};

// A hole of the part, as its round wall was read.
struct Hole {
  bool sure = false;  // recognized. false: it may be a hole
  double depth = 0.0;
  double diameter = 0.0;
  bool has_place = false;
  Vec3 middle;  // of its axis
  PatchId record;
  std::vector<std::uint32_t> faces;  // of a design: the faces of its wall, in the design's model
};

// What the answers share, each worked out the first time one of them needs it.
struct Work {
  const Scene& scene;
  const Requirements& asked;
  std::span<const NamedBody> others;
  unsigned threads;
  JobContext* job;

  Work(const Scene& scene_, const Requirements& asked_, std::span<const NamedBody> others_,
       unsigned threads_, JobContext* job_)
      : scene(scene_), asked(asked_), others(others_), threads(threads_), job(job_) {}

  std::unique_ptr<eval::Evaluator> evaluator;
  dfm::Body body;

  bool points_tried = false;
  view::WitnessCache cache;
  bool edges_tried = false;
  mesh::Creases creases;
  std::string edges_note;
  std::map<std::string, std::unique_ptr<eval::Evaluator>, std::less<>> evaluators;
  std::map<std::uint64_t, feature::Status> states;  // by the id of the feature
  bool holes_tried = false;
  std::vector<Hole> holes;
  std::string holes_note;

  // The points the part is looked at: one for every cell its surface passes through.
  const view::WitnessCache& points() {
    if (points_tried) return cache;
    points_tried = true;
    view::WitnessOptions how;
    how.spacing = asked.spacing;
    how.pieces = false;  // places to measure at, not drawn
    if (!(how.spacing > 0.0)) {
      const Box3& box = scene.program->bounds;
      if (box.is_finite()) {
        how.spacing =
            std::max({box.hi.x - box.lo.x, box.hi.y - box.lo.y, box.hi.z - box.lo.z}) / 96.0;
      }
    }
    cache = view::witnesses(*scene.program, *evaluator, how, *job);
    if (cache.points.empty() && cache.note.empty())
      cache.note = "the part has no surface to look at";
    return cache;
  }
  // The edges of the part, where two faces meet. Null: there are none to look at.
  const mesh::Creases* edges() {
    if (!edges_tried) {
      edges_tried = true;
      const view::WitnessCache& at = points();
      if (at.points.empty()) {
        edges_note = at.note;
      } else {
        mesh::ExportOptions cells;
        cells.cell = at.cells.size;
        const mesh::ExportMesh mesh = mesh::export_mesh(*scene.program, *evaluator, cells, *job);
        if (mesh.triangles.empty()) {
          edges_note = mesh.note.empty() ? "the part has no surface to look at" : mesh.note;
        } else {
          creases = mesh::creases(*scene.program, *evaluator, mesh);
        }
      }
    }
    return edges_note.empty() ? &creases : nullptr;
  }
  const NamedBody* other(std::string_view name) const {
    for (const NamedBody& b : others) {
      if (b.name == name) return &b;
    }
    return nullptr;
  }
  dfm::Body other_body(const NamedBody& b) {
    if (b.scene == nullptr || b.scene->program == nullptr) return {};
    auto it = evaluators.find(b.name);
    if (it == evaluators.end()) {
      it = evaluators.emplace(b.name, eval::make_reference_evaluator(b.scene->program, threads))
               .first;
    }
    return {b.scene->program.get(), it->second.get()};
  }
  const graph::Feature* feature(std::string_view name) const {
    for (const graph::Feature& f : scene.features.list) {
      if (f.name == name) return &f;
    }
    return nullptr;
  }
  // The state of one feature. The others are not looked at: a feature nobody asks about costs
  // nothing, and the answer is the one `feature::check` gives for it.
  const feature::Status& state(const graph::Feature& f) {
    auto found = states.find(f.id.v);
    if (found == states.end()) {
      graph::Shape shape;
      shape.graph = scene.graph;
      shape.root = scene.root;
      shape.features = scene.features;
      found = states.emplace(f.id.v, feature::check_one(shape, scene.program.get(), f)).first;
    }
    return found->second;
  }
  // The record of face number `face` of the first piece that node `node` gave to the field.
  PatchId record(const graph::FaceOrigin& face) const {
    for (const compile::Leaf& leaf : scene.program->leaves) {
      if (leaf.source == face.node) return compile::patch_of(leaf, face.face);
    }
    return {};
  }
  // The design as one solid with its faces, and where each face comes from. Null: an import, or
  // the faces could not be worked out.
  const std::vector<compile::FaceFrom>* design(
      std::shared_ptr<const brep::Model>& model,
      std::shared_ptr<const compile::Program>& exact) const {
    if (scene.faces == nullptr) return nullptr;
    exact = scene.exact();
    model = scene.faces->model();
    if (exact == nullptr || model == nullptr || exact->leaves.size() != 1 ||
        exact->leaves[0].from == nullptr || exact->face_sets.size() != 1) {
      return nullptr;
    }
    return exact->leaves[0].from.get();
  }
  const std::vector<Hole>& all_holes() {
    if (holes_tried) return holes;
    holes_tried = true;
    const auto take = [this](const feature::RoundFeatures& found, const compile::Leaf* leaf) {
      for (const feature::RoundFeature& f : found.list) {
        if (f.kind != feature::RoundKind::Hole || f.state == feature::Recognition::Unsupported) {
          continue;
        }
        Hole h;
        h.sure = f.state == feature::Recognition::Recognized;
        h.depth = norm(f.to - f.from);
        h.diameter = 2.0 * f.radius;
        h.middle = 0.5 * (f.from + f.to);
        h.faces = f.faces;
        if (leaf != nullptr && !f.faces.empty()) {
          h.record = compile::patch_of(*leaf, f.faces.front());
          h.has_place = leaf->place.identity;
        }
        holes.push_back(std::move(h));
      }
    };
    if (scene.faces != nullptr) {
      std::shared_ptr<const brep::Model> model;
      std::shared_ptr<const compile::Program> exact;
      if (design(model, exact) == nullptr) {
        holes_note = "the faces of the design could not be worked out";
        const std::string why = scene.faces->failed();
        if (!why.empty()) holes_note += ": " + why;
        return holes;
      }
      take(feature::recognise(*model, 0, *exact->face_sets[0]), &exact->leaves[0]);
      return holes;
    }
    for (const SceneSolid& s : scene.solids) {
      if (s.set == nullptr || s.part >= scene.import.parts.size()) continue;
      const compile::Leaf* leaf = nullptr;
      for (const compile::Leaf& l : scene.program->leaves) {
        if (l.kind == compile::LeafKind::FaceSet && l.resource < scene.program->face_sets.size() &&
            scene.program->face_sets[l.resource] == s.set) {
          leaf = &l;
          break;
        }
      }
      take(feature::recognise(scene.import.parts[s.part].model, s.solid, *s.set), leaf);
    }
    return holes;
  }
};

Outcome start(const Requirement& q) {
  Outcome o;
  o.name = q.name;
  o.kind = q.kind;
  o.has_limit = q.has_limit;
  o.limit = q.limit;
  return o;
}
Outcome cannot(Outcome o, std::string why) {
  o.verdict = Verdict{};
  o.verdict.why = std::move(why);
  return o;
}
Outcome no_target(Outcome o, std::string why) {
  o = cannot(std::move(o), std::move(why));
  o.target = false;
  return o;
}

// Of several answers to one requirement, the one that decides: a no before a cannot say before a
// yes. Among equals the first given stays, so the caller gives the worst value first.
int weight(Answer a) { return a == Answer::No ? 2 : a == Answer::CannotSay ? 1 : 0; }

bool same_face(const PatchId& record, const graph::FaceOrigin& face) {
  return record.role() == SurfaceRole::PrimitiveFace && record.node() == face.node.v &&
         record.face() == face.face;
}

// ---- a wall is at least so thick
Outcome walls(Work& w, const Requirement& q) {
  Outcome o = start(q);
  const view::WitnessCache& at = w.points();
  if (at.points.empty()) return cannot(std::move(o), at.note);
  // Walls of up to twice the limit are measured, so that a yes names the thinnest of them.
  const double under = 2.0 * q.limit;
  const dfm::Walls found = dfm::thin_walls(w.body, at.points, under, *w.job);
  if (!found.note.empty()) return cannot(std::move(o), found.note);
  const std::uint64_t measured = found.points - std::min(found.points, found.skipped);
  if (measured == 0) return cannot(std::move(o), "no point of the surface could be measured");
  Verdict v;
  const dfm::ThinWall* pick = nullptr;
  for (const dfm::ThinWall& wall : found.thin) {  // the thinnest first
    const Verdict one = at_least(wall.least, wall.bound, q.limit);
    if (pick == nullptr || weight(one.answer) > weight(v.answer)) {
      pick = &wall;
      v = one;
    }
  }
  if (pick == nullptr) {
    v.answer = Answer::Yes;
    v.why = "no wall under " + num(under) + " mm behind the points looked at";
  } else {
    v.has_place = true;
    v.at = pick->at;
    v.record = pick->face;
    if (v.answer != Answer::CannotSay) {
      v.why = "the thinnest wall found, through to the face " + to_text(pick->opposite);
    }
  }
  if (v.answer != Answer::CannotSay) v.proof = Proof::AtPoints;
  v.points = measured;
  v.spacing = at.cells.size;
  o.verdict = std::move(v);
  return o;
}

// ---- two bodies keep at least so much clearance
Outcome clearance(Work& w, const Requirement& q) {
  Outcome o = start(q);
  const NamedBody* named = w.other(q.other);
  if (named == nullptr) {
    return no_target(std::move(o), "no body called \"" + q.other + "\" was given with the design");
  }
  const dfm::Body other = w.other_body(*named);
  if (other.program == nullptr) {
    return cannot(std::move(o), "the body called \"" + q.other + "\" has no field");
  }
  // The search is narrowed only as far as the answer needs: it starts with half the limit and
  // goes on, a quarter of the width each time, while the limit lies inside what is proven. Two
  // large flat faces that face each other are the slow case of the search, and a gap far from
  // its limit is answered at the first width.
  const double finest = std::clamp(0.01 * q.limit, 1e-3, 0.01);
  dfm::ClearanceOptions how;
  how.tolerance = std::max(0.5 * q.limit, finest);
  dfm::Clearance c;
  for (;;) {
    c = dfm::clearance(w.body, other, how, *w.job);
    const bool between =
        (c.relation == dfm::Relation::Apart || c.relation == dfm::Relation::Touching) &&
        c.least < q.limit && !(c.most < q.limit);
    if (!between || !c.reached || how.tolerance <= finest || w.job->cancelled()) break;
    how.tolerance = std::max(0.25 * how.tolerance, finest);
  }
  Verdict v;
  switch (c.relation) {
    case dfm::Relation::Unknown:
      return cannot(std::move(o),
                    c.note.empty() ? "the fields gave no certified distance" : c.note);
    case dfm::Relation::Cutting:
      v.answer = Answer::No;
      v.has_place = true;
      v.at = c.inside_both;
      v.why = "the two bodies cut each other: this place is inside both";
      break;
    case dfm::Relation::Touching:
    case dfm::Relation::Apart: {
      // The value is the distance of two real points, one on each body: the least distance is
      // not above it, and not below it by more than the bound.
      // What rounding may do to that distance is taken as one part in a thousand million.
      const double rounding = 1e-9 * c.most;
      v.has_value = true;
      v.value = c.most;
      v.bound = (c.most - c.least) + rounding;
      v.has_place = true;
      v.at = c.on_a;
      const std::string proven = "the least distance between the two bodies lies in [" +
                                 num(c.least) + ", " + num(c.most) + "] mm";
      if (c.most + rounding < q.limit) {
        v.answer = Answer::No;
        v.why = proven;
      } else if (c.least >= q.limit && c.relation == dfm::Relation::Apart) {
        v.answer = Answer::Yes;
        v.why = proven + ", narrowed as far as the limit asks";
      } else if (c.relation == dfm::Relation::Touching) {
        // Bodies that touch: 0 is not excluded, so nothing says that they keep any distance.
        v.why = "the bodies touch, or are nearer than " + num(c.most) +
                " mm: touching cannot be told from cutting";
      } else {
        v.why = proven + ": the limit lies inside it, or within rounding of its end" +
                (c.reached ? "" : ", and the search stopped at its most boxes");
      }
      break;
    }
  }
  if (v.has_place) v.record = eval::evaluate(*w.scene.program, v.at).sample.patch;
  if (v.answer != Answer::CannotSay) v.proof = Proof::Everywhere;
  o.verdict = std::move(v);
  return o;
}

// ---- every inside corner takes a tool of at least this radius
Outcome corners(Work& w, const Requirement& q) {
  Outcome o = start(q);
  o.has_limit = true;
  o.limit = q.tool_radius;
  const view::WitnessCache& at = w.points();
  if (at.points.empty()) return cannot(std::move(o), at.note);
  const mesh::Creases* edges = w.edges();
  if (edges == nullptr) return cannot(std::move(o), w.edges_note);
  const dfm::Corners found = dfm::corners(w.body, *edges, at.points, q.tool_radius, unit(q.way));
  Verdict v;
  const dfm::Corner* pick = nullptr;
  std::vector<const dfm::Corner*> by_radius;
  for (const dfm::Corner& c : found.corners) by_radius.push_back(&c);
  std::stable_sort(
      by_radius.begin(), by_radius.end(),
      [](const dfm::Corner* a, const dfm::Corner* b) { return a->radius < b->radius; });
  for (const dfm::Corner* c : by_radius) {  // the tightest first
    Verdict one;
    if (c->sharp && c->unsure) {
      one.why =
          "whether two faces meet in an edge here, or run smoothly into each other, "
          "could not be told";
    } else if (c->sharp) {
      one = at_least(0.0, 0.0, q.tool_radius);
    } else {
      // The radius of a round corner is that of its face. It has a bound where the face has a
      // closed form: what rounding leaves, taken as one part in a thousand million.
      const query::Curvature bend = query::curvature(*w.scene.program, c->at);
      if (bend.found && bend.by == query::CurvatureBy::ClosedForm) {
        one = at_least(c->radius, 1e-9 * c->radius, q.tool_radius);
      } else {
        one.has_value = true;
        one.value = c->radius;
        one.why = "the radius of a corner on a face without a closed form has no bound";
      }
    }
    if (pick == nullptr || weight(one.answer) > weight(v.answer)) {
      pick = c;
      v = one;
    }
  }
  if (pick == nullptr) {
    v.answer = Answer::Yes;
    v.why = "no inside corner along the tool was found";
  } else {
    v.has_place = true;
    v.at = pick->at;
    v.record = pick->a;
    if (v.answer != Answer::CannotSay) {
      v.why = std::string(pick->sharp ? "a sharp edge between two faces" : "a round corner") +
              ", the tightest of " + std::to_string(found.corners.size()) + " along the tool";
    }
  }
  if (v.answer != Answer::CannotSay) v.proof = Proof::AtPoints;
  v.points = at.points.size();
  v.spacing = at.cells.size;
  o.verdict = std::move(v);
  return o;
}

// ---- these faces are reached from this direction
Outcome reach(Work& w, const Requirement& q) {
  Outcome o = start(q);
  o.has_limit = true;
  o.limit = q.has_limit ? q.limit : 1.0;
  std::vector<graph::FaceOrigin> wanted;
  if (!q.feature.empty()) {
    const graph::Feature* f = w.feature(q.feature);
    if (f == nullptr) {
      return no_target(std::move(o), "the design has no feature called \"" + q.feature + "\"");
    }
    for (const graph::FaceName& n : f->faces) {
      // An opening is a face of the tool that is not on the part: nothing of it is reached.
      if (graph::expect_of(f->kind, n.role) != graph::Expect::None) wanted.push_back(n.origin);
    }
    if (wanted.empty()) {
      return no_target(std::move(o), "the feature \"" + q.feature + "\" names no face of the part");
    }
  }
  dfm::Body fixture;
  if (!q.other.empty()) {
    const NamedBody* named = w.other(q.other);
    if (named == nullptr) {
      return no_target(std::move(o),
                       "no body called \"" + q.other + "\" was given with the design");
    }
    fixture = w.other_body(*named);
    if (fixture.program == nullptr) {
      return cannot(std::move(o), "the body called \"" + q.other + "\" has no field");
    }
  }
  const view::WitnessCache& at = w.points();
  if (at.points.empty()) return cannot(std::move(o), at.note);
  // Lines are followed only for the points of the faces asked about.
  std::vector<view::Witness> mine;
  std::vector<char> seen(q.faces.size(), 0);
  for (const view::Witness& p : at.points) {
    bool take = false;
    for (const graph::FaceOrigin& face : wanted) take = take || same_face(p.patch, face);
    for (std::size_t i = 0; i < q.faces.size(); ++i) {
      if (q.faces[i] == p.patch) {
        take = true;
        seen[i] = 1;
      }
    }
    if (take) mine.push_back(p);
  }
  for (std::size_t i = 0; i < q.faces.size(); ++i) {
    if (seen[i] == 0) {
      return no_target(std::move(o),
                       "no point of the surface lies on the face " + to_text(q.faces[i]) +
                           ": it is not on the part, or it is smaller than the spacing");
    }
  }
  if (mine.empty()) {
    return cannot(std::move(o),
                  "no point of the surface lies on these faces: they do not show "
                  "on the part, or they are smaller than the spacing");
  }
  const dfm::Reach found =
      dfm::reach(w.body, fixture, mine, unit(q.way), dfm::ReachOptions{}, *w.job);
  if (!found.note.empty()) return cannot(std::move(o), found.note);
  // A point that no line could be started for (the foot of a wall, a gap thinner than the
  // lift) is not decided: the share of a face lies between counting such points as not
  // reached and counting them as reached. The face judged worst gives the answer.
  Verdict v;
  const dfm::FaceReach* worst = nullptr;
  std::uint64_t points = 0;
  for (const dfm::FaceReach& f : found.faces) {  // by the bits of the record
    if (f.points == 0) continue;
    points += f.points;
    const double all = static_cast<double>(f.points);
    const double least = static_cast<double>(f.reached) / all;
    const double most = static_cast<double>(f.reached + f.undecided) / all;
    const Verdict one = at_least(0.5 * (least + most), 0.5 * (most - least), o.limit);
    if (worst == nullptr || weight(one.answer) > weight(v.answer) ||
        (weight(one.answer) == weight(v.answer) && one.value - one.bound < v.value - v.bound)) {
      worst = &f;
      v = one;
    }
  }
  if (worst == nullptr) return cannot(std::move(o), "no point of these faces could be asked");
  v.record = worst->face;
  if (v.answer == Answer::No && worst->has_stopped) {
    v.has_place = true;
    v.at = worst->first_stopped;
  } else if (v.answer != Answer::Yes && worst->has_unreached) {
    v.has_place = true;
    v.at = worst->first_unreached;
  }
  // The fineness of the answer: a line starts this far above its point, and counts as stopped
  // when it comes within a quarter of it of the part or of the other body.
  const std::string how =
      "the share of its points that are reached on the face reached least, of " +
      std::to_string(found.faces.size()) + " faces. A line starts " + num(found.lift) +
      " mm above its point and may not come within a quarter of that of anything";
  if (v.answer == Answer::CannotSay) {
    v.why = "for " + std::to_string(worst->undecided) + " of the " + std::to_string(worst->points) +
            " points of this face no line could be started (the foot of a wall, or a gap "
            "thinner than " +
            num(found.lift) + " mm), and the limit lies between counting them as reached and not";
  } else {
    v.why = how + (worst->undecided == 0
                       ? std::string()
                       : ". " + std::to_string(worst->undecided) +
                             " of its points no line could be started for: they are the bound");
    v.proof = Proof::AtPoints;
  }
  v.points = points;
  v.spacing = at.cells.size;
  o.verdict = std::move(v);
  return o;
}

// ---- a named feature keeps its state
Outcome feature_state(Work& w, const Requirement& q) {
  Outcome o = start(q);
  const graph::Feature* f = w.feature(q.feature);
  if (f == nullptr) {
    return no_target(std::move(o), "the design has no feature called \"" + q.feature + "\"");
  }
  feature::State wanted = feature::State::Ok;
  state_of(q.state, wanted);
  const feature::Status* s = &w.state(*f);
  const std::string is = std::string(feature::state_name(s->state));
  const std::string detail =
      s->what.empty() ? "" : ": " + s->what + (s->where.empty() ? "" : " [" + s->where + "]");
  if (s->state == feature::State::NotChecked && wanted != feature::State::NotChecked) {
    return cannot(std::move(o), "its state could not be checked" + detail);
  }
  Verdict v;
  for (const feature::FaceCheck& c : s->faces) v.points += c.samples;
  v.answer = s->state == wanted ? Answer::Yes : Answer::No;
  v.proof = Proof::AtPoints;
  v.why = "its state is \"" + is + "\"" + detail;
  if (v.answer == Answer::No) {
    // The face that does not do what its role asks, and a place that shows it.
    const feature::FaceCheck* pick = nullptr;
    bool open = false;
    for (const feature::FaceCheck& c : s->faces) {
      const bool opening = c.expect == graph::Expect::None;
      if (opening ? c.has_on : (c.has_open || (c.resolved && c.shown == 0))) {
        pick = &c;
        open = !opening;
        break;
      }
    }
    if (pick == nullptr && !s->faces.empty()) pick = &s->faces.front();
    if (pick != nullptr) {
      v.record = w.record(pick->name.origin);
      if (open ? pick->has_open : pick->has_on) {
        v.has_place = true;
        v.at = open ? pick->open : pick->on;
      }
    }
  }
  o.verdict = std::move(v);
  return o;
}

// ---- a pocket is at most so deep for its width
struct PocketSize {
  std::string why;  // not measured: why
  double depth = 0.0;
  double width = 0.0;
  double width_bound = 0.0;
  Vec3 middle;  // of its floor
  PatchId floor;
  std::uint64_t ways = 0;  // lines across that were followed
  double apart = 0.0;      // how far apart their ends are on the wall, mm
};

PocketSize pocket_size(Work& w, const graph::Feature& f) {
  PocketSize out;
  std::shared_ptr<const brep::Model> model;
  std::shared_ptr<const compile::Program> exact;
  const std::vector<compile::FaceFrom>* from = w.design(model, exact);
  if (from == nullptr) {
    out.why = "the faces of the design could not be worked out";
    return out;
  }
  const auto is = [&](std::uint32_t face, std::string_view role) {
    for (const graph::FaceName& n : f.faces) {
      if (n.role == role && n.origin.node == (*from)[face].source &&
          n.origin.face == (*from)[face].face) {
        return true;
      }
    }
    return false;
  };
  const std::uint32_t face_count =
      static_cast<std::uint32_t>(std::min(model->faces.size(), from->size()));
  // The floor: one flat level.
  bool have = false;
  Vec3 origin;
  Vec3 up;  // out of the material: into the pocket
  std::uint32_t floor_face = 0;
  for (std::uint32_t i = 0; i < face_count; ++i) {
    if (!is(i, "floor")) continue;
    const brep::Face& face = model->faces[i];
    const brep::Surface& s = model->surfaces[face.surface];
    if (s.kind != brep::SurfaceKind::Plane) {
      out.why = "its floor is not flat";
      return out;
    }
    const Vec3 normal = unit(face.same_sense ? s.frame.z : -s.frame.z);
    if (!have) {
      have = true;
      origin = s.frame.origin;
      up = normal;
      floor_face = i;
    } else if (dot(normal, up) < 1.0 - 1e-12 ||
               std::abs(dot(s.frame.origin - origin, up)) > 1e-9 * (1.0 + norm(origin))) {
      out.why = "its floor is not one flat level";
      return out;
    }
  }
  if (!have) {
    out.why = "its floor is not on the part";
    return out;
  }
  out.floor = compile::patch_of(exact->leaves[0], floor_face);
  // The depth: how far its walls stand above its floor.
  bool has_walls = false;
  const auto rise = [&](std::uint32_t vertex) {
    if (vertex < model->vertices.size()) {
      out.depth = std::max(out.depth, dot(model->vertices[vertex].point - origin, up));
    }
  };
  for (std::uint32_t i = 0; i < face_count; ++i) {
    if (!is(i, "wall")) continue;
    has_walls = true;
    for (const brep::Loop& loop : model->faces[i].loops) {
      rise(loop.vertex);
      for (const brep::CoEdge& use : loop.coedges) {
        if (use.edge >= model->edges.size()) continue;
        rise(model->edges[use.edge].v0);
        rise(model->edges[use.edge].v1);
      }
    }
  }
  if (!has_walls || !(out.depth > 0.0)) {
    out.why = "its walls are not on the part";
    return out;
  }
  // The middle of the floor: of the points looked at on it.
  const view::WitnessCache& at = w.points();
  Vec3 sum;
  std::uint64_t on_floor = 0;
  for (const view::Witness& p : at.points) {
    bool mine = false;
    for (const graph::FaceName& n : f.faces) {
      mine = mine || (n.role == "floor" && same_face(p.patch, n.origin));
    }
    if (mine) {
      sum = sum + p.point;
      ++on_floor;
    }
  }
  if (on_floor == 0) {
    out.why = at.points.empty() ? at.note : "no point of the surface lies on its floor";
    return out;
  }
  Vec3 middle = sum / static_cast<double>(on_floor);
  middle = middle - dot(middle - origin, up) * up;
  out.middle = middle;
  // The width: the shortest way across through the middle, at half the depth.
  const compile::Program& program = *w.scene.program;
  const Vec3 from_here = middle + (0.5 * out.depth) * up;
  if (!(eval::evaluate(program, from_here).field.lo() > 0.0)) {
    out.why = "the middle of its floor is not open: something stands there";
    return out;
  }
  const Vec3 e1 = unit(cross(up, std::abs(up.x) < 0.9 ? Vec3{1.0, 0.0, 0.0} : Vec3{0.0, 1.0, 0.0}));
  const Vec3 e2 = cross(up, e1);
  const Box3& box = program.bounds;
  const double far = box.is_finite() ? 2.0 * norm(box.hi - box.lo) : 1e6;
  const double no_way = std::numeric_limits<double>::infinity();
  const auto across = [&](double angle, double& slack) {
    const Vec3 way = std::cos(angle) * e1 + std::sin(angle) * e2;
    const query::RayHit a = query::ray_cast(program, from_here, way, far);
    const query::RayHit b = query::ray_cast(program, from_here, -way, far);
    out.ways += 1;
    if (!a.hit || !b.hit || !a.certain || !b.certain) return no_way;
    slack = a.within + b.within;
    return a.t + b.t;
  };
  constexpr int kWays = 360;  // half a turn in steps of half a degree
  const double step = std::numbers::pi / kWays;
  double best = no_way;
  double best_angle = 0.0;
  double best_slack = 0.0;
  for (int k = 0; k < kWays; ++k) {
    double slack = 0.0;
    const double length = across(k * step, slack);
    if (length < best) {
      best = length;
      best_angle = k * step;
      best_slack = slack;
    }
  }
  if (!std::isfinite(best)) {
    out.why = "no way across it was found: it is open to the side";
    return out;
  }
  // Between the two neighbours of the best of them, by golden section.
  const double golden = 0.5 * (std::sqrt(5.0) - 1.0);
  double lo = best_angle - step;
  double hi = best_angle + step;
  for (int i = 0; i < 48; ++i) {
    const double a = hi - golden * (hi - lo);
    const double b = lo + golden * (hi - lo);
    double slack_a = 0.0;
    double slack_b = 0.0;
    const double at_a = across(a, slack_a);
    const double at_b = across(b, slack_b);
    if (at_a < best) {
      best = at_a;
      best_slack = slack_a;
    }
    if (at_b < best) {
      best = at_b;
      best_slack = slack_b;
    }
    if (at_a <= at_b) {
      hi = b;
    } else {
      lo = a;
    }
  }
  out.width = best;
  out.width_bound = best_slack + 1e-9 * best;
  out.apart = 0.5 * best * step;
  return out;
}

Outcome pocket_depth(Work& w, const Requirement& q) {
  Outcome o = start(q);
  if (w.scene.faces == nullptr) {
    return no_target(std::move(o),
                     "an imported part has no pockets that are known: only a design names them");
  }
  const auto is_pocket = [](const graph::Feature& f) {
    return f.kind == "pocket" || f.kind == "slot";
  };
  std::vector<const graph::Feature*> pockets;
  if (!q.feature.empty()) {
    const graph::Feature* f = w.feature(q.feature);
    if (f == nullptr) {
      return no_target(std::move(o), "the design has no feature called \"" + q.feature + "\"");
    }
    if (!is_pocket(*f)) {
      return no_target(std::move(o), "the feature \"" + q.feature + "\" is a " + f->kind +
                                         ", not a pocket or a slot");
    }
    pockets.push_back(f);
  } else {
    for (const graph::Feature& f : w.scene.features.list) {
      if (is_pocket(f) && !f.suppressed) pockets.push_back(&f);
    }
    if (pockets.empty()) return no_target(std::move(o), "the design has no pocket and no slot");
  }
  Verdict v;
  bool first = true;
  for (const graph::Feature* f : pockets) {
    const PocketSize size = pocket_size(w, *f);
    Verdict one;
    if (!size.why.empty()) {
      one.why = "the pocket \"" + f->name + "\": " + size.why;
    } else {
      const double least = size.depth / (size.width + size.width_bound);
      const double most = size.depth / std::max(size.width - size.width_bound, 1e-300);
      const double half = 0.5 * (most - least);
      one = at_most(least + half, half + 1e-12 * most, q.limit);
      one.has_place = true;
      one.at = size.middle;
      one.record = size.floor;
      one.points = size.ways;
      one.spacing = size.apart;
      if (one.answer != Answer::CannotSay) {
        one.proof = Proof::AtPoints;
        one.why = "the pocket \"" + f->name + "\" is " + num(size.depth) + " mm deep and " +
                  num(size.width) +
                  " mm across, the shortest of the ways through the middle of "
                  "its floor that were followed";
      }
    }
    const bool worse = weight(one.answer) > weight(v.answer) ||
                       (weight(one.answer) == weight(v.answer) && one.has_value &&
                        (!v.has_value || one.value > v.value));
    if (first || worse) v = std::move(one);
    first = false;
  }
  o.verdict = std::move(v);
  return o;
}

// ---- a hole is at most so deep for its diameter
Outcome hole_depth(Work& w, const Requirement& q) {
  Outcome o = start(q);
  const graph::Feature* f = nullptr;
  if (!q.feature.empty()) {
    if (w.scene.faces == nullptr) {
      return no_target(std::move(o),
                       "an imported part has no named features: leave \"feature\" "
                       "out to ask about every hole");
    }
    f = w.feature(q.feature);
    if (f == nullptr) {
      return no_target(std::move(o), "the design has no feature called \"" + q.feature + "\"");
    }
  }
  const std::vector<Hole>& all = w.all_holes();
  if (!w.holes_note.empty()) return cannot(std::move(o), w.holes_note);
  std::vector<const Hole*> holes;
  if (f == nullptr) {
    for (const Hole& h : all) holes.push_back(&h);
    if (holes.empty()) return no_target(std::move(o), "the part has no hole");
  } else {
    std::shared_ptr<const brep::Model> model;
    std::shared_ptr<const compile::Program> exact;
    const std::vector<compile::FaceFrom>* from = w.design(model, exact);
    for (const Hole& h : all) {
      bool mine = false;
      for (const std::uint32_t face : h.faces) {
        if (from == nullptr || face >= from->size()) continue;
        for (const graph::FaceName& n : f->faces) {
          mine = mine || (n.role == "wall" && n.origin.node == (*from)[face].source &&
                          n.origin.face == (*from)[face].face);
        }
      }
      if (mine) holes.push_back(&h);
    }
    if (holes.empty()) {
      return no_target(std::move(o), "no wall of the feature \"" + q.feature +
                                         "\" is a hole on the part: it is cut open, or it is gone");
    }
  }
  Verdict v;
  bool first = true;
  const Hole* pick = nullptr;
  for (const Hole* h : holes) {
    if (!(h->diameter > 0.0)) continue;
    const double ratio = h->depth / h->diameter;
    // The sizes are those of the faces. What rounding leaves is taken as one part in a thousand
    // million.
    Verdict one = at_most(ratio, 1e-9 * ratio, q.limit);
    if (!h->sure && one.answer != Answer::Yes) {
      // A round wall that may be a hole proves nothing against the part.
      one.answer = Answer::CannotSay;
      one.why = "a round wall that may be a hole is deeper than the limit allows";
    }
    const bool worse = weight(one.answer) > weight(v.answer) ||
                       (weight(one.answer) == weight(v.answer) && one.value > v.value);
    if (first || worse) {
      v = std::move(one);
      pick = h;
    }
    first = false;
  }
  if (pick == nullptr) return cannot(std::move(o), "no hole of the part has a diameter");
  v.record = pick->record;
  if (pick->has_place) {
    v.has_place = true;
    v.at = pick->middle;
  }
  if (v.answer != Answer::CannotSay) {
    v.proof = Proof::Everywhere;
    v.why = "the deepest for its diameter of " + std::to_string(holes.size()) +
            (holes.size() == 1 ? " hole: " : " holes: ") + num(pick->depth) + " mm deep and " +
            num(pick->diameter) + " mm across";
  }
  o.verdict = std::move(v);
  return o;
}

Outcome answer(Work& w, const Requirement& q) {
  switch (q.kind) {
    case RequirementKind::WallThickness:
      return walls(w, q);
    case RequirementKind::Clearance:
      return clearance(w, q);
    case RequirementKind::CornerRadius:
      return corners(w, q);
    case RequirementKind::Reach:
      return reach(w, q);
    case RequirementKind::FeatureState:
      return feature_state(w, q);
    case RequirementKind::PocketDepth:
      return pocket_depth(w, q);
    case RequirementKind::HoleDepth:
      return hole_depth(w, q);
  }
  return cannot(start(q), "a kind that has no answer");
}

void count(RequirementReport& report) {
  report.yes = report.no = report.cannot_say = report.no_target = 0;
  for (const Outcome& o : report.outcomes) {
    if (!o.target) {
      ++report.no_target;
    } else if (o.verdict.answer == Answer::Yes) {
      ++report.yes;
    } else if (o.verdict.answer == Answer::No) {
      ++report.no;
    } else {
      ++report.cannot_say;
    }
  }
}

// No answer at all: every requirement still has its verdict, and each says why.
RequirementReport none(const Requirements& requirements, const std::string& why) {
  RequirementReport report;
  report.note = why;
  for (const Requirement& q : requirements.list) report.outcomes.push_back(cannot(start(q), why));
  count(report);
  return report;
}

}  // namespace

const char* to_string(RequirementKind k) noexcept {
  const auto i = static_cast<std::size_t>(k);
  return i < static_cast<std::size_t>(kRequirementKinds) ? kKindNames[i] : "?";
}

bool requirement_kind(std::string_view text, RequirementKind& out) {
  for (int i = 0; i < kRequirementKinds; ++i) {
    if (text == kKindNames[i]) {
      out = static_cast<RequirementKind>(i);
      return true;
    }
  }
  return false;
}

std::string to_json(const Requirements& requirements) {
  JsonWriter w;
  w.begin_object();
  w.key("schema_version").count(kRequirementsVersion);
  w.key("units").text("mm");
  if (requirements.spacing > 0.0) w.key("spacing").number(requirements.spacing);
  w.key("requirements").begin_array();
  const auto way = [&w](const char* name, const Vec3& v) {
    w.key(name).begin_array(true).number(v.x).number(v.y).number(v.z).end_array();
  };
  for (const Requirement& q : requirements.list) {
    const Takes t = takes(q.kind);
    w.begin_object(true);
    w.key("name").text(q.name);
    w.key("kind").text(to_string(q.kind));
    if (t.feature && !q.feature.empty()) w.key("feature").text(q.feature);
    if (t.faces && !q.faces.empty()) {
      w.key("faces").begin_array(true);
      for (const PatchId& f : q.faces) w.text(to_text(f));
      w.end_array();
    }
    if (t.from) way("from", q.way);
    if (t.other && !q.other.empty()) w.key("other").text(q.other);
    if (t.tool) {
      w.key("tool_radius").number(q.tool_radius);
      way("tool_axis", q.way);
    }
    if (t.state) w.key("state").text(q.state.empty() ? "ok" : q.state);
    if (t.limit != nullptr && (q.has_limit || t.limit_needed)) w.key(t.limit).number(q.limit);
    w.end_object();
  }
  w.end_array();
  w.end_object();
  return w.take();
}

bool from_json(std::string_view text, Requirements& out, Diagnostics& found) {
  Reader r{found};
  JsonValue file;
  JsonError error;
  if (!parse_json(text, file, error)) {
    return r.refuse("requirements.syntax", error.line, "the file is not JSON: " + error.message);
  }
  return from_value(file, out, found);
}

bool from_value(const JsonValue& file, Requirements& out, Diagnostics& found) {
  Reader r{found};
  if (file.type != JsonValue::Type::Object) {
    return r.refuse("requirements.form", file.line, "the file is not a JSON object");
  }
  for (const JsonMember& m : file.members) {
    if (m.first != "schema_version" && m.first != "units" && m.first != "spacing" &&
        m.first != "requirements") {
      return r.refuse(
          "requirements.member", m.second.line,
          "the file holds \"" + m.first + "\", which a requirements file does not take");
    }
  }
  const JsonValue* version = file.get("schema_version");
  if (version == nullptr || version->type != JsonValue::Type::Number || !version->is_count ||
      version->count != kRequirementsVersion) {
    return r.refuse("requirements.version", file.line,
                    "\"schema_version\" is not " + std::to_string(kRequirementsVersion) +
                        ", the one version that is read");
  }
  const JsonValue* units = file.get("units");
  if (units == nullptr || units->type != JsonValue::Type::String || units->text != "mm") {
    return r.refuse("requirements.units", file.line, "\"units\" is not \"mm\"");
  }
  Requirements read;
  if (const JsonValue* spacing = file.get("spacing"); spacing != nullptr) {
    if (!number_of(spacing, read.spacing) || !(read.spacing > 0.0)) {
      return r.refuse("requirements.value", spacing->line, "\"spacing\" is not a number above 0");
    }
  }
  const JsonValue* list = file.get("requirements");
  if (list == nullptr || list->type != JsonValue::Type::Array) {
    return r.refuse("requirements.form", file.line,
                    "\"requirements\" is missing, or is not a list");
  }
  std::set<std::string, std::less<>> names;
  for (std::size_t i = 0; i < list->items.size(); ++i) {
    Requirement q;
    if (!read_one(list->items[i], i + 1, q, r)) return false;
    if (!names.insert(q.name).second) {
      return r.refuse("requirements.name", q.line,
                      "requirement \"" + q.name +
                          "\": the name is used twice, and a verdict is "
                          "found by its name");
    }
    read.list.push_back(std::move(q));
  }
  out = std::move(read);
  return true;
}

RequirementReport judge(const Scene& scene, const Requirements& requirements,
                        std::span<const NamedBody> others, unsigned threads, JobContext& job) {
  const auto began = std::chrono::steady_clock::now();
  if (scene.program == nullptr) return none(requirements, "the model has no field");
  Work w(scene, requirements, others, std::max(1U, threads), &job);
  w.evaluator = eval::make_reference_evaluator(scene.program, w.threads);
  w.body = {scene.program.get(), w.evaluator.get()};
  RequirementReport report;
  const double n = static_cast<double>(std::max<std::size_t>(1, requirements.list.size()));
  for (std::size_t i = 0; i < requirements.list.size(); ++i) {
    const Requirement& q = requirements.list[i];
    Slice part(job, static_cast<double>(i) / n, static_cast<double>(i + 1) / n);
    w.job = &part;
    part.report(q.name, 0.0);
    report.outcomes.push_back(answer(w, q));
    if (job.cancelled()) return none(requirements, "cancelled");
  }
  w.job = &job;
  if (w.points_tried) {
    report.spacing = w.cache.cells.size;
    report.points = w.cache.points.size();
  }
  count(report);
  report.seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - began).count();
  return report;
}

RequirementReport judge(const Document& document, const Requirements& requirements,
                        std::span<const NamedBody> others, unsigned threads, JobContext& job) {
  const Document::Now now = document.now();
  RequirementReport report = now.scene != nullptr
                                 ? judge(*now.scene, requirements, others, threads, job)
                                 : none(requirements, "the model has no field");
  report.made_on = now.state;
  return report;
}

bool stale(const RequirementReport& report, const Document& document) {
  return report.made_on != document.state();
}

std::vector<RequirementReport> judge_versions(const Scene& scene, const Requirements& requirements,
                                              std::span<const NamedBody> others,
                                              std::span<const std::vector<NewSize>> versions,
                                              unsigned threads, JobContext& job) {
  std::vector<RequirementReport> out;
  out.reserve(versions.size());
  const double n = static_cast<double>(std::max<std::size_t>(1, versions.size()));
  for (std::size_t i = 0; i < versions.size(); ++i) {
    if (job.cancelled()) {
      out.push_back(none(requirements, "cancelled"));
      continue;
    }
    Slice part(job, static_cast<double>(i) / n, static_cast<double>(i + 1) / n);
    std::string why;
    const std::shared_ptr<const Scene> version = changed(scene, versions[i], why);
    if (version == nullptr) {
      out.push_back(none(requirements, "this version cannot be built: " + why));
      continue;
    }
    out.push_back(judge(*version, requirements, others, threads, part));
  }
  return out;
}

void write_json(const RequirementReport& report, JsonWriter& w) {
  w.begin_object();
  w.key("schema_version").count(kRequirementsVersion);
  w.key("units").text("mm");
  w.key("note").text(report.note);
  w.key("spacing").number(report.spacing);
  w.key("points").count(report.points);
  w.key("yes").count(report.yes);
  w.key("no").count(report.no);
  w.key("cannot_say").count(report.cannot_say);
  w.key("no_target").count(report.no_target);
  w.key("verdicts").begin_array();
  for (const Outcome& o : report.outcomes) {
    w.begin_object();
    w.key("name").text(o.name);
    w.key("kind").text(to_string(o.kind));
    w.key("target").flag(o.target);
    w.key("limit");
    o.has_limit ? w.number(o.limit) : w.null();
    write_members(o.verdict, w);
    w.end_object();
  }
  w.end_array();
  w.end_object();
}

std::string to_json(const RequirementReport& report) {
  JsonWriter w;
  write_json(report, w);
  return w.take();
}

}  // namespace fg::api
