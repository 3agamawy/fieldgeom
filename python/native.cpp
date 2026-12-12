// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The engine facade as plain C functions, for python/fieldgeom (docs/ARCHITECTURE.md, section 12).
// Arrays go in and out as they lie in memory, without text and without a copy on the way. What
// fails returns null or a negative number and writes why into `why`.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <exception>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "fieldgeom/api/document.h"
#include "fieldgeom/api/engine.h"
#include "fieldgeom/core/diagnostic.h"
#include "fieldgeom/core/json.h"
#include "fieldgeom/core/json_value.h"
#include "fieldgeom/io/source.h"

#ifdef _WIN32
#define FG_OUT extern "C" __declspec(dllexport)
#else
#define FG_OUT extern "C" __attribute__((visibility("default")))
#endif

namespace {

namespace api = fg::api;
namespace brick = fg::brep::brick;

using Scene = std::shared_ptr<const api::Scene>;
using Motions = std::shared_ptr<const api::Motions>;

struct Text {
  char* at;
  int room;
  void say(std::string_view what) const {
    if (at == nullptr || room <= 0) return;
    const std::size_t n = std::min(what.size(), static_cast<std::size_t>(room) - 1);
    std::memcpy(at, what.data(), n);
    at[n] = 0;
  }
};

// No exception may leave a C function.
template <class Out, class Work>
Out guarded(const Text& why, Out failed, const Work& work) {
  try {
    return work();
  } catch (const std::exception& e) {
    why.say(e.what());
  } catch (...) {
    why.say("an unknown failure");
  }
  return failed;
}

// One name a line.
std::vector<std::string> lines(const char* text) {
  std::vector<std::string> out;
  std::string_view rest = text != nullptr ? text : "";
  while (!rest.empty()) {
    const std::size_t end = std::min(rest.find('\n'), rest.size());
    out.emplace_back(rest.substr(0, end));
    rest.remove_prefix(std::min(end + 1, rest.size()));
  }
  return out;
}

bool ended_well(api::Job& job, const Text& why) {
  const api::JobState state = job.wait();
  if (state == api::JobState::Succeeded) return true;
  why.say(state == api::JobState::Failed ? job.failure() : "cancelled");
  return false;
}

}  // namespace

// Changes with every change of these functions.
FG_OUT int fg_abi() { return 4; }

FG_OUT void* fg_engine(unsigned threads, int gpu, char* why, int room) {
  return guarded<void*>({why, room}, nullptr, [&]() -> void* {
    api::EngineConfig config;
    config.threads = std::max(1U, threads);
    config.gpu = gpu != 0;
    return api::Engine::create(config).release();
  });
}
FG_OUT void fg_engine_free(void* engine) { delete static_cast<api::Engine*>(engine); }

FG_OUT void* fg_load(void* engine, const char* name, const char* bytes, std::uint64_t size,
                     char* why, int room) {
  const Text said{why, room};
  return guarded<void*>(said, nullptr, [&]() -> void* {
    const auto job = static_cast<api::Engine*>(engine)->load(std::make_unique<fg::io::MemorySource>(
        name, std::string(bytes, static_cast<std::size_t>(size))));
    if (!ended_well(*job, said)) return nullptr;
    const Scene scene = job->scene();
    if (scene == nullptr || scene->program == nullptr) {
      std::string all = "there is nothing in it to evaluate";
      for (const auto* list : {&scene->import.diagnostics, &scene->diagnostics}) {
        for (const fg::Diagnostic& d : list->items()) all += "; " + d.message;
      }
      said.say(all);
      return nullptr;
    }
    return new Scene(scene);
  });
}
FG_OUT void fg_scene_free(void* scene) { delete static_cast<Scene*>(scene); }

// The parameters of a design as JSON, its box, and whether it is a design. Returns the length.
FG_OUT int fg_scene_about(void* scene, double* box, char* text, int room) {
  return guarded<int>({text, room}, -1, [&] {
    const api::Scene& s = **static_cast<Scene*>(scene);
    const fg::Box3& b = s.program->bounds;
    const double all[6] = {b.lo.x, b.lo.y, b.lo.z, b.hi.x, b.hi.y, b.hi.z};
    std::copy(all, all + 6, box);
    fg::JsonWriter w;
    w.begin_object();
    w.key("design").flag(s.faces != nullptr);
    w.key("sizes").begin_object();
    for (const fg::graph::Param& p : s.graph.params()) w.key(p.name).exact(p.value);
    w.end_object();
    w.end_object();
    const std::string out = w.take();
    Text{text, room}.say(out);
    return static_cast<int>(out.size());
  });
}

// The round features recognised on the solids of an imported part (step #23): the engine's own
// list, as api::Document gives it and `fg features --json` prints it. Returns the length.
FG_OUT int fg_round_features(void* scene, char* text, int room) {
  return guarded<int>({text, room}, -1, [&] {
    const std::string out = api::Document::open(*static_cast<Scene*>(scene))->round_features_json();
    Text{text, room}.say(out);
    return static_cast<int>(out.size());
  });
}

FG_OUT void* fg_changed(void* scene, const char* names, const double* values, char* why, int room) {
  const Text said{why, room};
  return guarded<void*>(said, nullptr, [&]() -> void* {
    std::vector<api::NewSize> sizes;
    for (std::string& name : lines(names)) {
      const double value = values[sizes.size()];
      sizes.push_back({std::move(name), value});
    }
    std::string reason;
    const Scene out = api::changed(**static_cast<Scene*>(scene), sizes, reason);
    if (out == nullptr) {
      said.say(reason);
      return nullptr;
    }
    return new Scene(out);
  });
}

// The requirements of a design, answered (step #34, fieldgeom/api/requirements.h).
//   requirements  the text of a requirements file
//   names, others the bodies the requirements name: one name a line, and as many scenes
//   versions      null, or JSON: a list of objects, each other values for some of the design's
//                 named sizes. One report a version then, in their order
// Returns the reports, or null with `why`. Each report is the engine's own JSON.
struct Reports {
  std::string text;  // one after the other, with the byte 30 between two
  std::vector<double> seconds;
};
FG_OUT void* fg_require(void* engine, void* scene, const char* requirements, const char* names,
                        void* const* others, const char* versions, char* why, int room) {
  const Text said{why, room};
  return guarded<void*>(said, nullptr, [&]() -> void* {
    api::RequireRequest request;
    fg::Diagnostics found;
    if (!api::from_json(requirements != nullptr ? requirements : "", request.requirements, found)) {
      const fg::Diagnostic& d = found.items().front();
      said.say((d.line != 0 ? "line " + std::to_string(d.line) + ": " : std::string()) + d.message);
      return nullptr;
    }
    for (std::string& name : lines(names)) {
      const std::size_t i = request.others.size();
      request.others.push_back({std::move(name), *static_cast<Scene*>(others[i])});
    }
    if (versions != nullptr) {
      fg::JsonValue list;
      fg::JsonError error;
      if (!fg::parse_json(versions, list, error) || list.type != fg::JsonValue::Type::Array ||
          list.items.empty()) {
        said.say("the versions are not a list of objects of sizes");
        return nullptr;
      }
      for (const fg::JsonValue& version : list.items) {
        std::vector<api::NewSize> sizes;
        for (const fg::JsonMember& m : version.members) {
          if (m.second.type != fg::JsonValue::Type::Number) {
            said.say("the size \"" + m.first + "\" of a version is not a number");
            return nullptr;
          }
          sizes.push_back({m.first, m.second.number});
        }
        if (version.type != fg::JsonValue::Type::Object) {
          said.say("the versions are not a list of objects of sizes");
          return nullptr;
        }
        request.versions.push_back(std::move(sizes));
      }
    }
    const auto job =
        static_cast<api::Engine*>(engine)->require(*static_cast<Scene*>(scene), std::move(request));
    if (!ended_well(*job, said)) return nullptr;
    auto out = std::make_unique<Reports>();
    for (const api::RequirementReport& report : job->reports()) {
      if (!out->seconds.empty()) out->text += '\x1e';
      out->text += api::to_json(report);
      out->seconds.push_back(report.seconds);
    }
    return out.release();
  });
}
FG_OUT void fg_reports_free(void* reports) { delete static_cast<Reports*>(reports); }
// How many reports, and how many bytes their text has.
FG_OUT void fg_reports_about(void* reports, std::uint64_t* numbers) {
  const Reports& r = *static_cast<Reports*>(reports);
  numbers[0] = r.seconds.size();
  numbers[1] = r.text.size();
}
// The text, without an end mark, and the seconds each report took.
FG_OUT void fg_reports_read(void* reports, char* text, double* seconds) {
  const Reports& r = *static_cast<Reports*>(reports);
  std::memcpy(text, r.text.data(), r.text.size());
  std::copy(r.seconds.begin(), r.seconds.end(), seconds);
}

// Distances, with a stated error for each. `within`: how far off they may be, so that the GPU can
// answer. 0: the reference does. state: 1 exact within the error, 0 only a bound.
// `patch`: null, or room for the provenance record of every point (fieldgeom/core/patch_id.h).
FG_OUT int fg_distances(void* engine, void* scene, const double* points, std::uint64_t count,
                        double within, double* value, double* error, std::uint8_t* state,
                        std::uint64_t* patch, char* why, int room) {
  const Text said{why, room};
  return guarded<int>(said, -1, [&] {
    std::vector<fg::Vec3> at(static_cast<std::size_t>(count));
    for (std::size_t i = 0; i < at.size(); ++i) {
      at[i] = {points[3 * i], points[3 * i + 1], points[3 * i + 2]};
    }
    fg::eval::EvalOptions options;
    options.within_mm = within;
    const auto job = static_cast<api::Engine*>(engine)->evaluate(*static_cast<Scene*>(scene),
                                                                 std::move(at), options);
    if (!ended_well(*job, said)) return -1;
    for (std::size_t i = 0; i < job->samples().size(); ++i) {
      const fg::eval::Sample& s = job->samples()[i];
      value[i] = s.value;
      error[i] = s.error_bound;
      state[i] = s.status == fg::eval::Status::Certified ? 1 : 0;
      if (patch != nullptr) patch[i] = s.patch.bits;
    }
    return 0;
  });
}

// Four numbers for each ball. Returns how many there are. `about`: the first ball of the holder,
// `miss` and `larger`, as in fg::api::ToolBalls.
FG_OUT int fg_tool(const double* sizes, float* out, int room_for, double* about) {
  return guarded<int>({nullptr, 0}, -1, [&] {
    const api::BallNoseTool tool{sizes[0], sizes[1], sizes[2], sizes[3], sizes[4], sizes[5]};
    const api::ToolBalls made = api::balls(tool);
    const std::vector<brick::Ball>& all = made.balls;
    about[0] = made.holder;
    about[1] = made.miss;
    about[2] = made.larger;
    if (static_cast<int>(all.size()) <= room_for) {
      std::memcpy(out, all.data(), all.size() * sizeof(brick::Ball));
    }
    return static_cast<int>(all.size());
  });
}

// `runs` motions of `steps` places each. `turns`: a quaternion w x y z for each place, or null.
FG_OUT void* fg_motions(const float* balls, std::uint32_t ball_count, const double* places,
                        const double* turns, std::uint32_t runs, std::uint32_t steps, char* why,
                        int room) {
  const Text said{why, room};
  return guarded<void*>(said, nullptr, [&]() -> void* {
    auto out = std::make_shared<api::Motions>();
    out->body.resize(ball_count);
    std::memcpy(out->body.data(), balls, ball_count * sizeof(brick::Ball));
    out->runs = runs;
    out->poses.resize(std::size_t{runs} * steps);
    for (std::size_t i = 0; i < out->poses.size(); ++i) {
      brick::Pose& p = out->poses[i];
      p = {places[3 * i],
           places[3 * i + 1],
           places[3 * i + 2],
           {1.0F, 0.0F, 0.0F, 0.0F},
           static_cast<std::uint32_t>(i / steps),
           0};
      for (std::size_t k = 0; k < 4 && turns != nullptr; ++k) {
        p.turn[k] = static_cast<float>(turns[4 * i + k]);
      }
    }
    const std::string bad = fg::brep::check_poses(out->body, out->poses, runs, 1);
    if (!bad.empty()) {
      said.say(bad);
      return nullptr;
    }
    return new Motions(std::move(out));
  });
}
FG_OUT void fg_motions_free(void* motions) { delete static_cast<Motions*>(motions); }

// `frames`: twelve numbers for each scene around the part: its origin and its x, y and z axes.
FG_OUT void* fg_simulate(void* engine, void* part, void* const* around, const double* frames,
                         std::uint32_t around_count, void* motions, const char* names,
                         const double* values, std::uint64_t value_count, double tolerance,
                         int by_faces, char* why, int room) {
  const Text said{why, room};
  return guarded<void*>(said, nullptr, [&]() -> void* {
    api::Simulation ask;
    if (part != nullptr) ask.part = *static_cast<Scene*>(part);
    for (std::uint32_t k = 0; k < around_count; ++k) {
      const double* f = frames + 12 * std::size_t{k};
      ask.around.push_back(
          {*static_cast<Scene*>(around[k]),
           {{f[0], f[1], f[2]}, {f[3], f[4], f[5]}, {f[6], f[7], f[8]}, {f[9], f[10], f[11]}}});
    }
    ask.motions = *static_cast<Motions*>(motions);
    ask.sizes = lines(names);
    ask.values.assign(values, values + value_count);
    ask.tolerance = static_cast<float>(tolerance);
    ask.by_faces = by_faces != 0;
    const auto job = static_cast<api::Engine*>(engine)->simulate(std::move(ask));
    if (!ended_well(*job, said)) return nullptr;
    return new api::SimulationResult(job->result());
  });
}
FG_OUT void fg_result_free(void* result) { delete static_cast<api::SimulationResult*>(result); }

// numbers: versions, runs, solids, prepared, copied, devices. seconds: preparing, building,
// scoring.
FG_OUT void fg_result_about(void* result, std::uint64_t* numbers, double* seconds, char* device,
                            int room) {
  const api::SimulationResult& r = *static_cast<api::SimulationResult*>(result);
  const std::uint64_t all[6] = {r.versions,         r.runs,
                                r.solids,           r.prepared,
                                r.copied ? 1U : 0U, static_cast<std::uint64_t>(r.devices)};
  std::copy(all, all + 6, numbers);
  const double times[3] = {r.preparing, r.building, r.scoring};
  std::copy(times, times + 3, seconds);
  Text{device, room}.say(r.device);
}
// Six floats (clearance, bound, at_least, the way out), six whole numbers (pose, ball, what, face,
// cut in, unsure) and the node of the face, for each score.
FG_OUT void fg_result_read(void* result, float* floats, std::uint32_t* counts,
                           std::uint64_t* nodes) {
  for (const api::MotionScore& m : static_cast<api::SimulationResult*>(result)->scores) {
    const brick::Score& s = m.score;
    for (const float v : {s.clearance, s.bound, s.at_least, s.gx, s.gy, s.gz}) *floats++ = v;
    for (const std::uint32_t v : {s.pose, s.ball, m.what, m.patch.face(), s.gouging, s.unsure}) {
      *counts++ = v;
    }
    *nodes++ = m.patch.node();
  }
}
// The provenance record of the nearest face, for each score.
FG_OUT void fg_result_patches(void* result, std::uint64_t* patches) {
  for (const api::MotionScore& m : static_cast<api::SimulationResult*>(result)->scores) {
    *patches++ = m.patch.bits;
  }
}
FG_OUT void fg_result_problem(void* result, std::uint32_t version, char* text, int room) {
  const api::SimulationResult& r = *static_cast<api::SimulationResult*>(result);
  Text{text, room}.say(version < r.problems.size() ? r.problems[version] : "");
}
