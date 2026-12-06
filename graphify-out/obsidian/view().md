---
source_file: "apps/fg/cli.cpp"
type: "code"
community: "Step 1 Commands and Report"
location: "L122"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Step_1_Commands_and_Report
---

# view()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli.cpp]] · [apps/fg/cli.cpp:122](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/cli.cpp:122)

```cpp
int view(const std::vector<std::string>& args, std::string& out, std::string& err) {
  std::vector<std::string> files;
  std::string dir = "out/view";
  unsigned per_axis = 5;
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
    const io::ModelExtent extent = io::measure(r);
    Slices slices = plan_slices(*scene, per_axis, 81);
    std::string why;
    if (!evaluate_slices(*engine, scene, slices, why)) {
      slices.list.clear();
      slices.note = "the slices could not be evaluated: " + why;
    }
    ViewStats stats;
    const std::string page = view_page(r, extent, stats, view_slices_json(*scene, slices));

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
```
*… 67 more lines: [apps/fg/cli.cpp:122-268](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/cli.cpp:122)*
<!-- context:end -->

## Connections
- [[dot-total()]] - `calls` [INFERRED]
- [[P1.13 fg view, a 3D edge outline beside the inspect report]] - `implements` [INFERRED]
- [[Step 1 done fg inspect, fg view and the engine API]] - `references` [EXTRACTED]
- [[The view (fg view) one self-contained offline HTML page per model under outview]] - `implements` [INFERRED]
- [[What exists after P1 the reader, fg inspect, fg view, the engine facade]] - `references` [INFERRED]
- [[cli.cpp]] - `contains` [EXTRACTED]
- [[evaluate_slices()]] - `calls` [INFERRED]
- [[index_page()]] - `calls` [EXTRACTED]
- [[plan_slices()]] - `calls` [INFERRED]
- [[run()_2]] - `calls` [EXTRACTED]
- [[string_32]] - `references` [EXTRACTED]
- [[vector_40]] - `references` [EXTRACTED]
- [[view_page()]] - `calls` [INFERRED]
- [[view_slices_json()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Step_1_Commands_and_Report