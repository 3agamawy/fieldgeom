---
source_file: "apps/web/test/timing.test.ts"
type: "code"
community: "Community 240"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# timing.test.ts

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/web/test/timing.test.ts](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/timing.test.ts) · 27 lines

Recent commits:

- 2026-12-09 · `0fa70dc34` · Count a file's times from its own load, once

> [!abstract]- Full source (27 lines)
> ```text
> import assert from 'node:assert/strict';
> import { test } from 'node:test';
>
> import { Timings } from '../src/timing.ts';
>
> test('a file counts its times from the start of its own load, once', () => {
>   const t = new Timings();
>   t.opened(1, 1000);
>   assert.deepEqual(t.mark(1, 'outline', 1500), { outline: 500 });
>   // Shown again later: the time that was measured stays.
>   assert.deepEqual(t.mark(1, 'outline', 9000), { outline: 500 });
>   assert.deepEqual(t.mark(1, 'solid', 4000), { outline: 500, solid: 3000 });
>   assert.deepEqual(t.get(1), { outline: 500, solid: 3000 });
>   // A second file opened 5 s later counts from its own start, not from the page's or the first's.
>   t.opened(2, 6000);
>   assert.deepEqual(t.mark(2, 'outline', 6200), { outline: 200 });
>   assert.deepEqual(t.get(1), { outline: 500, solid: 3000 });
> });
>
> test('a file the page did not open has no times', () => {
>   const t = new Timings();
>   assert.deepEqual(t.mark(7, 'outline', 1234), {});
>   assert.deepEqual(t.get(7), {});
>   t.opened(7, 100);
>   t.forget(7);
>   assert.deepEqual(t.mark(7, 'solid', 900), {});
> });
> ```
<!-- context:end -->

## Connections
- [[Timings]] - `imports` [EXTRACTED]
- [[ref_node_assert]] - `imports_from` [EXTRACTED]
- [[ref_node_test]] - `imports_from` [EXTRACTED]
- [[timing.ts]] - `imports_from` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240