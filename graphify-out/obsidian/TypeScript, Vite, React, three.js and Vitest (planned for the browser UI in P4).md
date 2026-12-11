---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Community 36"
location: "L65"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_36
---

# TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T11 | **Web stack, in use since P4 (2026-12-08): a C++ service with cpp-httplib, and a browser UI in TypeScript with React and three.js, bundled by esbuild** | One executable that also serves the UI, no Python runtime at a customer, permissive licences throughout (64 npm packages, all MIT or Apache-2.0). Changed from the plan: esbuild instead of Vite and Vitest, because Vite 8 brings lightningcs …

Open in VS Code: [docs/DECISIONS.md:65](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:65)
<!-- context:end -->

## Connections
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - `references` [INFERRED]
- [[T11 web stack for P4 a C++ service with cpp-httplib and nlohmannjson, server-sent events, TypeScript with React, three.js and Vite]] - `references` [EXTRACTED]
- [[T12 a licence report of the whole dependency tree before any npm package is adopted]] - `references` [INFERRED]
- [[Third-party components in use and planned, with their licences]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_36