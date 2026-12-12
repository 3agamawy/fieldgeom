---
source_file: "apps/fg/model.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# fg/model.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/model.h](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/model.h) · 37 lines

Recent commits:

- 2026-12-09 · `20a7aac99` · Engine, fg and the service take --overlap-check all|freeform
- 2026-12-05 · `6e7df464a` · fg: the features command, --set, and the feature in probe's answer

Opening comment:

```cpp
// Loading a model for a command, with the edits the command line asks for.
```

> [!abstract]- Full source (37 lines)
> ```cpp
> // Loading a model for a command, with the edits the command line asks for.
> #pragma once
>
> #include <memory>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/api/scene.h"
>
> namespace fg::cli {
>
> // What `--set` takes, for the usage texts.
> inline constexpr const char* kSetUsage =
>     "--set <name>=<value> gives a parameter of a shape file a new value before the field is "
>     "built\n";
>
> // What `--overlap-check` takes, for the usage texts (api::EngineConfig::overlap_check).
> inline constexpr const char* kOverlapUsage =
>     "--overlap-check all|freeform: which solids are searched for a surface that passes through "
>     "itself (default: all)\n";
>
> // Reads the value of `--overlap-check`: "all" or "freeform". False for anything else.
> bool overlap_check(const std::string& text, brep::OverlapCheck& out);
>
> struct Model {
>   std::shared_ptr<const api::Scene> scene;  // null: not loaded, and `err` says why
>   std::vector<std::string> edits;           // what was set, one line each
> };
>
> // Loads `file`. `sets` are "name=value" texts: each gives one parameter of a shape file a new
> // value. They are applied as one command, all or none, and the file itself is not written.
> // Nothing is loaded when one of them cannot be applied.
> Model load_model(api::Engine& engine, const std::string& file, const std::vector<std::string>& sets,
>                  const std::string& command, std::string& err);
>
> }  // namespace fg::cli
> ```
<!-- context:end -->

## Connections
- [[Memory_4]] - `imports` [EXTRACTED]
- [[Model_1]] - `contains` [EXTRACTED]
- [[cli.cpp]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[features.cpp]] - `imports` [EXTRACTED]
- [[fgchecks.cpp]] - `imports` [EXTRACTED]
- [[fgfingerprint.cpp]] - `imports` [EXTRACTED]
- [[fgmodel.cpp]] - `imports` [EXTRACTED]
- [[probe.cpp]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[simulate.cpp]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185