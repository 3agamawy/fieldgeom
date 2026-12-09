---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 107"
location: "L111"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# ask()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:111](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:111)

```text
// ---------------------------------------------------------------------------- requests
async function ask(path: string, init?: RequestInit): Promise<Response> {
  let answer: Response;
  try {
    answer = await fetch('/api/v1/' + path, init);
  } catch (e) {
    if (init?.signal?.aborted) throw e;
    throw new Error('The viewer’s program does not answer. Start it again.');
  }
  if (answer.ok) return answer;
  let why = answer.status === 413 ? 'the file is too large' : 'status ' + answer.status;
  try {
    why = ((await answer.json()) as { error: string }).error;
  } catch { /* the status has to do */ }
  throw new Error(why);
}
```
<!-- context:end -->

## Connections
- [[data.ts]] - `contains` [EXTRACTED]
- [[finished()]] - `calls` [EXTRACTED]
- [[json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107