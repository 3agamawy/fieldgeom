---
source_file: "apps/fg/fingerprint.cpp"
type: "code"
community: "Community 186"
location: "L71"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_186
---

# fingerprint()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fgfingerprint.cpp]] · [apps/fg/fingerprint.cpp:71](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/fingerprint.cpp:71)

```cpp
int fingerprint(const std::vector<std::string>& args, std::string& out, std::string& err) {
  std::vector<std::string> files;
  bool equation = false;
  bool checking = false;
  for (std::size_t i = 1; i < args.size(); ++i) {
    if (args[i] == "--equation") {
      equation = true;
    } else if (args[i] == "--check") {
      checking = true;
    } else if (!args[i].starts_with("--")) {
      files.push_back(args[i]);
    } else {
      err += "fg fingerprint: unexpected \"" + args[i] + "\"\n" + kUsage;
      return 1;
    }
  }
  if (files.empty()) {
    err += std::string("fg fingerprint: no file given\n") + kUsage;
    return 1;
  }
  const auto engine = api::Engine::create();
  int code = 0;
  for (const std::string& file : files) {
    const auto job = engine->load_file(file);
    const api::JobState state = job->wait();
    std::string why;
    if (state != api::JobState::Succeeded) {
      why = state == api::JobState::Failed ? job->failure() : "cancelled";
    } else if (job->scene()->import.file.format == "fieldgeom shape") {
      why = "a shape file has no fingerprint yet, only a STEP file";
    } else if (job->scene()->solids.empty()) {
      why = "no solid was read";
    }
    if (!why.empty()) {
      err += "fg fingerprint: " + file + ": " + why + "\n";
      code = 1;
      continue;
    }
    out += file + "\n";
    for (const api::SceneSolid& s : job->scene()->solids) {
      const io::Part& part = job->scene()->import.parts[s.part];
      const brep::Fingerprint print = brep::fingerprint(part.model, s.solid);
      out += "  " + print.code + "  " + (part.name.empty() ? "(no name)" : part.name);
      if (part.model.solids.size() > 1) out += ", solid " + std::to_string(s.solid + 1);
      if (!print.complete) {
        out += "  INCOMPLETE: " + print.missing;
        code = code == 0 ? 2 : code;
      }
      if (checking) {
        double worst = 0.0;
        const std::string bad = check(part.model, s.solid, *s.set, print, worst);
        if (!bad.empty()) {
          out += "  FAILED: " + bad;
        } else if (print.complete) {
          out += "  checked, " + short_number(worst) + " mm";
        } else {
          out += "  moves checked, the equation not";
        }
        code = bad.empty() ? code : 1;
      }
      out += "\n";
      if (equation) out += "\n" + print.equation + "\n";
    }
  }
  return code;
}
```
<!-- context:end -->

## Connections
- [[check()_1]] - `calls` [EXTRACTED]
- [[fgfingerprint.cpp]] - `contains` [EXTRACTED]
- [[fingerprint()]] - `calls` [EXTRACTED]
- [[run()_1]] - `calls` [INFERRED]
- [[short_number()]] - `calls` [EXTRACTED]
- [[string_30]] - `references` [EXTRACTED]
- [[vector_38]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_186