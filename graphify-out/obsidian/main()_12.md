---
source_file: "bench/face_work.cpp"
type: "code"
community: "Community 57"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# main()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_work.cpp]] · [bench/face_work.cpp:59](vscode://file/C:/Users/3agamawy/fieldgeom/bench/face_work.cpp:59)

```cpp
int main(int argc, char** argv) {
  unsigned threads = 4;
  std::vector<std::string> files;
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    if (arg == "--threads" && i + 1 < argc) {
      threads = static_cast<unsigned>(std::max(1, std::atoi(argv[++i])));
    } else {
      files.push_back(arg);
    }
  }
  fg::api::EngineConfig config;
  config.threads = threads;
  const auto engine = fg::api::Engine::create(config);
  for (std::size_t f = 0; f < files.size(); ++f) {
    const auto load = engine->load_file(files[f]);
    if (load->wait() != fg::api::JobState::Succeeded || load->scene()->program == nullptr) {
      std::printf("file %zu: not loaded\n", f + 1);
      continue;
    }
    const auto scene = load->scene();
    const auto reference = fg::eval::make_reference_evaluator(scene->program, threads);
    const Watch watch(*reference);
    const Clock::time_point start = Clock::now();
    const fg::mesh::Surface surface =
        fg::mesh::extract(*scene->program, watch, {}, fg::null_job_context());
    const double drawing = since(start);

    std::map<Key, std::uint64_t> triangles;
    for (std::size_t t = 0; t < surface.triangles.size(); t += 3) {
      ++triangles[key(surface.patches[surface.patch[surface.triangles[t]]])];
    }
    struct Class {
      std::set<Key> faces;
      std::uint64_t triangles = 0;
      std::vector<fg::Vec3> points;
    };
    std::map<std::string, Class> classes;
    const auto name = [&](const fg::eval::PatchId& p) -> std::string {
      const fg::api::PatchInfo i = fg::api::describe(*scene, p);
      if (!i.known || !i.has_face) return "no face named";
      const auto& model = scene->import.parts[i.part].model;
      const std::string kind = to_string(model.surfaces[model.faces[i.face].surface].kind);
      const bool round =
          kind == "cylinder" || kind == "cone" || kind == "sphere" || kind == "torus";
      return std::string(kind == "plane" ? "flat"
                         : round         ? "round"
                                         : "freeform") +
             (triangles.contains(key(p)) ? ", shown" : ", NOT shown");
    };
    std::map<Key, std::string> names;
    for (std::size_t i = 0; i < watch.points.size(); ++i) {
      const auto [at, fresh] = names.try_emplace(key(watch.patches[i]));
      if (fresh) at->second = name(watch.patches[i]);
      Class& c = classes[at->second];
      c.points.push_back(watch.points[i]);
      c.faces.insert(at->first);
    }
    for (const auto& [k, n] : triangles) {
      if (names.contains(k)) classes[names[k]].triangles += n;
    }
    std::printf(
        "file %zu: drawing %.2f s on %u threads, %zu points asked in %.2f s, %zu triangles\n",
        f + 1, drawing, threads, watch.points.size(), watch.seconds, surface.triangles.size() / 3);
    std::mt19937_64 rng(7);
    for (auto& [n, c] : classes) {
      std::shuffle(c.points.begin(), c.points.end(), rng);
      const std::size_t some = std::min<std::size_t>(c.points.size(), 4000);
      std::vector<fg::eval::Sample> out(some);
      const Clock::time_point at = Clock::now();
      reference->eval(std::span(c.points).first(some), watch.last, out);
      const double each = since(at) / static_cast<double>(some);
      std::printf(
          "  %-22s %5zu faces  %9zu points (%5.1f%%)  about %7.2f s  %8llu triangles\n", n.c_str(),
          c.faces.size(), c.points.size(),
          100.0 * static_cast<double>(c.points.size()) / static_cast<double>(watch.points.size()),
          each * static_cast<double>(c.points.size()),
          static_cast<unsigned long long>(c.triangles));
    }
    std::fflush(stdout);
```
*… 3 more lines: [bench/face_work.cpp:59-141](vscode://file/C:/Users/3agamawy/fieldgeom/bench/face_work.cpp:59)*
<!-- context:end -->

## Connections
- [[dot-eval()_7]] - `calls` [EXTRACTED]
- [[face_work.cpp]] - `contains` [EXTRACTED]
- [[key()_1]] - `calls` [EXTRACTED]
- [[since()_6]] - `calls` [EXTRACTED]
- [[to_string()_4]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_57