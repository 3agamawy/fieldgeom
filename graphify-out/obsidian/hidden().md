---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 107"
location: "L208"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# hidden()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:208](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:208)

```text
export function hidden(off: Off, patches: (Patch | null)[], instances: Instance[]): Hidden {
  const faces = new Set<number>();
  const places = new Set<number>();
  if (off.size) {
    const groups = groupsOf(instances);
    patches.forEach((p, i) => {
      const of = p ? groups(p) : [];
      if (!p || !of.length) return;
      if (of.every((g) => isOff(off, g))) places.add(i);
      if (of.every((g) => isOff(off, g, p.node !== undefined ? i : p.face))) faces.add(i);
    });
  }
  return { faces, places, edge: (instance, of) => off.has(`${instance}`) || (of.length > 0 && of.every((f) => isOff(off, `${instance}`, f))) };
}
```
<!-- context:end -->

## Connections
- [[dot-edge()_5]] - `method` [EXTRACTED]
- [[Workspace()]] - `calls` [EXTRACTED]
- [[groupsOf()]] - `calls` [EXTRACTED]
- [[isOff()]] - `calls` [EXTRACTED]
- [[look.test.ts]] - `imports` [EXTRACTED]
- [[look.ts]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107