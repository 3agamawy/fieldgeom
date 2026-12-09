---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 107"
location: "L121"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:121](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:121)

```text
const json = async <T>(path: string, init?: RequestInit) => (await (await ask(path, init)).json()) as T;
```
<!-- context:end -->

## Connections
- [[ask()]] - `calls` [EXTRACTED]
- [[data.ts]] - `contains` [EXTRACTED]
- [[post()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107