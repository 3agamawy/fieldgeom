---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 248"
location: "L182"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# loaded()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:182](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:182)

```text
// Follows a model while it loads. False: it was closed.
export async function loaded(model: number, report: (p: Progress) => void): Promise<boolean> {
  for (;;) {
    const m = (await api.state()).models.find((x) => x.id === model);
    if (!m) return false;
    report(m);
    if (m.state === 'succeeded') return true;
    if (m.state === 'failed' || m.state === 'cancelled') throw new Error(m.failure || 'cancelled');
    await pause(60);
  }
}
```
<!-- context:end -->

## Connections
- [[App()]] - `calls` [EXTRACTED]
- [[app.tsx]] - `imports` [EXTRACTED]
- [[data.ts]] - `contains` [EXTRACTED]
- [[pause()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248