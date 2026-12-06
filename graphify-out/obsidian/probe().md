---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Community 123"
location: "L194"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_123
---

# probe()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[probe.cpp]] · [apps/fg/probe.cpp:194](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:194)

```cpp
int probe(const std::vector<std::string>& args, std::string& out, std::string& err) {
  const auto usage = [&](const std::string& why) {
    err += "fg probe: " + why + "\n" + kProbeUsage;
    return 1;
  };
  std::string file;
  std::string points_file;
  bool from_file = false;
  bool json = false;
  std::vector<std::string> numbers;
  for (std::size_t i = 1; i < args.size(); ++i) {
    if (args[i] == "--json") {
      json = true;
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

  const auto engine = api::Engine::create();
  const auto load = engine->load_file(file);
  const api::JobState loaded = load->wait();
  if (loaded != api::JobState::Succeeded) {
    err += "fg probe: " +
           (loaded == api::JobState::Failed ? load->failure() : std::string("cancelled")) + "\n";
    return 1;
  }
  const std::shared_ptr<const api::Scene> scene = load->scene();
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

  const auto job = engine->evaluate(scene, points);
  const api::JobState evaluated = job->wait();
  if (evaluated != api::JobState::Succeeded) {
    err += "fg probe: " +
           (evaluated == api::JobState::Failed ? job->failure() : std::string("cancelled")) + "\n";
    return 1;
  }
  const std::span<const eval::Sample> samples = job->samples();
  // The nearest surface point is given for a single point only: it costs a second evaluation.
  std::optional<query::Closest> closest;
  if (!from_file) closest = query::closest_point(*scene->program, points[0]);

  if (json) {
    JsonWriter w;
    w.begin_object();
    w.key("file").text(scene->import.file.name);
    w.key("units").text("mm");
```
*… 15 more lines: [apps/fg/probe.cpp:194-288](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:194)*
<!-- context:end -->

## Connections
- [[dot-has_errors()]] - `calls` [INFERRED]
- [[dot-items()]] - `calls` [INFERRED]
- [[JsonWriter]] - `references` [INFERRED]
- [[number()_1]] - `calls` [EXTRACTED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[read_points()]] - `calls` [EXTRACTED]
- [[run()_2]] - `calls` [INFERRED]
- [[string_8]] - `references` [EXTRACTED]
- [[to_string()_2]] - `calls` [INFERRED]
- [[vector_13]] - `references` [EXTRACTED]
- [[write_json()]] - `calls` [EXTRACTED]
- [[write_text()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_123