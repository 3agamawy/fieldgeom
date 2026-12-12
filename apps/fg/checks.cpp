#include "checks_command.h"

#include <charconv>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <memory>
#include <string_view>

#include "fieldgeom/api/checks.h"
#include "fieldgeom/api/engine.h"
#include "fieldgeom/api/requirements.h"
#include "fieldgeom/api/scene.h"
#include "fieldgeom/core/job.h"
#include "fieldgeom/core/json.h"
#include "fieldgeom/eval/evaluator.h"
#include "fieldgeom/mesh/export.h"
#include "model.h"

namespace fg::cli {
namespace {

const char* const kDfmUsage =
    "usage:\n"
    "  fg dfm <file> walls --under <mm>          walls thinner than this, each with its bound\n"
    "  fg dfm <file> corners --tool-radius <mm>  inside corners the endmill does not fit\n"
    "                [--way <x> <y> <z>]         the axis of the tool (default: 0 0 1)\n"
    "  fg dfm <file> reach [--way <x> <y> <z>]   the share of every face a tool reaches that\n"
    "                                            comes from this side (default: from above)\n"
    "                [--against <file>]          a fixture that stands in the way\n"
    "  fg dfm <file> clearance --against <file>  the least distance between the two bodies\n"
    "                [--tolerance <mm>]          how narrow its interval is to be (default: 0.01)\n"
    "  all: [--spacing <mm>] [--json] [--set <name>=<value>]...\n";

const char* const kRequireUsage =
    "usage:\n"
    "  fg require <file> <requirements>      every requirement of the requirements file,\n"
    "                                        answered for the model: yes, no or cannot say\n"
    "             [--body <name>=<file>]...  a body the requirements name: a fixture, a part\n"
    "             [--json]                   the engine's own answer\n"
    "             [--set <name>=<value>]...\n";

const char* const kMeshUsage =
    "usage:\n"
    "  fg mesh <file> --out <file.stl> [--cell <mm>] [--json] [--set <name>=<value>]...\n"
    "Writes the surface as a binary STL with its corners on the edges of the part, and\n"
    "<file.stl>.records with the record of the face of every triangle.\n";

bool number(std::string_view text, double& out) {
  const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), out);
  return error == std::errc{} && end == text.data() + text.size() && std::isfinite(out);
}

std::string text_of(double v) {
  char buffer[40];
  const auto end = std::to_chars(buffer, buffer + sizeof buffer, v).ptr;
  return std::string(buffer, end);
}

std::string point_text(const Vec3& p) {
  return "(" + text_of(p.x) + ", " + text_of(p.y) + ", " + text_of(p.z) + ")";
}

std::string percent(double share) {
  char buffer[32];
  std::snprintf(buffer, sizeof buffer, "%.1f%%", 100.0 * share);
  return buffer;
}

void write_text(const api::DfmReport& r, std::string& out) {
  if (!r.note.empty()) {
    out += "no answer: " + r.note + "\n";
    return;
  }
  switch (r.check) {
    case api::DfmCheck::Clearance: {
      const dfm::Clearance& c = r.clearance;
      out += std::string("the bodies are ") + dfm::to_string(c.relation) + "\n";
      if (c.relation == dfm::Relation::Apart) {
        out += "least distance: between " + text_of(c.least) + " and " + text_of(c.most) +
               " mm (certified)" + (c.reached ? "" : ", wider than the tolerance asked") + "\n";
      } else if (c.relation == dfm::Relation::Touching) {
        out += "least distance: at most " + text_of(c.most) +
               " mm, and 0 is not excluded (a bound only)\n";
      } else if (c.relation == dfm::Relation::Cutting) {
        out += "a point inside both: " + point_text(c.inside_both) + "\n";
      }
      if (!c.note.empty()) out += c.note + "\n";
      break;
    }
    case api::DfmCheck::Walls: {
      const dfm::Walls& w = r.walls;
      out += std::to_string(w.thin.size()) + " face(s) with a wall under " + text_of(w.under) +
             " mm, " + std::to_string(w.points) + " points looked at, " +
             std::to_string(w.skipped) + " not measured\n";
      for (const dfm::ThinWall& t : w.thin) {
        out += "  " + text_of(t.least) + " mm, within " + text_of(t.bound) + ", at " +
               point_text(t.at) + ", face " + to_text(t.face) + " to " + to_text(t.opposite) + "\n";
      }
      if (!w.note.empty()) out += w.note + "\n";
      break;
    }
    case api::DfmCheck::Corners: {
      const dfm::Corners& c = r.corners;
      out += std::to_string(c.corners.size()) + " inside corner(s), a tool of radius " +
             text_of(c.tool_radius) + " mm is refused at " + std::to_string(c.refused) + "\n";
      for (const dfm::Corner& k : c.corners) {
        out += std::string("  ") + (k.fits ? "fits   " : "refused") + " " +
               (k.sharp ? std::string("a sharp edge")
                        : "a round of radius " + text_of(k.radius) + " mm") +
               " at " + point_text(k.at) + ", face " + to_text(k.a) +
               (k.b.none() ? "" : " and " + to_text(k.b)) + "\n";
      }
      break;
    }
    case api::DfmCheck::Reach: {
      const dfm::Reach& reach = r.reach;
      out += std::to_string(reach.faces.size()) + " face(s), " + std::to_string(reach.unreached) +
             " not reached at all, " + std::to_string(reach.rays) + " lines followed\n";
      for (const dfm::FaceReach& f : reach.faces) {
        out += "  " + percent(f.share()) + " of " + std::to_string(f.points) + " points, face " +
               to_text(f.face) + "\n";
      }
      if (!reach.note.empty()) out += reach.note + "\n";
      break;
    }
  }
}

// True: the check found what it looks for.
bool found(const api::DfmReport& r) {
  switch (r.check) {
    case api::DfmCheck::Clearance:
      return r.clearance.relation != dfm::Relation::Apart;
    case api::DfmCheck::Walls:
      return !r.walls.thin.empty();
    case api::DfmCheck::Corners:
      return r.corners.refused != 0;
    case api::DfmCheck::Reach:
      return r.reach.unreached != 0;
  }
  return false;
}

}  // namespace

int dfm(const std::vector<std::string>& args, std::string& out, std::string& err) {
  const auto usage = [&](const std::string& why) {
    err += "fg dfm: " + why + "\n" + kDfmUsage;
    return 1;
  };
  std::string file;
  std::string check;
  std::string against;
  std::vector<std::string> sets;
  bool json = false;
  api::DfmRequest request;
  for (std::size_t i = 1; i < args.size(); ++i) {
    const auto value = [&](double& into) {
      if (i + 1 == args.size() || !number(args[i + 1], into)) return false;
      ++i;
      return true;
    };
    if (args[i] == "--json") {
      json = true;
    } else if (args[i] == "--set") {
      if (i + 1 == args.size()) return usage("--set takes name=value");
      sets.push_back(args[++i]);
    } else if (args[i] == "--against") {
      if (i + 1 == args.size()) return usage("--against takes a file");
      against = args[++i];
    } else if (args[i] == "--under") {
      if (!value(request.under)) return usage("--under takes a thickness in mm");
    } else if (args[i] == "--tool-radius") {
      if (!value(request.tool_radius)) return usage("--tool-radius takes a radius in mm");
    } else if (args[i] == "--spacing") {
      if (!value(request.spacing)) return usage("--spacing takes a length in mm");
    } else if (args[i] == "--tolerance") {
      if (!value(request.clearance.tolerance)) return usage("--tolerance takes a length in mm");
    } else if (args[i] == "--way") {
      if (!value(request.way.x) || !value(request.way.y) || !value(request.way.z)) {
        return usage("--way takes three numbers");
      }
      if (!(norm(request.way) > 0.0)) return usage("--way has no length");
    } else if (args[i].starts_with("--")) {
      return usage("unexpected \"" + args[i] + "\"");
    } else if (file.empty()) {
      file = args[i];
    } else if (check.empty()) {
      check = args[i];
    } else {
      return usage("unexpected \"" + args[i] + "\"");
    }
  }
  if (file.empty()) return usage("no file given");
  if (!api::dfm_check(check, request.check)) {
    return usage(check.empty() ? "no check named: walls, corners, reach or clearance"
                               : "\"" + check + "\" is no check");
  }
  if (request.check == api::DfmCheck::Clearance && against.empty()) {
    return usage("a clearance needs --against <file>");
  }
  if (request.check == api::DfmCheck::Walls && !(request.under > 0.0)) {
    return usage("walls needs --under <mm>");
  }
  if (request.check == api::DfmCheck::Corners && !(request.tool_radius > 0.0)) {
    return usage("corners needs --tool-radius <mm>");
  }

  const auto engine = api::Engine::create();
  const std::shared_ptr<const api::Scene> scene =
      load_model(*engine, file, sets, "fg dfm", err).scene;
  if (scene == nullptr) return 1;
  if (scene->program == nullptr) {
    err += "fg dfm: \"" + file + "\" has no field: there is nothing to ask\n";
    return 1;
  }
  if (!against.empty()) {
    request.other = load_model(*engine, against, {}, "fg dfm", err).scene;
    if (request.other == nullptr) return 1;
    if (request.other->program == nullptr) {
      err += "fg dfm: \"" + against + "\" has no field: there is nothing to ask\n";
      return 1;
    }
  }
  const auto job = engine->dfm(scene, request);
  if (job->wait() != api::JobState::Succeeded) {
    err += "fg dfm: " + job->failure() + "\n";
    return 1;
  }
  const api::DfmReport& report = job->report();
  if (json) {
    JsonWriter w;
    api::write_json(report, w);
    out += w.take();
  } else {
    write_text(report, out);
  }
  if (!report.note.empty()) return 1;
  return found(report) ? 2 : 0;
}

int require(const std::vector<std::string>& args, std::string& out, std::string& err) {
  const auto usage = [&](const std::string& why) {
    err += "fg require: " + why + "\n" + kRequireUsage;
    return 1;
  };
  std::string file;
  std::string asked;
  std::vector<std::pair<std::string, std::string>> bodies;
  std::vector<std::string> sets;
  bool json = false;
  for (std::size_t i = 1; i < args.size(); ++i) {
    if (args[i] == "--json") {
      json = true;
    } else if (args[i] == "--set") {
      if (i + 1 == args.size()) return usage("--set takes name=value");
      sets.push_back(args[++i]);
    } else if (args[i] == "--body") {
      const std::size_t cut = i + 1 == args.size() ? std::string::npos : args[i + 1].find('=');
      if (cut == std::string::npos || cut == 0 || cut + 1 == args[i + 1].size()) {
        return usage("--body takes name=file");
      }
      bodies.emplace_back(args[i + 1].substr(0, cut), args[i + 1].substr(cut + 1));
      ++i;
    } else if (args[i].starts_with("--")) {
      return usage("unexpected \"" + args[i] + "\"");
    } else if (file.empty()) {
      file = args[i];
    } else if (asked.empty()) {
      asked = args[i];
    } else {
      return usage("unexpected \"" + args[i] + "\"");
    }
  }
  if (file.empty()) return usage("no file given");
  if (asked.empty()) return usage("no requirements file given");

  api::RequireRequest request;
  {
    std::ifstream in(asked, std::ios::binary);
    if (!in) {
      err += "fg require: \"" + asked + "\" cannot be read\n";
      return 1;
    }
    const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    Diagnostics found;
    if (!api::from_json(text, request.requirements, found)) {
      for (const Diagnostic& d : found.items()) {
        err += "fg require: \"" + asked + "\"" +
               (d.line != 0 ? ", line " + std::to_string(d.line) : std::string()) + ": " +
               d.message + "\n";
      }
      return 1;
    }
  }
  const auto engine = api::Engine::create();
  const std::shared_ptr<const api::Scene> scene =
      load_model(*engine, file, sets, "fg require", err).scene;
  if (scene == nullptr) return 1;
  if (scene->program == nullptr) {
    err += "fg require: \"" + file + "\" has no field: there is nothing to ask\n";
    return 1;
  }
  for (const auto& [name, path] : bodies) {
    std::shared_ptr<const api::Scene> body = load_model(*engine, path, {}, "fg require", err).scene;
    if (body == nullptr) return 1;
    request.others.push_back({name, std::move(body)});
  }
  const auto job = engine->require(scene, std::move(request));
  if (job->wait() != api::JobState::Succeeded || job->reports().empty()) {
    err += "fg require: " + job->failure() + "\n";
    return 1;
  }
  const api::RequirementReport& report = job->reports().front();
  if (json) {
    out += api::to_json(report);
  } else {
    for (const api::Outcome& o : report.outcomes) {
      const Verdict& v = o.verdict;
      out += o.name + ": " + (o.target ? to_string(v.answer) : "no target");
      if (v.has_value) {
        out += ", " + text_of(v.value) + " within " + text_of(v.bound);
        if (o.has_limit) out += " against " + text_of(o.limit);
      }
      if (v.has_place) out += ", at " + point_text(v.at);
      if (!v.record.none()) out += ", face " + to_text(v.record);
      if (v.proof == Proof::AtPoints) {
        out += ", at " + std::to_string(v.points) + " points";
        if (v.spacing > 0.0) out += " " + text_of(v.spacing) + " mm apart";
      } else if (v.proof == Proof::Everywhere) {
        out += ", everywhere";
      }
      out += v.why.empty() ? "\n" : ". " + v.why + "\n";
    }
    char took[32];
    std::snprintf(took, sizeof took, "%.2f", report.seconds);
    out += std::to_string(report.outcomes.size()) + " requirements: " + std::to_string(report.yes) +
           " yes, " + std::to_string(report.no) + " no, " + std::to_string(report.cannot_say) +
           " cannot say, " + std::to_string(report.no_target) + " without a target, in " + took +
           " s\n";
    if (!report.note.empty()) out += report.note + "\n";
  }
  if (!report.note.empty()) return 1;
  return report.yes == report.outcomes.size() ? 0 : 2;
}

int mesh(const std::vector<std::string>& args, std::string& out, std::string& err) {
  const auto usage = [&](const std::string& why) {
    err += "fg mesh: " + why + "\n" + kMeshUsage;
    return 1;
  };
  std::string file;
  std::string to;
  std::vector<std::string> sets;
  bool json = false;
  mesh::ExportOptions options;
  for (std::size_t i = 1; i < args.size(); ++i) {
    if (args[i] == "--json") {
      json = true;
    } else if (args[i] == "--set") {
      if (i + 1 == args.size()) return usage("--set takes name=value");
      sets.push_back(args[++i]);
    } else if (args[i] == "--out") {
      if (i + 1 == args.size()) return usage("--out takes a file");
      to = args[++i];
    } else if (args[i] == "--cell") {
      if (i + 1 == args.size() || !number(args[i + 1], options.cell) || !(options.cell > 0.0)) {
        return usage("--cell takes a length in mm");
      }
      ++i;
    } else if (file.empty() && !args[i].starts_with("--")) {
      file = args[i];
    } else {
      return usage("unexpected \"" + args[i] + "\"");
    }
  }
  if (file.empty()) return usage("no file given");
  if (to.empty()) return usage("no --out given");

  const auto engine = api::Engine::create();
  const std::shared_ptr<const api::Scene> scene =
      load_model(*engine, file, sets, "fg mesh", err).scene;
  if (scene == nullptr) return 1;
  if (scene->program == nullptr) {
    err += "fg mesh: \"" + file + "\" has no field: there is no surface\n";
    return 1;
  }
  const std::unique_ptr<eval::Evaluator> evaluator =
      eval::make_reference_evaluator(scene->program, 1);
  const mesh::ExportMesh made =
      mesh::export_mesh(*scene->program, *evaluator, options, null_job_context());
  if (made.triangles.empty()) {
    err +=
        "fg mesh: no mesh: " + (made.note.empty() ? std::string("no surface") : made.note) + "\n";
    return 1;
  }
  const auto write = [&](const std::string& path, const std::string& bytes) {
    std::ofstream file_out(path, std::ios::binary);
    file_out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
    if (file_out) return true;
    err += "fg mesh: \"" + path + "\" could not be written\n";
    return false;
  };
  if (!write(to, mesh::stl_bytes(made)) || !write(to + ".records", mesh::records_text(made))) {
    return 1;
  }
  const std::uint64_t open = mesh::open_sides(made);
  if (json) {
    JsonWriter w;
    w.begin_object();
    w.key("file").text(to);
    w.key("records").text(to + ".records");
    w.key("cell").number(made.cell);
    w.key("points").count(made.points.size());
    w.key("triangles").count(made.triangles.size() / 3);
    w.key("on_faces").count(made.on_faces);
    w.key("on_edges").count(made.on_edges);
    w.key("on_corners").count(made.on_corners);
    w.key("not_refined").count(made.not_refined);
    w.key("thin").count(made.thin);
    w.key("uncertain").count(made.uncertain);
    w.key("open_sides").count(open);
    w.end_object();
    out += w.take();
  } else {
    out += to + ": " + std::to_string(made.triangles.size() / 3) + " triangles, " +
           std::to_string(made.points.size()) + " corners (" + std::to_string(made.on_edges) +
           " on an edge of the part, " + std::to_string(made.on_corners) + " on a corner, " +
           std::to_string(made.not_refined) + " not placed), cells of " + text_of(made.cell) +
           " mm, " + std::to_string(open) + " open sides\n";
    out += to + ".records: the record of the face of every triangle\n";
  }
  return 0;
}

}  // namespace fg::cli
