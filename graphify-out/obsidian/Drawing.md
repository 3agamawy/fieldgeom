---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 248"
location: "L17"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# Drawing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:17](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:17)

```text
// What stays when another file is shown and this one comes back. A drawing goes on meanwhile.
interface Drawing {
  stop: AbortController;
  solid: Promise<Unpacked | null>;
  progress: Progress;
  done?: number;  // when
  watch?: (p: Progress) => void;
  pictures: number;  // that the service has shown so far, while it draws
  picture?: Unpacked;  // the latest
  show?: (r: Unpacked) => void;
}
```
<!-- context:end -->

## Connections
- [[Progress]] - `references` [EXTRACTED]
- [[Unpacked_1]] - `references` [EXTRACTED]
- [[workspace.tsx]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248