---
source_file: "apps/web/src/doc.ts"
type: "code"
community: "Community 74"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# pathOfAddress()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[doc.ts]] · [apps/web/src/doc.ts:27](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/doc.ts:27)

```text
// The way a link asks for, at the end of the page's address: "#surface=direct". The names of the
// switch count, and the engine's. What follows "#" stays in the browser, and it outlives the
// redirect of the start link, which takes the key away.
export const pathOfAddress = (hash: string): SurfacePath | null => {
  const asked = new URLSearchParams(hash.replace(/^#/, '')).get('surface');
  return PATHS.find((p) => p.name === asked || p.path === asked)?.path ?? null;
};
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `calls` [EXTRACTED]
- [[doc.test.ts]] - `imports` [EXTRACTED]
- [[doc.ts]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74