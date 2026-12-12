---
source_file: "apps/fg/simulate.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# simulate.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/simulate.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/simulate.cpp) · 359 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-08 · `68ff55b4a` · fg simulate: does a tool come too close to a part or its fixture?

> [!abstract]- Full source (359 lines)
> ```cpp
> #include "simulate.h"
>
> #include <algorithm>
> #include <cmath>
> #include <cstdio>
> #include <filesystem>
> #include <fstream>
> #include <memory>
> #include <sstream>
> #include <thread>
> #include <utility>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/core/json.h"
> #include "fieldgeom/core/json_value.h"
> #include "model.h"
>
> namespace fg::cli {
> namespace {
>
> using Type = JsonValue::Type;
> namespace brick = brep::brick;
>
> const char* const kSimulateUsage =
>     "usage:\n"
>     "  fg simulate <setup.json> [--json] [--no-gpu]\n"
>     "the setup file, with all lengths in millimetres:\n"
>     "  {\"part\": \"part.shape.json\",            a design or a STEP file, beside the setup file\n"
>     "   \"around\": [{\"file\": \"vise.stp\", \"at\": [0, 0, -20]}],   the fixture\n"
>     "   \"tool\": {\"radius\": 3, \"length\": 45, \"holder_radius\": 12, \"holder_length\": 60},\n"
>     "   \"motions\": [[[0, 0, 30], [0, 0, 10]]],   places of the tip, and each motion is a list.\n"
>     "                                            Three more numbers: the way to the holder\n"
>     "   \"step\": 0.5,                            the tool is looked at this often, in mm\n"
>     "   \"margin\": 0.5,                          the clearance that is wanted\n"
>     "   \"sizes\": {\"hole_radius\": [4, 5, 6]}}    versions of a design, one value for each\n"
>     "The ball nose is exact, the shank as it is to 0.1 mm (\"miss\" of the tool), and the holder "
>     "is\n"
>     "taken up to 1.5 mm too large (\"holder_miss\"). Flat end mills are not possible yet.\n"
>     "Only \"tool\", \"motions\" and one of \"part\" and \"around\" must be there. Many calls are\n"
>     "far quicker from Python (python/fieldgeom), where the engine stays loaded.\n";
>
> struct Wrong {
>   std::string why;
> };
>
> double number(const JsonValue* v, const std::string& what) {
>   if (v == nullptr || v->type != Type::Number || !std::isfinite(v->number)) {
>     throw Wrong{what + " is not a number"};
>   }
>   return v->number;
> }
> double number_or(const JsonValue& in, const char* name, double otherwise) {
>   const JsonValue* const v = in.get(name);
>   return v == nullptr ? otherwise : number(v, std::string("\"") + name + "\"");
> }
> const JsonValue& list(const JsonValue* v, const std::string& what) {
>   if (v == nullptr || v->type != Type::Array) throw Wrong{what + " is not a list"};
>   return *v;
> }
> std::vector<double> numbers(const JsonValue* v, const std::string& what) {
>   std::vector<double> out;
>   for (const JsonValue& i : list(v, what).items) out.push_back(number(&i, what));
>   return out;
> }
>
> struct Place {
>   Vec3 at;
>   Vec3 axis{0.0, 0.0, 1.0};
> };
>
> Place place_of(const JsonValue& v, const std::string& what) {
>   const std::vector<double> n = numbers(&v, what);
>   if (n.size() != 3 && n.size() != 6) throw Wrong{what + " is not three numbers, or six"};
>   Place p;
>   p.at = {n[0], n[1], n[2]};
>   if (n.size() == 6) {
>     const Vec3 a{n[3], n[4], n[5]};
>     if (!(norm(a) > 1e-9)) throw Wrong{what + " has no direction"};
>     p.axis = (1.0 / norm(a)) * a;
>   }
>   return p;
> }
>
> brick::Pose pose_of(const Vec3& at, const Vec3& axis, std::uint32_t run) {
>   // From +z to the axis. Straight down, it is turned over about x.
>   brick::Pose p{at.x, at.y, at.z, {0.0F, 1.0F, 0.0F, 0.0F}, run, 0};
>   if (axis.z > -1.0 + 1e-6) {
>     p.turn[0] = static_cast<float>(1.0 + axis.z);
>     p.turn[1] = static_cast<float>(-axis.y);
>     p.turn[2] = static_cast<float>(axis.x);
>   }
>   return p;
> }
>
> // Straight from place to place, with a look at least every `step` mm of the tip and of a point
> // `length` up the tool.
> void add_motion(const JsonValue& motion, const std::string& what, double step, double length,
>                 api::Motions& out) {
>   const std::uint32_t run = out.runs++;
>   Place from;
>   bool first = true;
>   for (const JsonValue& v : list(&motion, what).items) {
>     const Place to = place_of(v, what);
>     if (first) {
>       out.poses.push_back(pose_of(to.at, to.axis, run));
>     } else {
>       const double far = std::max(norm(to.at - from.at),
>                                   norm(to.at + length * to.axis - from.at - length * from.axis));
>       const double count = std::max(1.0, std::ceil(far / step));
>       if (static_cast<double>(out.poses.size()) + count > 2e8) throw Wrong{"too many steps"};
>       for (double i = 1.0; i <= count; i += 1.0) {
>         const double share = i / count;
>         Vec3 axis = (1.0 - share) * from.axis + share * to.axis;
>         if (!(norm(axis) > 1e-3)) throw Wrong{what + " turns the tool right over in one go"};
>         axis = (1.0 / norm(axis)) * axis;
>         out.poses.push_back(pose_of(from.at + share * (to.at - from.at), axis, run));
>       }
>     }
>     from = to;
>     first = false;
>   }
>   if (first) throw Wrong{what + " is empty"};
> }
>
> std::string text_of(double v) {
>   char out[32];
>   std::snprintf(out, sizeof out, "%.4f", v);
>   return out;
> }
>
> }  // namespace
>
> int simulate(const std::vector<std::string>& args, std::string& out, std::string& err) {
>   std::string file;
>   bool json = false;
>   bool gpu = true;
>   for (std::size_t i = 1; i < args.size(); ++i) {
>     if (args[i] == "--json") {
>       json = true;
>     } else if (args[i] == "--no-gpu") {
>       gpu = false;
>     } else if (file.empty() && !args[i].starts_with("--")) {
>       file = args[i];
>     } else {
>       err += "fg simulate: unexpected \"" + args[i] + "\"\n" + kSimulateUsage;
>       return 1;
>     }
>   }
>   if (file.empty()) {
>     err += std::string("fg simulate: no setup file given\n") + kSimulateUsage;
>     return 1;
>   }
>   std::ifstream in(file, std::ios::binary);
>   if (!in) {
>     err += "fg simulate: cannot open \"" + file + "\"\n";
>     return 1;
>   }
>   std::ostringstream all;
>   all << in.rdbuf();
>   JsonValue setup;
>   JsonError bad;
>   if (!parse_json(all.str(), setup, bad) || setup.type != Type::Object) {
>     err += "fg simulate: \"" + file + "\" is not a setup file" +
>            (bad.message.empty() ? "" : ": line " + std::to_string(bad.line) + ": " + bad.message) +
>            "\n";
>     return 1;
>   }
>
>   api::EngineConfig config;
>   config.threads = std::clamp(std::thread::hardware_concurrency(), 1U, 8U);
>   config.gpu = gpu;
>   const auto engine = api::Engine::create(config);
>   api::Simulation ask;
>   auto motions = std::make_shared<api::Motions>();
>   api::ToolBalls body;
>   double margin = 0.0;
>   std::vector<std::string> names{"the part"};
>   try {
>     for (const auto& [name, value] : setup.members) {
>       static const char* const known[] = {"part", "around", "tool", "motions",
>                                           "step", "margin", "sizes"};
>       if (std::none_of(std::begin(known), std::end(known),
>                        [&n = name](const char* k) { return n == k; })) {
>         throw Wrong{"nobody knows \"" + name + "\""};
>       }
>     }
>     const auto load = [&](const JsonValue* v, const std::string& what) {
>       if (v == nullptr || v->type != Type::String) throw Wrong{what + " is not a file name"};
>       const std::filesystem::path path = std::filesystem::path(file).parent_path() / v->text;
>       std::string why;
>       auto scene = load_model(*engine, path.string(), {}, "fg simulate", why).scene;
>       if (scene == nullptr || scene->program == nullptr) {
>         err += why;
>         throw Wrong{"\"" + v->text + "\" has no field"};
>       }
>       return scene;
>     };
>     if (const JsonValue* const part = setup.get("part")) ask.part = load(part, "\"part\"");
>     if (const JsonValue* const around = setup.get("around")) {
>       for (const JsonValue& one : list(around, "\"around\"").items) {
>         api::PlacedScene placed;
>         placed.scene = load(one.get("file"), "the \"file\" of something around the part");
>         if (const JsonValue* const at = one.get("at")) {
>           const std::vector<double> n = numbers(at, "\"at\"");
>           if (n.size() != 3) throw Wrong{"\"at\" is not three numbers"};
>           placed.at.origin = {n[0], n[1], n[2]};
>         }
>         names.push_back(one.get("file")->text);
>         ask.around.push_back(std::move(placed));
>       }
>     }
>     const JsonValue* const t = setup.get("tool");
>     if (t == nullptr || t->type != Type::Object) throw Wrong{"there is no \"tool\""};
>     api::BallNoseTool tool;
>     tool.radius = number(t->get("radius"), "the tool's \"radius\"");
>     tool.length = number(t->get("length"), "the tool's \"length\"");
>     tool.holder_radius = number_or(*t, "holder_radius", 0.0);
>     tool.holder_length = number_or(*t, "holder_length", 0.0);
>     tool.miss = number_or(*t, "miss", tool.miss);
>     tool.holder_miss = number_or(*t, "holder_miss", tool.holder_miss);
>     body = api::balls(tool);
>     motions->body = body.balls;
>     if (body.balls.empty()) throw Wrong{"the \"tool\" is not a tool"};
>     margin = number_or(setup, "margin", 0.0);
>     const double step = number_or(setup, "step", 0.5);
>     if (!(step > 0.0)) throw Wrong{"\"step\" is not above 0"};
>     for (const JsonValue& motion : list(setup.get("motions"), "\"motions\"").items) {
>       add_motion(motion, "motion " + std::to_string(motions->runs + 1), step,
>                  tool.length + tool.holder_length, *motions);
>     }
>     if (const JsonValue* const sizes = setup.get("sizes")) {
>       if (sizes->type != Type::Object) throw Wrong{"\"sizes\" is not {name: values}"};
>       std::vector<std::vector<double>> columns;
>       for (const auto& [name, values] : sizes->members) {
>         ask.sizes.push_back(name);
>         columns.push_back(numbers(&values, "the values of \"" + name + "\""));
>         if (columns.back().size() != columns[0].size()) {
>           throw Wrong{"the sizes do not all have the same number of values"};
>         }
>       }
>       for (std::size_t row = 0; !columns.empty() && row < columns[0].size(); ++row) {
>         for (const std::vector<double>& c : columns) ask.values.push_back(c[row]);
>       }
>     }
>   } catch (const Wrong& w) {
>     err += "fg simulate: " + w.why + "\n";
>     return 1;
>   }
>   ask.motions = motions;
>   const std::vector<std::string> sizes = ask.sizes;
>   const std::vector<double> values = ask.values;
>   const auto job = engine->simulate(std::move(ask));
>   if (job->wait() != api::JobState::Succeeded) {
>     err += "fg simulate: " + job->failure() + "\n";
>     return 2;
>   }
>   const api::SimulationResult& r = job->result();
>
>   // The tool can stick out of its balls by `miss`, so that is taken off everywhere.
>   const auto certain = [&body](const brick::Score& s) {
>     return s.at_least > -brick::kFar ? s.at_least - body.miss : -brick::kFar;
>   };
>   std::size_t clear = 0;
>   for (const api::MotionScore& m : r.scores) clear += certain(m.score) > margin ? 1 : 0;
>   if (json) {
>     JsonWriter w;
>     w.begin_object();
>     w.key("device").text(r.device.empty() ? "processor" : r.device);
>     w.key("shank_may_be_larger_by").number(body.miss);
>     w.key("holder_is_taken_larger_by").number(body.larger);
>     w.key("margin").number(margin);
>     w.key("looks").count(motions->poses.size());
>     w.key("versions").begin_array();
>     for (std::uint32_t v = 0; v < r.versions; ++v) {
>       w.begin_object();
>       if (!sizes.empty()) {
>         w.key("sizes").begin_object(true);
>         for (std::size_t i = 0; i < sizes.size(); ++i) {
>           w.key(sizes[i]).exact(values[v * sizes.size() + i]);
>         }
>         w.end_object();
>       }
>       if (!r.problems[v].empty()) w.key("problem").text(r.problems[v]);
>       w.key("motions").begin_array();
>       for (std::uint32_t run = 0; run < r.runs && r.problems[v].empty(); ++run) {
>         const api::MotionScore& m = r.scores[std::size_t{v} * r.runs + run];
>         const brick::Score& s = m.score;
>         const bool known = s.pose != brick::kNoPose;
>         w.begin_object(true);
>         w.key("clear").flag(certain(s) > margin);
>         w.key("at_least");
>         certain(s) > -brick::kFar ? w.number(certain(s)) : w.null();
>         w.key("clearance");
>         known ? w.number(s.clearance) : w.null();
>         if (known) {
>           const brick::Pose& p = motions->poses[s.pose];
>           w.key("near").text(names[m.what]);
>           w.key("with").text(s.ball >= body.holder ? "holder" : "tool");
>           w.key("node").count(m.patch.node());
>           w.key("face").count(m.patch.face());
>           w.key("provenance");
>           api::patch_json(m.patch, w);
>           w.key("tip").begin_array(true).number(p.x).number(p.y).number(p.z).end_array();
>         }
>         w.key("cuts_in").count(s.gouging);
>         w.key("unsure").count(s.unsure);
>         w.end_object();
>       }
>       w.end_array();
>       w.end_object();
>     }
>     w.end_array();
>     w.end_object();
>     out += w.take() + "\n";
>   } else {
>     for (std::uint32_t v = 0; v < r.versions; ++v) {
>       if (!sizes.empty()) {
>         out += "version " + std::to_string(v + 1) + ":";
>         for (std::size_t i = 0; i < sizes.size(); ++i) {
>           out += " " + sizes[i] + " = " + text_of(values[v * sizes.size() + i]);
>         }
>         out += r.problems[v].empty() ? "\n" : ": " + r.problems[v] + "\n";
>       }
>       for (std::uint32_t run = 0; run < r.runs && r.problems[v].empty(); ++run) {
>         const api::MotionScore& m = r.scores[std::size_t{v} * r.runs + run];
>         const brick::Score& s = m.score;
>         const double least = certain(s);
>         out += "  motion " + std::to_string(run + 1) + ": ";
>         if (least > margin) {
>           out += "clear, at least " + text_of(least) + " mm";
>         } else if (s.gouging != 0) {
>           out += "cuts in at " + std::to_string(s.gouging) + " places, " +
>                  text_of(-static_cast<double>(s.clearance)) + " mm deep";
>         } else if (s.unsure != 0) {
>           out += "cannot tell at " + std::to_string(s.unsure) + " places";
>         } else {
>           out += "closer than wanted: only " + text_of(least) + " mm is certain";
>         }
>         if (s.pose != brick::kNoPose) {
>           const brick::Pose& p = motions->poses[s.pose];
>           out += std::string(s.ball >= body.holder ? " (the holder" : " (the tool") +
>                  " is nearest to " + names[m.what] + " with the tip at " + text_of(p.x) + ", " +
>                  text_of(p.y) + ", " + text_of(p.z) + ")";
>         }
>         out += "\n";
>       }
>     }
>     out += std::to_string(clear) + " of " + std::to_string(r.scores.size()) +
>            " motions are clear. " + std::to_string(motions->poses.size()) +
>            " places looked at for each version. Between them nobody looked.\n";
>     if (body.holder < body.balls.size()) {
>       out += "The holder is taken larger than it is, by no more than " + text_of(body.larger) +
>              " mm.\n";
>     }
>   }
>   return clear == r.scores.size() ? 0 : 3;
> }
>
> }  // namespace fg::cli
> ```
<!-- context:end -->

## Connections
- [[Memory_4]] - `imports` [EXTRACTED]
- [[Place_2]] - `contains` [EXTRACTED]
- [[Wrong]] - `contains` [EXTRACTED]
- [[add_motion()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[fgmodel.h]] - `imports` [EXTRACTED]
- [[fgsimulate.h]] - `imports` [EXTRACTED]
- [[filesystem]] - `imports` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[json_value.h]] - `imports` [EXTRACTED]
- [[list()]] - `contains` [EXTRACTED]
- [[number()_10]] - `contains` [EXTRACTED]
- [[number_or()]] - `contains` [EXTRACTED]
- [[numbers()]] - `contains` [EXTRACTED]
- [[place_of()]] - `contains` [EXTRACTED]
- [[pose_of()]] - `contains` [EXTRACTED]
- [[simulate()_1]] - `contains` [EXTRACTED]
- [[sstream]] - `imports` [EXTRACTED]
- [[text_of()_6]] - `contains` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225