---
source_file: "apps/fg/checks.cpp"
type: "code"
community: "Community 405"
location: "L234"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_405
---

# mesh()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fgchecks.cpp]] · [apps/fg/checks.cpp:234](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/checks.cpp:234)

```cpp
int mesh(const std::vector<std::string>& args, std::string& out, std::string& err) {
  const auto usage = [&](const std::string& why) {
    err += "fg mesh: " + why + "\n" + kMeshUsage;
    return 1;
  };
  std::string file;
  std::string to;
  std::vector<std::string> sets;
  bool json = false;
  mesh::ExportOptions options;
  for (std::size_t i = 1; i < args.size(); ++i) {
    if (args[i] == "--json") {
      json = true;
    } else if (args[i] == "--set") {
      if (i + 1 == args.size()) return usage("--set takes name=value");
      sets.push_back(args[++i]);
    } else if (args[i] == "--out") {
      if (i + 1 == args.size()) return usage("--out takes a file");
      to = args[++i];
    } else if (args[i] == "--cell") {
      if (i + 1 == args.size() || !number(args[i + 1], options.cell) || !(options.cell > 0.0)) {
        return usage("--cell takes a length in mm");
      }
      ++i;
    } else if (file.empty() && !args[i].starts_with("--")) {
      file = args[i];
    } else {
      return usage("unexpected \"" + args[i] + "\"");
    }
  }
  if (file.empty()) return usage("no file given");
  if (to.empty()) return usage("no --out given");

  const auto engine = api::Engine::create();
  const std::shared_ptr<const api::Scene> scene =
      load_model(*engine, file, sets, "fg mesh", err).scene;
  if (scene == nullptr) return 1;
  if (scene->program == nullptr) {
    err += "fg mesh: \"" + file + "\" has no field: there is no surface\n";
    return 1;
  }
  const std::unique_ptr<eval::Evaluator> evaluator =
      eval::make_reference_evaluator(scene->program, 1);
  const mesh::ExportMesh made =
      mesh::export_mesh(*scene->program, *evaluator, options, null_job_context());
  if (made.triangles.empty()) {
    err +=
        "fg mesh: no mesh: " + (made.note.empty() ? std::string("no surface") : made.note) + "\n";
    return 1;
  }
  const auto write = [&](const std::string& path, const std::string& bytes) {
    std::ofstream file_out(path, std::ios::binary);
    file_out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
    if (file_out) return true;
    err += "fg mesh: \"" + path + "\" could not be written\n";
    return false;
  };
  if (!write(to, mesh::stl_bytes(made)) || !write(to + ".records", mesh::records_text(made))) {
    return 1;
  }
  const std::uint64_t open = mesh::open_sides(made);
  if (json) {
    JsonWriter w;
    w.begin_object();
    w.key("file").text(to);
    w.key("records").text(to + ".records");
    w.key("cell").number(made.cell);
    w.key("points").count(made.points.size());
    w.key("triangles").count(made.triangles.size() / 3);
    w.key("on_faces").count(made.on_faces);
    w.key("on_edges").count(made.on_edges);
    w.key("on_corners").count(made.on_corners);
    w.key("not_refined").count(made.not_refined);
    w.key("thin").count(made.thin);
    w.key("uncertain").count(made.uncertain);
    w.key("open_sides").count(open);
    w.end_object();
    out += w.take();
  } else {
    out += to + ": " + std::to_string(made.triangles.size() / 3) + " triangles, " +
```
*… 8 more lines: [apps/fg/checks.cpp:234-321](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/checks.cpp:234)*
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [INFERRED]
- [[fgchecks.cpp]] - `contains` [EXTRACTED]
- [[load_model()]] - `calls` [INFERRED]
- [[null_job_context()]] - `calls` [INFERRED]
- [[number()_8]] - `calls` [EXTRACTED]
- [[run()_4]] - `calls` [INFERRED]
- [[string_107]] - `references` [EXTRACTED]
- [[text_of()_4]] - `calls` [EXTRACTED]
- [[vector_120]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_405