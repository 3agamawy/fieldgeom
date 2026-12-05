---
source_file: "apps/fg/cli.cpp"
type: "code"
community: "Step 1 Commands and Report"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Step_1_Commands_and_Report
---

# inspect()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli.cpp]] · [apps/fg/cli.cpp:41](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/cli.cpp:41)

```cpp
int inspect(const std::vector<std::string>& args, std::string& out, std::string& err) {
  std::string path;
  bool json = false;
  for (std::size_t i = 1; i < args.size(); ++i) {
    if (args[i] == "--json") {
      json = true;
    } else if (path.empty() && !args[i].starts_with("--")) {
      path = args[i];
    } else {
      err += "fg inspect: unexpected \"" + args[i] + "\"\n" + kUsage;
      return 1;
    }
  }
  if (path.empty()) {
    err += std::string("fg inspect: no file given\n") + kUsage;
    return 1;
  }
  const auto engine = api::Engine::create();
  const auto job = engine->import_file(path);
  const api::JobState state = job->wait();
  if (state != api::JobState::Succeeded) {
    err += "fg inspect: " +
           (state == api::JobState::Failed ? job->failure() : std::string("cancelled")) + "\n";
    return 1;
  }
  const io::ImportResult& r = job->result();
  const io::ModelExtent extent = io::measure(r);
  out += json ? io::report_json(r, extent) : io::report_text(r, extent);
  return r.diagnostics.has_errors() ? 2 : 0;
}
```
<!-- context:end -->

## Connections
- [[dot-has_errors()]] - `calls` [INFERRED]
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - `implements` [INFERRED]
- [[Step 1 done fg inspect, fg view and the engine API]] - `references` [EXTRACTED]
- [[Step 1 finish P1, with the edge view (fg inspect and fg view)]] - `implements` [INFERRED]
- [[The inspection tool fg inspect file --json]] - `implements` [EXTRACTED]
- [[U7 a minimal command-line tool in P1 to inspect a STEP file; Python bindings from P2]] - `implements` [INFERRED]
- [[What exists after P1 the reader, fg inspect, fg view, the engine facade]] - `references` [INFERRED]
- [[cli.cpp]] - `contains` [EXTRACTED]
- [[run()_2]] - `calls` [EXTRACTED]
- [[string_26]] - `references` [EXTRACTED]
- [[vector_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Step_1_Commands_and_Report