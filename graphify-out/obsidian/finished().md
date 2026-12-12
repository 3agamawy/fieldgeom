---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 248"
location: "L301"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# finished()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:301](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:301)

```text
// Follows a job, takes its result, and has the service forget it. Null: it was cancelled, here by
// `signal` or with its model. With `keep` a finished job stays with the service until its model is
// closed, so that a reload of the page finds its result.
export async function finished(started: Promise<{ id: number }>, signal: AbortSignal,
                               report?: (p: Progress) => void, keep = false): Promise<Unpacked | null> {
  const { id } = await started;
  let done = false;
  let gone = false;
  try {
    for (let wait = 15; !signal.aborted; wait = Math.min(150, wait * 1.5)) {
      const job = (await api.state()).jobs.find((x) => x.id === id);
      gone = !job;
      if (!job || job.state === 'cancelled') return null;
      if (job.state === 'failed') throw new Error(job.failure);
      if (job.state === 'succeeded') {
        const bytes = await (await ask(`jobs/${id}/result`)).arrayBuffer();
        done = !signal.aborted;
        return signal.aborted ? null : unpack(bytes);
      }
      report?.(job);
      await pause(wait);
    }
    return null;
  } finally {
    gone ||= signal.aborted && signal.reason === CLOSED;
    // It may still be gone already, with its model closed in another tab.
    if (!(keep && done) && !gone) api.drop(id).catch(() => undefined);
  }
}
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `calls` [EXTRACTED]
- [[ask()_3]] - `calls` [EXTRACTED]
- [[data.ts]] - `contains` [EXTRACTED]
- [[drawingOf()]] - `calls` [EXTRACTED]
- [[pause()_1]] - `calls` [EXTRACTED]
- [[runCheck()]] - `calls` [EXTRACTED]
- [[unpack()]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248