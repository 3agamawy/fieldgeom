---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 248"
location: "L296"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# CLOSED

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:296](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:296)

```text
// The reason to stop a job whose model is being closed: the service forgets the job with the model,
// and asking it to forget the job again would only be refused.
export const CLOSED = 'its file was closed';
```
<!-- context:end -->

## Connections
- [[data.ts]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248