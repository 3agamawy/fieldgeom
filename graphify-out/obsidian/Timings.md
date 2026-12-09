---
source_file: "apps/web/src/timing.ts"
type: "code"
community: "Community 248"
location: "L7"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# Timings

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[timing.ts]] · [apps/web/src/timing.ts:7](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/timing.ts:7)

```text
export class Timings {
  private readonly starts = new Map<number, number>();
  private readonly times = new Map<number, Times>();

  opened(model: number, at: number): void {
    this.starts.set(model, at);
    this.times.set(model, {});
  }

  forget(model: number): void {
    this.starts.delete(model);
    this.times.delete(model);
  }

  // What was measured so far.
  get(model: number): Times {
    return { ...this.times.get(model) };
  }

  // `what` happened at `now` (milliseconds, as the start), unless it was measured before.
  mark(model: number, what: keyof Times, now: number): Times {
    const start = this.starts.get(model);
    const times = this.times.get(model);
    if (start === undefined || times === undefined) return {};
    if (times[what] === undefined) times[what] = Math.max(0, now - start);
    return { ...times };
  }
}
```
<!-- context:end -->

## Connections
- [[dot-forget()_2]] - `method` [EXTRACTED]
- [[dot-get()_7]] - `method` [EXTRACTED]
- [[dot-mark()]] - `method` [EXTRACTED]
- [[dot-opened()]] - `method` [EXTRACTED]
- [[timing.test.ts]] - `imports` [EXTRACTED]
- [[timing.ts]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248