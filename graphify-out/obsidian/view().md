---
source_file: "apps/fg/cli.cpp"
type: "code"
community: "Step 1 Commands and Report"
location: "L114"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Step_1_Commands_and_Report
---

# view()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli.cpp]] · [apps/fg/cli.cpp:114](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/cli.cpp:114)

```cpp
int view(const std::vector<std::string>& args, std::string& out, std::string& err) {
  std::vector<std::string> files;
  std::string dir = "out/view";
  for (std::size_t i = 1; i < args.size(); ++i) {
    if (args[i] == "--out" && i + 1 < args.size()) {
      dir = args[++i];
    } else if (!args[i].starts_with("--")) {
      files.push_back(args[i]);
    } else {
      err += "fg view: unexpected \"" + args[i] + "\"\n" + kUsage;
      return 1;
    }
  }
  if (files.empty()) {
    err += std::string("fg view: no file given\n") + kUsage;
    return 1;
  }
  std::error_code ec;
  std::filesystem::create_directories(dir, ec);
  if (ec) {
    err += "fg view: cannot create the folder \"" + dir + "\": " + ec.message() + "\n";
    return 1;
  }

  const auto engine = api::Engine::create();
  std::vector<Viewed> rows;
  std::set<std::string> used_names;
  int code = 0;
  for (const std::string& file : files) {
    Viewed v;
    v.file = file;
    const auto job = engine->import_file(file);
    const api::JobState state = job->wait();
    if (state != api::JobState::Succeeded) {
      v.status = "failed";
      v.note = state == api::JobState::Failed ? job->failure() : "cancelled";
      out += file + ": failed: " + v.note + "\n";
      rows.push_back(v);
      code = 1;
      continue;
    }
    const io::ImportResult& r = job->result();
    const io::ModelExtent extent = io::measure(r);
    ViewStats stats;
    const std::string page = view_page(r, extent, stats);

    // The page is named after the file. Two files of one name get a number.
    const std::string base = std::filesystem::path(file).filename().string();
    std::string name = base + ".html";
    for (int n = 2; !used_names.insert(name).second; ++n) {
      name = base + "-" + std::to_string(n) + ".html";
    }
    const std::filesystem::path target = std::filesystem::path(dir) / name;
    std::ofstream stream(target, std::ios::binary);
    stream.write(page.data(), static_cast<std::streamsize>(page.size()));
    stream.close();
    if (!stream) {
      v.status = "failed";
      v.note = "cannot write \"" + target.generic_string() + "\"";
      out += file + ": failed: " + v.note + "\n";
      rows.push_back(v);
      code = 1;
      continue;
    }

    v.page = name;
    v.parts = r.parts.size();
    v.edges = stats.edges;
    v.not_drawn = stats.edges_not_drawn;
    v.errors = r.diagnostics.total(Severity::Error);
    v.warnings = r.diagnostics.total(Severity::Warning);
    for (const io::Part& part : r.parts) {
      v.solids += part.model.solids.size();
      v.faces += part.model.faces.size();
      for (const brep::Face& f : part.model.faces) {
        v.faces_not_exact += brep::is_exact(part.model, f) ? 0 : 1;
      }
      for (const brep::Edge& e : part.model.edges) {
        const bool spline = e.curve < part.model.curves.size() &&
                            part.model.curves[e.curve].kind == brep::CurveKind::BSpline;
```
*… 47 more lines: [apps/fg/cli.cpp:114-240](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/cli.cpp:114)*
<!-- context:end -->

## Connections
- [[dot-total()]] - `calls` [INFERRED]
- [[P1.13 fg view, a 3D edge outline beside the inspect report]] - `implements` [INFERRED]
- [[Step 1 done fg inspect, fg view and the engine API]] - `references` [EXTRACTED]
- [[The view (fg view) one self-contained offline HTML page per model under outview]] - `implements` [INFERRED]
- [[What exists after P1 the reader, fg inspect, fg view, the engine facade]] - `references` [INFERRED]
- [[cli.cpp]] - `contains` [EXTRACTED]
- [[index_page()]] - `calls` [EXTRACTED]
- [[run()_2]] - `calls` [EXTRACTED]
- [[string_30]] - `references` [EXTRACTED]
- [[vector_33]] - `references` [EXTRACTED]
- [[view_page()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Step_1_Commands_and_Report