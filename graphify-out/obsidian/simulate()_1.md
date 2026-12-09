---
source_file: "apps/fg/simulate.cpp"
type: "code"
community: "Community 97"
location: "L133"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_97
---

# simulate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[simulate.cpp]] · [apps/fg/simulate.cpp:133](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/simulate.cpp:133)

```cpp
int simulate(const std::vector<std::string>& args, std::string& out, std::string& err) {
  std::string file;
  bool json = false;
  bool gpu = true;
  for (std::size_t i = 1; i < args.size(); ++i) {
    if (args[i] == "--json") {
      json = true;
    } else if (args[i] == "--no-gpu") {
      gpu = false;
    } else if (file.empty() && !args[i].starts_with("--")) {
      file = args[i];
    } else {
      err += "fg simulate: unexpected \"" + args[i] + "\"\n" + kSimulateUsage;
      return 1;
    }
  }
  if (file.empty()) {
    err += std::string("fg simulate: no setup file given\n") + kSimulateUsage;
    return 1;
  }
  std::ifstream in(file, std::ios::binary);
  if (!in) {
    err += "fg simulate: cannot open \"" + file + "\"\n";
    return 1;
  }
  std::ostringstream all;
  all << in.rdbuf();
  JsonValue setup;
  JsonError bad;
  if (!parse_json(all.str(), setup, bad) || setup.type != Type::Object) {
    err += "fg simulate: \"" + file + "\" is not a setup file" +
           (bad.message.empty() ? "" : ": line " + std::to_string(bad.line) + ": " + bad.message) +
           "\n";
    return 1;
  }

  api::EngineConfig config;
  config.threads = std::clamp(std::thread::hardware_concurrency(), 1U, 8U);
  config.gpu = gpu;
  const auto engine = api::Engine::create(config);
  api::Simulation ask;
  auto motions = std::make_shared<api::Motions>();
  api::ToolBalls body;
  double margin = 0.0;
  std::vector<std::string> names{"the part"};
  try {
    for (const auto& [name, value] : setup.members) {
      static const char* const known[] = {"part", "around", "tool", "motions",
                                          "step", "margin", "sizes"};
      if (std::none_of(std::begin(known), std::end(known),
                       [&n = name](const char* k) { return n == k; })) {
        throw Wrong{"nobody knows \"" + name + "\""};
      }
    }
    const auto load = [&](const JsonValue* v, const std::string& what) {
      if (v == nullptr || v->type != Type::String) throw Wrong{what + " is not a file name"};
      const std::filesystem::path path = std::filesystem::path(file).parent_path() / v->text;
      std::string why;
      auto scene = load_model(*engine, path.string(), {}, "fg simulate", why).scene;
      if (scene == nullptr || scene->program == nullptr) {
        err += why;
        throw Wrong{"\"" + v->text + "\" has no field"};
      }
      return scene;
    };
    if (const JsonValue* const part = setup.get("part")) ask.part = load(part, "\"part\"");
    if (const JsonValue* const around = setup.get("around")) {
      for (const JsonValue& one : list(around, "\"around\"").items) {
        api::PlacedScene placed;
        placed.scene = load(one.get("file"), "the \"file\" of something around the part");
        if (const JsonValue* const at = one.get("at")) {
          const std::vector<double> n = numbers(at, "\"at\"");
          if (n.size() != 3) throw Wrong{"\"at\" is not three numbers"};
          placed.at.origin = {n[0], n[1], n[2]};
        }
        names.push_back(one.get("file")->text);
        ask.around.push_back(std::move(placed));
      }
    }
    const JsonValue* const t = setup.get("tool");
```
*… 143 more lines: [apps/fg/simulate.cpp:133-355](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/simulate.cpp:133)*
<!-- context:end -->

## Connections
- [[JsonValue]] - `references` [INFERRED]
- [[JsonWriter]] - `references` [INFERRED]
- [[add_motion()]] - `calls` [EXTRACTED]
- [[load_model()]] - `calls` [INFERRED]
- [[number()_8]] - `calls` [EXTRACTED]
- [[number_or()]] - `calls` [EXTRACTED]
- [[numbers()]] - `calls` [EXTRACTED]
- [[parse_json()]] - `calls` [INFERRED]
- [[run()_1]] - `calls` [INFERRED]
- [[simulate()_1]] - `calls` [EXTRACTED]
- [[simulate.cpp]] - `contains` [EXTRACTED]
- [[string_111]] - `references` [EXTRACTED]
- [[text_of()_4]] - `calls` [EXTRACTED]
- [[vector_121]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_97