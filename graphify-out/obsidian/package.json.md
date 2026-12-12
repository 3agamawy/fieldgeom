---
source_file: "apps/web/package.json"
type: "code"
community: "Community 93"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_93
---

# package.json

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/web/package.json](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/package.json) · 23 lines

Recent commits:

- 2026-12-08 · `640e565a3` · web: the viewer page, its start file and the runbook

> [!abstract]- Full source (23 lines)
> ```json
> {
>   "name": "fieldgeom-viewer",
>   "private": true,
>   "version": "0.1.0",
>   "type": "module",
>   "scripts": {
>     "build": "tsc --noEmit && node build.mjs",
>     "test": "node --test test/*.test.ts"
>   },
>   "dependencies": {
>     "react": "19.3.1",
>     "react-dom": "19.3.1",
>     "three": "0.187.0"
>   },
>   "devDependencies": {
>     "@types/node": "*",
>     "@types/react": "*",
>     "@types/react-dom": "*",
>     "@types/three": "*",
>     "esbuild": "*",
>     "typescript": "7.0.2"
>   }
> }
> ```
<!-- context:end -->

## Connections
- [[@typesnode]] - `imports` [EXTRACTED]
- [[@typesreact]] - `imports` [EXTRACTED]
- [[@typesreact-dom]] - `imports` [EXTRACTED]
- [[@typesthree]] - `imports` [EXTRACTED]
- [[dependencies]] - `contains` [EXTRACTED]
- [[devDependencies]] - `contains` [EXTRACTED]
- [[esbuild]] - `imports` [EXTRACTED]
- [[name_43]] - `contains` [EXTRACTED]
- [[private]] - `contains` [EXTRACTED]
- [[react]] - `imports` [EXTRACTED]
- [[react-dom]] - `imports` [EXTRACTED]
- [[scripts]] - `contains` [EXTRACTED]
- [[three]] - `imports` [EXTRACTED]
- [[type_3]] - `contains` [EXTRACTED]
- [[typescript]] - `imports` [EXTRACTED]
- [[version_3]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_93