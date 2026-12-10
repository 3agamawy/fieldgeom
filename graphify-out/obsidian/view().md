---
source_file: "apps/fg/cli.cpp"
type: "code"
community: "Community 280"
location: "L145"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_280
---

# view()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli.cpp]] · [apps/fg/cli.cpp:145](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/cli.cpp:145)

```cpp
int view(const std::vector<std::string>& args, std::string& out, std::string& err) {
  std::vector<std::string> files;
  std::string dir = "out/view";
  unsigned per_axis = 5;
  bool with_surface = false;
  bool gpu = true;
  brep::OverlapCheck overlap = brep::OverlapCheck::All;
  for (std::size_t i = 1; i < args.size(); ++i) {
    if (args[i] == "--out" && i + 1 < args.size()) {
      dir = args[++i];
    } else if (args[i] == "--slices" && i + 1 < args.size()) {
      const std::string& n = args[++i];
      const auto read = std::from_chars(n.data(), n.data() + n.size(), per_axis);
      if (read.ec != std::errc() || read.ptr != n.data() + n.size() || per_axis > 25) {
        err += "fg view: --slices takes a number from 0 to 25, not \"" + n + "\"\n" + kUsage;
        return 1;
      }
    } else if (args[i] == "--surface") {
      with_surface = true;
    } else if (args[i] == "--no-gpu") {
      gpu = false;
    } else if (args[i] == "--overlap-check") {
      if (i + 1 == args.size() || !overlap_check(args[i + 1], overlap)) {
        err += std::string("fg view: --overlap-check takes all or freeform\n") + kUsage;
        return 1;
      }
      ++i;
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

  // The slices are many points: they are split over the processors. No result depends on it.
  api::EngineConfig config;
  config.threads = std::max(1U, std::thread::hardware_concurrency());
  config.gpu = gpu;
  config.overlap_check = overlap;
  const auto engine = api::Engine::create(config);
  std::vector<Viewed> rows;
  std::set<std::string> used_names;
  int code = 0;
  for (const std::string& file : files) {
    Viewed v;
    v.file = file;
    const auto job = engine->load_file(file);
    const api::JobState state = job->wait();
    if (state != api::JobState::Succeeded) {
      v.status = "failed";
      v.note = state == api::JobState::Failed ? job->failure() : "cancelled";
      out += file + ": failed: " + v.note + "\n";
      rows.push_back(v);
      code = 1;
      continue;
    }
    const std::shared_ptr<const api::Scene> scene = job->scene();
    const io::ImportResult& r = scene->import;
    // A shape file is the graph itself: nothing is imported, so there is no edge to draw and
    // no solid to count. What it has is its field, and one that cannot be read has nothing.
    const bool shape = r.file.format == "fieldgeom shape";
    if (shape && scene->program == nullptr) {
      v.status = "failed";
      for (const Diagnostic& d : scene->diagnostics.items()) {
        if (d.severity != Severity::Error) continue;
        v.note = d.code + ": " + d.message;
        break;
      }
      if (v.note.empty()) v.note = "the shape has no field";
```
*… 125 more lines: [apps/fg/cli.cpp:145-349](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/cli.cpp:145)*
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[dot-total()]] - `calls` [INFERRED]
- [[H10 fg view shows a shape file as slices only]] - `rationale_for` [INFERRED]
- [[P1.13 fg view, a 3D edge outline beside the inspect report]] - `implements` [INFERRED]
- [[Step 1 done fg inspect, fg view and the engine API]] - `references` [EXTRACTED]
- [[SurfaceJob]] - `references` [INFERRED]
- [[The view (fg view) one self-contained offline HTML page per model under outview]] - `implements` [INFERRED]
- [[What exists after P1 the reader, fg inspect, fg view, the engine facade]] - `references` [INFERRED]
- [[cli.cpp]] - `contains` [EXTRACTED]
- [[evaluate_slices()]] - `calls` [INFERRED]
- [[index_page()]] - `calls` [EXTRACTED]
- [[overlap_check()]] - `calls` [INFERRED]
- [[plan_slices()]] - `calls` [INFERRED]
- [[run()_5]] - `calls` [EXTRACTED]
- [[string_68]] - `references` [EXTRACTED]
- [[vector_71]] - `references` [EXTRACTED]
- [[view_page()]] - `calls` [INFERRED]
- [[view_slices_json()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_280