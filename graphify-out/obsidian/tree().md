---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 107"
location: "L102"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# tree()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:102](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:102)

```text
export function tree(instances: Instance[]): Branch {
  const root: Branch = { name: '', branches: [], places: [] };
  instances.forEach((place, instance) => {
    const names = place.path.split(' / ');
    let at = root;
    for (const name of names.slice(0, -1)) {
      let next = at.branches.find((b) => b.name === name);
      if (!next) at.branches.push((next = { name, branches: [], places: [] }));
      at = next;
    }
    at.places.push({ instance, name: names[names.length - 1]! });
  });
  return root;
}
```
<!-- context:end -->

## Connections
- [[Tree()_1]] - `calls` [EXTRACTED]
- [[look.test.ts]] - `imports` [EXTRACTED]
- [[look.ts]] - `contains` [EXTRACTED]
- [[panels.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107