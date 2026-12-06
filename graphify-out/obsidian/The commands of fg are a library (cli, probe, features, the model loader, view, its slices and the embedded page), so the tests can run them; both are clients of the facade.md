---
source_file: "apps/CMakeLists.txt"
type: "rationale"
community: "B-rep Topology Types"
location: "L1"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# The commands of fg are a library (cli, probe, features, the model loader, view, its slices and the embedded page), so the tests can run them; both are clients of the facade

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A command the user runs is the same code the tests run

From [[appsCMakeLists.txt|apps/CMakeLists.txt]] · [apps/CMakeLists.txt:1-2](vscode://file/C:/Users/3agamawy/fieldgeom/apps/CMakeLists.txt:1)

```cmake
# The command-line tool `fg`. Its commands are a library so that the tests can run them
# (tests/cli_test.cpp). Both are clients of the engine facade.
```

Groups it belongs to:

- How the build is wired: one library, the command library, the harness library, GoogleTest and the CMake-script tests: with [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]], [[The benchmark harness is a library so that it can be unit tested]], [[GoogleTest 1.18.0 is fetched at configure time and pinned by SHA-256; nothing is copied into the repository]], [[Test layering which module may include which]], [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]]
<!-- context:end -->

## Connections
- [[Client cli (fg executable, P1)]] - `references` [INFERRED]
- [[S5 one facade fgapi with three faces (C++, Python, HTTP service); clients contain no geometry code]] - `references` [INFERRED]
- [[appsCMakeLists.txt]] - `references` [EXTRACTED]
- [[cli.cpp]] - `references` [EXTRACTED]
- [[cli_test.cpp]] - `references` [EXTRACTED]
- [[features.cpp]] - `references` [EXTRACTED]
- [[fgmodel.cpp]] - `references` [EXTRACTED]
- [[view.cpp]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/B-rep_Topology_Types