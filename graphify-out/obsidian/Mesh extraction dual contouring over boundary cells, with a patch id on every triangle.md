---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L1354"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# Mesh extraction: dual contouring over boundary cells, with a patch id on every triangle

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 13. The web application
> **13.1 Proposed stack and licences**
>
> In use since P4, with the changes in `DECISIONS.md` (T11): esbuild instead of Vite and Vitest, no
> nlohmann/json.
>
> Every licence below was read from the project's repository through the GitHub API on 2026-12-03,
> unless marked otherwise.
>
> | Dependency | Role | Licence | Reaches customers |
> |---|---|---|---|
> | cpp-httplib | HTTP server inside `fg_service` | MIT | yes, compiled in |
> | nlohmann/json | JSON for the protocol and the project file | MIT | yes, compiled in |
> | TypeScript | language of the browser UI | Apache-2.0 | no, build tool |
> | Vite | builds and bundles the UI | MIT | no, build tool |
> | React | UI components (tree, panels, lists) | MIT | yes |
> | three.js | 3D rendering in the browser (WebGL 2 now, its WebGPU renderer later) | MIT | yes |
> | meshoptimizer (optional) | compressing meshes for transfer | MIT | yes, if used |
> | Vitest | UI unit tests | MIT | no |
> | Playwright (optional) | end-to-end tests in a real browser | Apache-2.0 | no |
> | Node.js with npm | runs the build tools | not checked yet | no, build tool. Needs your approval to install, asked at P4 |
>
> Already decided for the engine: GoogleTest (BSD-3-Clause, tests only), nanobind (BSD-3-Clause),
> pytest (MIT), NumPy (BSD-style licence text; GitHub does not classify the file because it also
> lists bundled components).
>
> **No proposed dependency is copyleft.** Two cautions:
>
> - npm packages bring dependencies of their own. P4 starts by producing a licence report of the
>   whole tree. Any copyleft or unidentified licence in it stops that adoption until you decide.
> - Considered and set aside: Mongoose, an embedded web server, is licensed under GPL version 2 or a
>   commercial licence, so it is excluded. Alternatives that remain open: Boost.Beast (BSL-1.0),
>   uWebSockets (Apache-2.0), Drogon (MIT) and Crow (BSD-3-Clause) for the server; Babylon.js
>   (Apache-2.0) for rendering; Svelte (MIT) for components; FastAPI (MIT) if the service were
>   written in Python.
>
> Why these:
>
> - **A C++ service, not a Python one.** The engine and its facade are C++. A small C++ server keeps
>   the application to one executable that also serves the UI's files, with no Python runtime to
>   install at a customer. cpp-httplib is a single header with blocking sockets and a thread pool,
>   which is enough for one user on one machine. Its README documents streamed request bodies and
>   chunked responses and links a server-sent-events example. P4 begins by confirming it on the
>   three things the protocol needs (streamed uploads, ranged downloads, the event stream). If it
>   falls short, or when many users share one server, the transport is replaced behind the same
>   protocol. The alternative, a Python service on the nanobind bindings, is faster to write and
>   heavier to ship. Changing later costs a rewrite of a thin layer, not of the protocol.
> - **Server-sent events, not WebSockets.** Progress flows one way, from server to browser. Commands
>   and cancellation are ordinary requests. One fewer protocol to secure and to proxy.
> - **three.js** is the most widely used rendering library for CAD-like viewers and stays out of the
>   way. **React** is proposed because the Phase 4 product has a great deal of interface state
>   (feature tree, operation list, tool library, property panels) and the largest pool of people
>   who know it.
>

Open in VS Code: [docs/ARCHITECTURE.md:1354](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1354)
<!-- context:end -->

## Connections
- [[For a plain redraw, cached triangles beat re-evaluating the field; fieldgeom plans a brick cache and meshing for this]] - `references` [INFERRED]
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]
- [[Ju et al. 2002 Dual Contouring of Hermite Data]] - `cites` [EXTRACTED]
- [[Kobbelt et al. 2001 Feature Sensitive Surface Extraction from Volume Data]] - `conceptually_related_to` [EXTRACTED]
- [[M7 CAD modeling layer]] - `references` [EXTRACTED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_168