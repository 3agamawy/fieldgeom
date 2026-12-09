---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 107"
location: "L163"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# finished()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:163](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:163)

```text
// Follows a job, takes its result, and has the service forget it. Null: it was cancelled, here by
// `signal` or with its model.
export async function finished(started: Promise<{ id: number }>, signal: AbortSignal,
                               report?: (p: Progress) => void): Promise<Unpacked | null> {
  const { id } = await started;
  try {
    for (let wait = 15; !signal.aborted; wait = Math.min(150, wait * 1.5)) {
      const job = (await api.state()).jobs.find((x) => x.id === id);
      if (!job || job.state === 'cancelled') return null;
      if (job.state === 'failed') throw new Error(job.failure);
      if (job.state === 'succeeded') {
        const bytes = await (await ask(`jobs/${id}/result`)).arrayBuffer();
        return signal.aborted ? null : unpack(bytes);
      }
      report?.(job);
      await pause(wait);
    }
    return null;
  } finally {
    api.drop(id).catch(() => undefined);  // gone already, with its model
  }
}
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `calls` [EXTRACTED]
- [[ask()]] - `calls` [EXTRACTED]
- [[data.ts]] - `contains` [EXTRACTED]
- [[drawingOf()]] - `calls` [EXTRACTED]
- [[pause()]] - `calls` [EXTRACTED]
- [[unpack()]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107