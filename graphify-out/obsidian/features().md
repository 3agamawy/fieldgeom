---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Community 53"
location: "L346"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_53
---

# features()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:346](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:346)

```cpp
int features(const std::vector<std::string>& args, std::string& out, std::string& err) {
  const auto usage = [&](const std::string& why) {
    err += "fg features: " + why + "\n" + kFeaturesUsage + kSetUsage;
    return 1;
  };
  std::string file;
  std::vector<std::string> sets;
  bool json = false;
  for (std::size_t i = 1; i < args.size(); ++i) {
    if (args[i] == "--json") {
      json = true;
    } else if (args[i] == "--set") {
      if (i + 1 == args.size()) return usage("--set takes name=value");
      sets.push_back(args[++i]);
    } else if (file.empty() && !args[i].starts_with("--")) {
      file = args[i];
    } else {
      return usage("unexpected \"" + args[i] + "\"");
    }
  }
  if (file.empty()) return usage("no file given");

  const auto engine = api::Engine::create();
  const Model model = load_model(*engine, file, sets, "fg features", err);
  if (model.scene == nullptr) return 1;
  const api::Scene& scene = *model.scene;
  for (const Diagnostic& d : scene.diagnostics.items()) {
    if (d.severity != Severity::Info) {
      err += std::string("fg features: ") + to_string(d.severity) + " " + d.code + ": " +
             d.message + (d.effect.empty() ? "" : " (" + d.effect + ")") + "\n";
    }
  }

  const graph::Shape shape{scene.graph, scene.root, scene.features};
  const Report report = report_of(model.scene, shape, model.edits, nullptr);
  if (json) {
    write_json(report, out);
  } else {
    write_text(report, out);
  }
  bool wrong = scene.import.diagnostics.has_errors() || scene.diagnostics.has_errors();
  for (const feature::Status& s : report.states) {
    wrong = wrong || s.state == feature::State::Changed || s.state == feature::State::Broken ||
            s.state == feature::State::Missing;
  }
  return wrong ? 2 : 0;
}
```
<!-- context:end -->

## Connections
- [[dot-has_errors()]] - `calls` [INFERRED]
- [[dot-items()]] - `calls` [INFERRED]
- [[features.cpp]] - `contains` [EXTRACTED]
- [[load_model()]] - `calls` [INFERRED]
- [[report_of()]] - `calls` [EXTRACTED]
- [[run()_4]] - `calls` [INFERRED]
- [[string_119]] - `references` [EXTRACTED]
- [[vector_133]] - `references` [EXTRACTED]
- [[write_json()_3]] - `calls` [EXTRACTED]
- [[write_text()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_53