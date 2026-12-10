---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Community 130"
location: "L227"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_130
---

# probe()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[probe.cpp]] · [apps/fg/probe.cpp:227](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:227)

```cpp
int probe(const std::vector<std::string>& args, std::string& out, std::string& err) {
  const auto usage = [&](const std::string& why) {
    err += "fg probe: " + why + "\n" + kProbeUsage + kSetUsage + kOverlapUsage;
    return 1;
  };
  std::string file;
  std::string points_file;
  bool from_file = false;
  bool json = false;
  bool gpu = false;
  brep::OverlapCheck overlap = brep::OverlapCheck::All;
  std::vector<std::string> numbers;
  std::vector<std::string> sets;
  for (std::size_t i = 1; i < args.size(); ++i) {
    if (args[i] == "--json") {
      json = true;
    } else if (args[i] == "--gpu") {
      gpu = true;
    } else if (args[i] == "--overlap-check") {
      if (i + 1 == args.size() || !overlap_check(args[i + 1], overlap)) {
        return usage("--overlap-check takes all or freeform");
      }
      ++i;
    } else if (args[i] == "--set") {
      if (i + 1 == args.size()) return usage("--set takes name=value");
      sets.push_back(args[++i]);
    } else if (args[i] == "--points") {
      if (from_file || i + 1 == args.size()) return usage("--points needs one file");
      from_file = true;
      points_file = args[++i];
    } else if (file.empty()) {
      file = args[i];
    } else {
      numbers.push_back(args[i]);
    }
  }
  if (file.empty()) return usage("no file given");
  std::vector<Vec3> points;
  if (from_file) {
    if (!numbers.empty()) return usage("give a point or a points file, not both");
    std::string why;
    if (!read_points(points_file, points, why)) {
      err += "fg probe: " + why + "\n";
      return 1;
    }
  } else {
    double v[3] = {};
    if (numbers.size() != 3) return usage("a point is three numbers: x y z");
    for (std::size_t k = 0; k < 3; ++k) {
      if (!number(numbers[k], v[k])) return usage("\"" + numbers[k] + "\" is not a number");
    }
    points.push_back({v[0], v[1], v[2]});
  }

  // Many points are split over the processors. No result depends on it.
  api::EngineConfig config;
  config.threads = from_file ? std::max(1U, std::thread::hardware_concurrency()) : 1U;
  config.gpu = gpu;
  config.overlap_check = overlap;
  const auto engine = api::Engine::create(config);
  const std::shared_ptr<const api::Scene> scene =
      load_model(*engine, file, sets, "fg probe", err).scene;
  if (scene == nullptr) return 1;
  // What the field cannot answer, said once, before the answers.
  for (const Diagnostic& d : scene->diagnostics.items()) {
    if (d.severity != Severity::Info) {
      err += std::string("fg probe: ") + to_string(d.severity) + " " + d.code + ": " + d.message +
             (d.effect.empty() ? "" : " (" + d.effect + ")") + "\n";
    }
  }
  const bool errors = scene->import.diagnostics.has_errors() || scene->diagnostics.has_errors();
  if (scene->program == nullptr) {
    err += "fg probe: \"" + file + "\" has no field: there is nothing to evaluate\n";
    return 2;
  }

  eval::EvalOptions options;
  options.within_mm = gpu ? kGpuWithin : 0.0;
  const auto job = engine->evaluate(scene, points, options);
  const api::JobState evaluated = job->wait();
```
*… 40 more lines: [apps/fg/probe.cpp:227-346](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:227)*
<!-- context:end -->

## Connections
- [[dot-field()_1]] - `calls` [INFERRED]
- [[dot-has_errors()]] - `calls` [INFERRED]
- [[dot-items()]] - `calls` [INFERRED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Scene]] - `references` [INFERRED]
- [[load_model()]] - `calls` [INFERRED]
- [[number()_2]] - `calls` [EXTRACTED]
- [[overlap_check()]] - `calls` [INFERRED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[read_points()]] - `calls` [EXTRACTED]
- [[run()_5]] - `calls` [INFERRED]
- [[sample_json()]] - `calls` [EXTRACTED]
- [[string_11]] - `references` [EXTRACTED]
- [[to_string()_1]] - `calls` [INFERRED]
- [[vector_15]] - `references` [EXTRACTED]
- [[write_text()]] - `calls` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_130