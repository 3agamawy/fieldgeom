---
source_file: "apps/fg/cli.cpp"
type: "code"
community: "Community 280"
location: "L340"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_280
---

# run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli.cpp]] · [apps/fg/cli.cpp:340](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/cli.cpp:340)

```cpp
int run(const std::vector<std::string>& args, std::string& out, std::string& err) {
  if (args.empty() || args[0] == "help" || args[0] == "--help" || args[0] == "-h") {
    out += kUsage;
    return args.empty() ? 1 : 0;
  }
  if (args[0] == "version" || args[0] == "--version") {
    const api::ApiVersion api = api::Engine::create()->version();
    out += std::string("fieldgeom ") + version_string() + ", engine interface " +
           std::to_string(api.major) + "." + std::to_string(api.minor) + "." +
           std::to_string(api.patch) + "\n";
    return 0;
  }
  if (args[0] == "inspect") return inspect(args, out, err);
  if (args[0] == "view") return view(args, out, err);
  if (args[0] == "probe") return probe(args, out, err);
  if (args[0] == "simulate") return simulate(args, out, err);
  if (args[0] == "features") return features(args, out, err);
  if (args[0] == "fingerprint") return fingerprint(args, out, err);
  err += "fg: unknown command \"" + args[0] + "\"\n" + kUsage;
  return 1;
}
```
<!-- context:end -->

## Connections
- [[cli.cpp]] - `contains` [EXTRACTED]
- [[features()]] - `calls` [INFERRED]
- [[fingerprint()_1]] - `calls` [INFERRED]
- [[inspect()]] - `calls` [EXTRACTED]
- [[probe()_1]] - `calls` [INFERRED]
- [[simulate()_1]] - `calls` [INFERRED]
- [[string_63]] - `references` [EXTRACTED]
- [[vector_74]] - `references` [EXTRACTED]
- [[version_string()]] - `calls` [INFERRED]
- [[view()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_280