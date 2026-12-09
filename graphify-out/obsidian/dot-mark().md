---
source_file: "apps/web/src/timing.ts"
type: "code"
community: "Community 277"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_277
---

# .mark()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[timing.ts]] · [apps/web/src/timing.ts:26](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/timing.ts:26)

```text
  // `what` happened at `now` (milliseconds, as the start), unless it was measured before.
  mark(model: number, what: keyof Times, now: number): Times {
    const start = this.starts.get(model);
    const times = this.times.get(model);
    if (start === undefined || times === undefined) return {};
    if (times[what] === undefined) times[what] = Math.max(0, now - start);
    return { ...times };
  }
```
<!-- context:end -->

## Connections
- [[Timings]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_277