---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Open Questions and Later Items"
location: "L1156"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Open_Questions_and_Later_Items
---

# The web application (section 13)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture
> **13. The web application**
>
> **13.1 Proposed stack and licences**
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
> **13.2 Rendering, picking and what the browser computes**
>
> The browser draws. It does not compute geometry.
>
> - **Orbit view.** The engine extracts meshes from the field (on the GPU from P3) and sends them.
>   Each triangle carries its patch id, so colouring by face, highlighting a picked face and hiding a
>   part are done in the shader.
> - **Picking and probing.** A click becomes a ray. The engine casts it against the field itself,
>
> *… 55 more lines in the source.*

Open in VS Code: [docs/ARCHITECTURE.md:1156](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1156)
<!-- context:end -->

## Connections
- [[Large models one mesh per part, coarse first and refined as jobs, binary transfer by content hash]] - `references` [EXTRACTED]
- [[Platform a web application; the service runs locally in Phase 1]] - `references` [INFERRED]
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - `references` [EXTRACTED]
- [[The browser draws and does not compute geometry picking and probing are ray casts in the engine]] - `references` [EXTRACTED]
- [[Where customer CAD files are stored in Phase 1 nothing leaves the machine; loopback only, with a random token]] - `references` [EXTRACTED]
- [[Where the GPU runs for customers (not decided) workstation, hosted, customer server, WebGPU]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Open_Questions_and_Later_Items