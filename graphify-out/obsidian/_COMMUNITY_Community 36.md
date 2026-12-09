---
type: community
members: 46
---

# Community 36

**Members:** 46 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A C++ service, not a Python one]] - rationale - docs/ARCHITECTURE.md
- [[A project-local .venv holding pypdf, ignored by git]] - concept - docs/ENVIRONMENT.md
- [[Around it the facade grows to import, compile, evaluate; Python bindings; fg probe]] - concept - docs/specs/P2.md
- [[Ask before copying third-party code or adopting a constraining licence; prefer permissive ones]] - rationale - docs/PROJECT_BRIEF.md
- [[B3 Python packages for P2 go into the project's own .venv]] - concept - docs/OPEN_QUESTIONS.md
- [[C1 where does the GPU run for customers Four options workstation, hosted, on-site server, WebGPU]] - concept - docs/OPEN_QUESTIONS.md
- [[Consumer cards run float64 at 132 to 164 speed; the H200 runs it at half speed and could run the float64 reference directly]] - rationale - docs/interactives/w09-gpu-generations.html
- [[GATE 1 stop after P6 for the review of Phase 1]] - concept - docs/PROJECT_BRIEF.md
- [[GoogleTest 1.18.0 (BSD-3-Clause, tests only)]] - concept - docs/DECISIONS.md
- [[GoogleTest 1.18.0 is fetched at configure time and pinned by SHA-256; nothing is copied into the repository]] - rationale - tests/CMakeLists.txt
- [[GoogleTest cases are discovered by CTest and labelled unit]] - concept - tests/CMakeLists.txt
- [[Hook P3 nothing above the backend interface knows the GPU technology; cache builds are cancellable jobs]] - concept - docs/PRODUCT_ROADMAP.md
- [[Large models one mesh per part, coarse first and refined as jobs, binary transfer by content hash]] - concept - docs/ARCHITECTURE.md
- [[Local service plus browser UI as the default, to confirm or counter in ARCHITECTURE]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[Mongoose was checked and excluded (GPL version 2 or commercial)]] - concept - docs/DECISIONS.md
- [[Platform a web application; the service runs locally in Phase 1]] - rationale - docs/PROJECT_BRIEF.md
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - concept - docs/ARCHITECTURE.md
- [[Q4.4 DXF, DWG and PDF import]] - concept - docs/PRODUCT_ROADMAP.md
- [[Server-sent events, not WebSockets]] - rationale - docs/ARCHITECTURE.md
- [[T11 web stack for P4 a C++ service with cpp-httplib and nlohmannjson, server-sent events, TypeScript with React, three.js and Vite]] - rationale - docs/DECISIONS.md
- [[T12 a licence report of the whole dependency tree before any npm package is adopted]] - rationale - docs/DECISIONS.md
- [[T1 CMake 3.24 or later, Ninja, CMake presets]] - rationale - docs/DECISIONS.md
- [[T2 MSVC is the primary compiler, clang-cl the second]] - rationale - docs/DECISIONS.md
- [[T3 unit tests with GoogleTest, pinned by SHA-256 and downloaded at configure time]] - rationale - docs/DECISIONS.md
- [[T4 property tests use a small in-house seeded generator]] - rationale - docs/DECISIONS.md
- [[T6 Python bindings with nanobind]] - rationale - docs/DECISIONS.md
- [[T7 clang-format 16 with a committed .clang-format]] - rationale - docs/DECISIONS.md
- [[T9 dependencies are declared in CMake and pinned by content hash; nothing third-party is copied in]] - rationale - docs/DECISIONS.md
- [[Test layering which module may include which]] - concept - tests/CMakeLists.txt
- [[Test tiers unit, property quick, property full, samples, Python, benchmark]] - concept - docs/specs/TEST_PLAN.md
- [[The web application (section 13)]] - concept - docs/ARCHITECTURE.md
- [[Third-party components in use and planned, with their licences]] - concept - docs/DECISIONS.md
- [[Toolchain from VS Build Tools 2022 MSVC 19.37, clang-cl 16.0.5, CMake 3.26.4, Ninja 1.11.0, clang-format 16.0.5, none on PATH]] - concept - docs/ENVIRONMENT.md
- [[Tooling decisions (T1 to T12)]] - concept - docs/DECISIONS.md
- [[TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4)]] - concept - docs/DECISIONS.md
- [[U3 GoogleTest and nanobind are acceptable]] - rationale - docs/DECISIONS.md
- [[U9 the platform is a web application]] - rationale - docs/DECISIONS.md
- [[Where customer CAD files are stored in Phase 1 nothing leaves the machine; loopback only, with a random token]] - concept - docs/ARCHITECTURE.md
- [[Where the GPU runs for customers (not decided) workstation, hosted, customer server, WebGPU]] - concept - docs/ARCHITECTURE.md
- [[Where the GPU runs for customers is not decided]] - concept - docs/PROJECT_BRIEF.md
- [[cpp-httplib (MIT, planned for the service in P4)]] - concept - docs/DECISIONS.md
- [[fg probe (planned) distance, sign, face and instance id, bound and status at a point]] - concept - docs/COST_PLAN.md
- [[nanobind (BSD-3-Clause, planned for the Python bindings in P2)]] - concept - docs/DECISIONS.md
- [[nlohmannjson (MIT, planned for the service and the project file)]] - concept - docs/DECISIONS.md
- [[pypdf 7.2.0 (BSD-3-Clause, for reading the reference PDFs)]] - concept - docs/DECISIONS.md
- [[testsCMakeLists.txt]] - document - tests/CMakeLists.txt

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_36
SORT file.name ASC
```

## Connections to other communities
- 8 edges to [[_COMMUNITY_Community 204]]
- 8 edges to [[_COMMUNITY_Community 293]]
- 7 edges to [[_COMMUNITY_Community 133]]
- 6 edges to [[_COMMUNITY_Community 3]]
- 5 edges to [[_COMMUNITY_Community 200]]
- 3 edges to [[_COMMUNITY_Community 168]]
- 3 edges to [[_COMMUNITY_Community 47]]
- 2 edges to [[_COMMUNITY_Community 238]]
- 2 edges to [[_COMMUNITY_Community 5]]
- 1 edge to [[_COMMUNITY_Community 64]]
- 1 edge to [[_COMMUNITY_Community 144]]
- 1 edge to [[_COMMUNITY_Community 16]]
- 1 edge to [[_COMMUNITY_Community 197]]
- 1 edge to [[_COMMUNITY_Community 50]]
- 1 edge to [[_COMMUNITY_Community 87]]

## Top bridge nodes
- [[testsCMakeLists.txt]] - degree 7, connects to 4 communities
- [[Tooling decisions (T1 to T12)]] - degree 13, connects to 3 communities
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - degree 12, connects to 2 communities
- [[Third-party components in use and planned, with their licences]] - degree 9, connects to 2 communities
- [[The web application (section 13)]] - degree 7, connects to 2 communities