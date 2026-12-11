---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 107"
location: "L175"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# switchGroup()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:175](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:175)

```text
export function switchGroup(off: Off, group: string, on: boolean): Off {
  const out = new Set([...off].filter((k) => k !== group && !k.startsWith(group + '/')));
  if (!on) out.add(group);
  return out;
}
```
<!-- context:end -->

## Connections
- [[BranchTick()]] - `calls` [EXTRACTED]
- [[Places()]] - `calls` [EXTRACTED]
- [[Tree()_1]] - `calls` [EXTRACTED]
- [[Workspace()]] - `calls` [EXTRACTED]
- [[look.test.ts]] - `imports` [EXTRACTED]
- [[look.ts]] - `contains` [EXTRACTED]
- [[panels.tsx]] - `imports` [EXTRACTED]
- [[switchMember()]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107