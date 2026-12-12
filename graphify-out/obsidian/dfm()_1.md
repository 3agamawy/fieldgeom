---
source_file: "apps/fg/checks.cpp"
type: "code"
community: "Community 405"
location: "L138"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_405
---

# dfm()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fgchecks.cpp]] · [apps/fg/checks.cpp:138](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/checks.cpp:138)

```cpp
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
```
*… 15 more lines: [apps/fg/checks.cpp:138-232](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/checks.cpp:138)*
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [INFERRED]
- [[dfm()_1]] - `calls` [EXTRACTED]
- [[fgchecks.cpp]] - `contains` [EXTRACTED]
- [[found()]] - `calls` [EXTRACTED]
- [[load_model()]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]
- [[number()_8]] - `calls` [EXTRACTED]
- [[run()_4]] - `calls` [INFERRED]
- [[string_111]] - `references` [EXTRACTED]
- [[vector_131]] - `references` [EXTRACTED]
- [[write_text()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_405