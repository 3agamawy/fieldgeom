---
source_file: "apps/fg/features_command.h"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# features_command.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/features_command.h](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features_command.h) · 30 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)

Opening comment:

```cpp
// `fg features`: what a shape is as a design.
//
// Not named features.h: this folder is on the include path, and a file of that name there is
// taken for the features.h of the C library on Linux.
```

> [!abstract]- Full source (30 lines)
> ```cpp
> // `fg features`: what a shape is as a design.
> //
> // Not named features.h: this folder is on the include path, and a file of that name there is
> // taken for the features.h of the C library on Linux.
> #pragma once
>
> #include <memory>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/api/document.h"
> #include "fieldgeom/api/scene.h"
>
> namespace fg::cli {
>
> // Usage:
> //   fg features <file> [--set <name>=<value>]... [--json]
> // Lists every feature with the state it is in now (and, when it is not ok, what failed, where
> // and what to do), the datums, every surface as either in a feature or unrecognised, and every
> // reference counted by how it was resolved.
> // Exit code 2: a feature is changed, broken or missing, or the shape has errors.
> int features(const std::vector<std::string>& args, std::string& out, std::string& err);
>
> // What `fg features --json` prints for an open model, added to `out`: the one answer every
> // client gives. `document`: the model with its edits, when the caller holds one. The round
> // features of an import then show what each is now. Null: as the file was read.
> void features_json(const std::shared_ptr<const api::Scene>& scene,
>                    const std::shared_ptr<api::Document>& document, std::string& out);
>
> }  // namespace fg::cli
> ```
<!-- context:end -->

## Connections
- [[Memory_5]] - `imports` [EXTRACTED]
- [[cli.cpp]] - `imports` [EXTRACTED]
- [[document.h]] - `imports` [EXTRACTED]
- [[features.cpp]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[service.cpp]] - `imports` [EXTRACTED]
- [[service_test.cpp]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344