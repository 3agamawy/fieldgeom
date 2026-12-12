---
source_file: "bench/face_work.cpp"
type: "code"
community: "Community 92"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_92
---

# face_work.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [bench/face_work.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/bench/face_work.cpp) · 141 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-10 · `7d8a50b7c` · bench: fg_face_work counts the work of a drawing by kind of face; open question A11

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Where the work of a drawing goes: how many points it asks near flat, round and freeform faces,
// and near faces that the drawn solid does not show at all (they lie against another part, or
// inside one). On the processor. Files are numbered, never named.
//
//   fg_face_work [--threads n] <file> ...
```

> [!abstract]- Full source (141 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Where the work of a drawing goes: how many points it asks near flat, round and freeform faces,
> // and near faces that the drawn solid does not show at all (they lie against another part, or
> // inside one). On the processor. Files are numbered, never named.
> //
> //   fg_face_work [--threads n] <file> ...
> #include <algorithm>
> #include <chrono>
> #include <cstdint>
> #include <cstdio>
> #include <cstdlib>
> #include <map>
> #include <mutex>
> #include <random>
> #include <set>
> #include <span>
> #include <string>
> #include <tuple>
> #include <vector>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/mesh/surface.h"
>
> namespace {
>
> using Clock = std::chrono::steady_clock;
> using Key = std::tuple<std::uint64_t, std::uint32_t, std::uint32_t>;
>
> double since(Clock::time_point from) {
>   return std::chrono::duration<double>(Clock::now() - from).count();
> }
> Key key(const fg::eval::PatchId& p) { return {p.node(), p.face(), p.instance()}; }
>
> struct Watch final : fg::eval::Evaluator {
>   const fg::eval::Evaluator& within;
>   mutable std::vector<fg::Vec3> points;
>   mutable std::vector<fg::eval::PatchId> patches;
>   mutable fg::eval::EvalOptions last;
>   mutable double seconds = 0.0;
>   explicit Watch(const fg::eval::Evaluator& e) : within(e) {}
>   void eval(std::span<const fg::Vec3> p, const fg::eval::EvalOptions& options,
>             std::span<fg::eval::Sample> out) const override {
>     const Clock::time_point start = Clock::now();
>     within.eval(p, options, out);
>     seconds += since(start);
>     last = options;
>     points.insert(points.end(), p.begin(), p.end());
>     for (const fg::eval::Sample& s : out) patches.push_back(s.patch);
>   }
>   void range(std::span<const fg::Box3> boxes, std::span<fg::eval::Range> out) const override {
>     within.range(boxes, out);
>   }
>   std::size_t batch() const override { return within.batch(); }
> };
>
> }  // namespace
>
> int main(int argc, char** argv) {
>   unsigned threads = 4;
>   std::vector<std::string> files;
>   for (int i = 1; i < argc; ++i) {
>     const std::string arg = argv[i];
>     if (arg == "--threads" && i + 1 < argc) {
>       threads = static_cast<unsigned>(std::max(1, std::atoi(argv[++i])));
>     } else {
>       files.push_back(arg);
>     }
>   }
>   fg::api::EngineConfig config;
>   config.threads = threads;
>   const auto engine = fg::api::Engine::create(config);
>   for (std::size_t f = 0; f < files.size(); ++f) {
>     const auto load = engine->load_file(files[f]);
>     if (load->wait() != fg::api::JobState::Succeeded || load->scene()->program == nullptr) {
>       std::printf("file %zu: not loaded\n", f + 1);
>       continue;
>     }
>     const auto scene = load->scene();
>     const auto reference = fg::eval::make_reference_evaluator(scene->program, threads);
>     const Watch watch(*reference);
>     const Clock::time_point start = Clock::now();
>     const fg::mesh::Surface surface =
>         fg::mesh::extract(*scene->program, watch, {}, fg::null_job_context());
>     const double drawing = since(start);
>
>     std::map<Key, std::uint64_t> triangles;
>     for (std::size_t t = 0; t < surface.triangles.size(); t += 3) {
>       ++triangles[key(surface.patches[surface.patch[surface.triangles[t]]])];
>     }
>     struct Class {
>       std::set<Key> faces;
>       std::uint64_t triangles = 0;
>       std::vector<fg::Vec3> points;
>     };
>     std::map<std::string, Class> classes;
>     const auto name = [&](const fg::eval::PatchId& p) -> std::string {
>       const fg::api::PatchInfo i = fg::api::describe(*scene, p);
>       if (!i.known || !i.has_face) return "no face named";
>       const auto& model = scene->import.parts[i.part].model;
>       const std::string kind = to_string(model.surfaces[model.faces[i.face].surface].kind);
>       const bool round =
>           kind == "cylinder" || kind == "cone" || kind == "sphere" || kind == "torus";
>       return std::string(kind == "plane" ? "flat"
>                          : round         ? "round"
>                                          : "freeform") +
>              (triangles.contains(key(p)) ? ", shown" : ", NOT shown");
>     };
>     std::map<Key, std::string> names;
>     for (std::size_t i = 0; i < watch.points.size(); ++i) {
>       const auto [at, fresh] = names.try_emplace(key(watch.patches[i]));
>       if (fresh) at->second = name(watch.patches[i]);
>       Class& c = classes[at->second];
>       c.points.push_back(watch.points[i]);
>       c.faces.insert(at->first);
>     }
>     for (const auto& [k, n] : triangles) {
>       if (names.contains(k)) classes[names[k]].triangles += n;
>     }
>     std::printf(
>         "file %zu: drawing %.2f s on %u threads, %zu points asked in %.2f s, %zu triangles\n",
>         f + 1, drawing, threads, watch.points.size(), watch.seconds, surface.triangles.size() / 3);
>     std::mt19937_64 rng(7);
>     for (auto& [n, c] : classes) {
>       std::shuffle(c.points.begin(), c.points.end(), rng);
>       const std::size_t some = std::min<std::size_t>(c.points.size(), 4000);
>       std::vector<fg::eval::Sample> out(some);
>       const Clock::time_point at = Clock::now();
>       reference->eval(std::span(c.points).first(some), watch.last, out);
>       const double each = since(at) / static_cast<double>(some);
>       std::printf(
>           "  %-22s %5zu faces  %9zu points (%5.1f%%)  about %7.2f s  %8llu triangles\n", n.c_str(),
>           c.faces.size(), c.points.size(),
>           100.0 * static_cast<double>(c.points.size()) / static_cast<double>(watch.points.size()),
>           each * static_cast<double>(c.points.size()),
>           static_cast<unsigned long long>(c.triangles));
>     }
>     std::fflush(stdout);
>   }
>   return 0;
> }
> ```
<!-- context:end -->

## Connections
- [[Clock_10]] - `contains` [EXTRACTED]
- [[Key_4]] - `contains` [EXTRACTED]
- [[Watch]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[key()_1]] - `contains` [EXTRACTED]
- [[main()_12]] - `contains` [EXTRACTED]
- [[map_20]] - `imports` [EXTRACTED]
- [[mutex_17]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[set_12]] - `imports` [EXTRACTED]
- [[since()_6]] - `contains` [EXTRACTED]
- [[span_45]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[surface.h]] - `imports` [EXTRACTED]
- [[tuple_2]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_92