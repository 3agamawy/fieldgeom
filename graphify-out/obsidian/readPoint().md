---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 107"
location: "L126"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# readPoint()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:126](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:126)

```text
// Three numbers typed by a person, or null.
export function readPoint(text: string): Vec | null {
  const parts = text.trim().split(/[\s,;]+/);
  const n = parts.map(Number);
  return parts.length === 3 && parts.every((p) => p !== '') && n.every(Number.isFinite) ? (n as Vec) : null;
}
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `calls` [EXTRACTED]
- [[look.test.ts]] - `imports` [EXTRACTED]
- [[look.ts]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107