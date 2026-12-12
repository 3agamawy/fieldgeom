---
source_file: "apps/fg/fingerprint.cpp"
type: "code"
community: "Community 186"
location: "L144"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_186
---

# fingerprint()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fgfingerprint.cpp]] · [apps/fg/fingerprint.cpp:144](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/fingerprint.cpp:144)

```cpp
int fingerprint(const std::vector<std::string>& args, std::string& out, std::string& err) {
  std::vector<std::string> files;
  std::vector<std::string> sets;
  bool equation = false;
  bool checking = false;
  for (std::size_t i = 1; i < args.size(); ++i) {
    if (args[i] == "--equation") {
      equation = true;
    } else if (args[i] == "--check") {
      checking = true;
    } else if (args[i] == "--set" && i + 1 < args.size()) {
      sets.push_back(args[++i]);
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
    const Model model = load_model(*engine, file, sets, "fg fingerprint", err);
    if (model.scene == nullptr) {
      code = 1;
      continue;
    }
    const bool is_shape = model.scene->import.file.format == "fieldgeom shape";
    std::string why;
    if (is_shape && model.scene->program == nullptr) {
      why = "the shape has no field";
      for (const Diagnostic& d : model.scene->diagnostics.items()) {
        if (d.severity == Severity::Error) why = d.code + ": " + d.message;
      }
    } else if (!is_shape && model.scene->solids.empty()) {
      why = "no solid was read";
    }
    if (!why.empty()) {
      err += "fg fingerprint: " + file + ": " + why + "\n";
      code = 1;
      continue;
    }
    out += file + "\n";
    const int got = fingerprint_lines(*model.scene, equation, checking, out);
    code = got == 1 || code == 0 ? got : code;
  }
  return code;
}
```
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[check()_1]] - `calls` [EXTRACTED]
- [[fgfingerprint.cpp]] - `contains` [EXTRACTED]
- [[fingerprint_lines()]] - `calls` [EXTRACTED]
- [[load_model()]] - `calls` [INFERRED]
- [[run()_4]] - `calls` [INFERRED]
- [[shape()]] - `calls` [EXTRACTED]
- [[string_45]] - `references` [EXTRACTED]
- [[vector_46]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_186