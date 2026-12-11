---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 107"
location: "L187"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# groupsOf()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:187](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:187)

```text
// The group a face of a result belongs to. More than one when places cannot be told apart.
export function groupsOf(instances: Instance[]): (p: Patch) => string[] {
  const byPath = new Map<string, string[]>();
  const byPart = new Map<number, string[]>();
  instances.forEach(({ part, path }, i) => {
    const key = `${part}|${path.split(' / ').join('/')}`;
    byPath.set(key, [...(byPath.get(key) ?? []), `${i}`]);
    byPart.set(part, [...(byPart.get(part) ?? []), `${i}`]);
  });
  return (p) => {
    if (p.node !== undefined) return [`n${p.node}`];
    if (p.part_index === undefined) return [];
    const alone = byPart.get(p.part_index) ?? [];
    return byPath.get(`${p.part_index}|${p.path}`) ?? (alone.length === 1 ? alone : []);
  };
}
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `calls` [EXTRACTED]
- [[hidden()]] - `calls` [EXTRACTED]
- [[look.ts]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107