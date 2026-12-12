---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 252"
location: "L373"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# runCheck()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:373](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:373)

```text
  const runCheck = (request: DfmRequest) => {
    stopCheck.current?.abort();
    const stop = (stopCheck.current = new AbortController());
    setChecking({ state: 'running', stage: 'starting', fraction: 0, failure: '' });
    finished(api.dfm(model, request), stop.signal, setChecking).then(async (r) => {
      if (!r || stop.signal.aborted) return;
      await learn();
      setCheck({ answer: r.meta.dfm as Check['answer'], faces: r.arrays.patch ?? [], madeOn: r.meta.made_on as number });
    }).catch((e) => { if (!stop.signal.aborted) wrong(e); }).finally(() => { if (stopCheck.current === stop) setChecking(null); });
  };
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `contains` [EXTRACTED]
- [[finished()]] - `calls` [EXTRACTED]
- [[learn()]] - `calls` [EXTRACTED]
- [[wrong()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252