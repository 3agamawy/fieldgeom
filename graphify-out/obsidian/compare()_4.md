---
source_file: "bench/design_speed.cpp"
type: "code"
community: "Community 69"
location: "L489"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# compare()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[design_speed.cpp]] · [bench/design_speed.cpp:489](vscode://file/C:/Users/3agamawy/fieldgeom/bench/design_speed.cpp:489)

```cpp
int compare(std::span<const std::string> files, std::size_t runs, double seconds,
            fg::gpu::BrickEngine& formulas, unsigned threads) {
  const std::vector<brick::Ball> body = tool();
  std::vector<Case> cases(files.size());
  std::string why;
  const auto stop = [&](const std::string& name) {
    std::printf("# %s: %s\n", name.c_str(), why.c_str());
    return 1;
  };
  const auto say = [](const char* what) {
    std::printf("# %s\n", what);
    std::fflush(stdout);
  };
  say("Making the toolpaths. This is the processor's work, and it is not measured.");
  for (std::size_t i = 0; i < files.size(); ++i) {
    if (!prepare(files[i], runs, threads, cases[i], why)) {
      return stop(files[i]);
    }
  }
  struct Row {
    double gpu[2]{};
    double all[2]{};
    double versions[2]{};
  };
  std::vector<Row> rows(files.size());
  std::unique_ptr<fg::gpu::BrickEngine> own;
  for (const int way : {0, 1}) {
    say(way == 0 ? "GPU ONLY, OLD METHOD" : "GPU ONLY, NEW METHOD");
    for (std::size_t i = 0; i < files.size(); ++i) {
      const Case& c = cases[i];
      fg::gpu::BrickEngine* const engine = load(c, way == 0, formulas, own, why);
      if (engine != nullptr && engine->keep(c.poses, why)) {
        rows[i].gpu[way] = steady(*engine, c, body, runs, seconds, why);
      }
      if (rows[i].gpu[way] == 0.0) {
        return stop(c.name);
      }
    }
  }
  say("GPU ONLY IS OVER. Now the whole job, with the processor's part.");
  for (std::size_t i = 0; i < files.size(); ++i) {
    const Case& c = cases[i];
    Row& r = rows[i];
    std::vector<brick::Score> old(runs);
    std::vector<brick::Score> now(runs);
    for (const int way : {0, 1}) {
      fg::gpu::BrickEngine* const engine = load(c, way == 0, formulas, own, why);
      if (engine != nullptr) {
        r.all[way] = whole(*engine, c, way == 0, body, way == 0 ? old : now, threads, why);
      }
    }
    if (r.all[0] == 0.0 || r.all[1] == 0.0) {
      return stop(c.name);
    }
    // Both state what they are certain of. That must not exclude each other.
    std::size_t wrong = 0;
    std::size_t unsure = 0;
    for (std::size_t k = 0; k < runs; ++k) {
      wrong += now[k].at_least > old[k].clearance + old[k].bound + 1e-5F ||
                       now[k].clearance + now[k].bound < old[k].at_least - 1e-5F
                   ? 1
                   : 0;
      unsure += now[k].unsure;
    }
    r.versions[0] = versions(c, true, 5, formulas, body, threads, why);
    r.versions[1] = versions(c, false, 1000, formulas, body, threads, why);
    if (!c.shape.graph.params().empty() && (r.versions[0] == 0.0 || r.versions[1] == 0.0)) {
      return stop(c.name);
    }
    std::printf(
        "{\"name\": \"%s\", \"gpu_old\": %.6g, \"gpu_new\": %.6g, \"all_old\": %.6g, "
        "\"all_new\": %.6g, \"versions_old\": %.6g, \"versions_new\": %.6g, \"places\": %zu, "
        "\"unsure\": %zu, \"wrong\": %zu}\n",
        c.name.c_str(), r.gpu[0], r.gpu[1], r.all[0], r.all[1], r.versions[0], r.versions[1],
        c.poses.size(), unsure, wrong);
    std::fflush(stdout);
  }
  return 0;
}
```
<!-- context:end -->

## Connections
- [[dot-keep()]] - `calls` [INFERRED]
- [[BrickEngine]] - `references` [EXTRACTED]
- [[design_speed.cpp]] - `contains` [EXTRACTED]
- [[load()_3]] - `calls` [EXTRACTED]
- [[main()_14]] - `calls` [EXTRACTED]
- [[prepare()_2]] - `calls` [EXTRACTED]
- [[size_t_63]] - `references` [EXTRACTED]
- [[span_48]] - `references` [EXTRACTED]
- [[steady()_1]] - `calls` [EXTRACTED]
- [[string_135]] - `references` [EXTRACTED]
- [[tool()_1]] - `calls` [EXTRACTED]
- [[versions()]] - `calls` [EXTRACTED]
- [[whole()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_69