---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 107"
location: "L201"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# switchMember()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:201](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:201)

```text
export function switchMember(off: Off, group: string, members: number[], member: number, on: boolean): Off {
  const now = members.filter((m) => (m === member ? !on : isOff(off, group, m)));
  if (now.length === members.length) return switchGroup(off, group, false);
  return new Set([...switchGroup(off, group, true), ...now.map((m) => `${group}/${m}`)]);
}
```
<!-- context:end -->

## Connections
- [[Faces()]] - `calls` [EXTRACTED]
- [[Tree()_1]] - `calls` [EXTRACTED]
- [[Workspace()]] - `calls` [EXTRACTED]
- [[isOff()]] - `calls` [EXTRACTED]
- [[look.test.ts]] - `imports` [EXTRACTED]
- [[look.ts]] - `contains` [EXTRACTED]
- [[panels.tsx]] - `imports` [EXTRACTED]
- [[switchGroup()]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107