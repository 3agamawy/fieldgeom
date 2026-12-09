---
source_file: "apps/web/src/timing.ts"
type: "code"
community: "Community 248"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# timing.ts

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/web/src/timing.ts](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/timing.ts) · 34 lines

Recent commits:

- 2026-12-09 · `2d14c9c46` · Drawing: time each step, an honest bar, a picture on the way
- 2026-12-09 · `0fa70dc34` · Count a file's times from its own load, once

Opening comment:

```text
// How long a file took to its outline, to the first picture of its solid while that is drawn, and
// to its solid, counted from the start of its own load.
// Each time is measured once: a tab that is shown again keeps what was measured then, and a file
// that this page did not open (one found after a reload) has no start and so no times.
```

> [!abstract]- Full source (34 lines)
> ```text
> // How long a file took to its outline, to the first picture of its solid while that is drawn, and
> // to its solid, counted from the start of its own load.
> // Each time is measured once: a tab that is shown again keeps what was measured then, and a file
> // that this page did not open (one found after a reload) has no start and so no times.
> export interface Times { outline?: number; picture?: number; solid?: number }
>
> export class Timings {
>   private readonly starts = new Map<number, number>();
>   private readonly times = new Map<number, Times>();
>
>   opened(model: number, at: number): void {
>     this.starts.set(model, at);
>     this.times.set(model, {});
>   }
>
>   forget(model: number): void {
>     this.starts.delete(model);
>     this.times.delete(model);
>   }
>
>   // What was measured so far.
>   get(model: number): Times {
>     return { ...this.times.get(model) };
>   }
>
>   // `what` happened at `now` (milliseconds, as the start), unless it was measured before.
>   mark(model: number, what: keyof Times, now: number): Times {
>     const start = this.starts.get(model);
>     const times = this.times.get(model);
>     if (start === undefined || times === undefined) return {};
>     if (times[what] === undefined) times[what] = Math.max(0, now - start);
>     return { ...times };
>   }
> }
> ```
<!-- context:end -->

## Connections
- [[Times]] - `contains` [EXTRACTED]
- [[Timings]] - `contains` [EXTRACTED]
- [[timing.test.ts]] - `imports_from` [EXTRACTED]
- [[workspace.tsx]] - `imports_from` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248