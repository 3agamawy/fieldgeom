---
source_file: "apps/web/src/panels.tsx"
type: "code"
community: "Community 107"
location: "L118"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# BranchTick()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[panels.tsx]] · [apps/web/src/panels.tsx:118](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/panels.tsx:118)

```text
function BranchTick({ branch, off, setOff }: { branch: Branch } & Switches) {
  const groups = placesOf(branch);
  const each = groups.map((g) => shownOf(off, g));
  const shown = each.every((s) => s === true) ? true : each.every((s) => s === false) ? false : 'mixed';
  return <Tick shown={shown} what="branch" name={branch.name} turn={() => setOff(groups.reduce((o, g) => switchGroup(o, g, shown !== true), off))} />;
}
```
<!-- context:end -->

## Connections
- [[Places()]] - `calls` [EXTRACTED]
- [[Tick()]] - `calls` [EXTRACTED]
- [[panels.tsx]] - `contains` [EXTRACTED]
- [[placesOf()]] - `calls` [EXTRACTED]
- [[shownOf()]] - `calls` [EXTRACTED]
- [[switchGroup()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107