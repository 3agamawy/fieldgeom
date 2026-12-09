---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 107"
location: "L110"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# unpack()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:110](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:110)

```text
// A pack of the service (apps/service/pack.h), without copying its numbers.
export function unpack(bytes: ArrayBuffer): Unpacked {
  const head = new Uint8Array(bytes, 0, 8);
  if (String.fromCharCode(...head.subarray(0, 4)) !== 'FGB1') throw new Error('not a result of the engine');
  const length = new DataView(bytes).getUint32(4, true);
  const header = JSON.parse(new TextDecoder().decode(new Uint8Array(bytes, 8, length))) as {
    meta: Record<string, unknown>;
    arrays: Record<string, { type: keyof typeof TYPES; offset: number; count: number }>;
  };
  const arrays: Record<string, Numbers> = {};
  for (const [name, a] of Object.entries(header.arrays)) {
    arrays[name] = new TYPES[a.type](bytes, 8 + length + a.offset, a.count);
  }
  return { meta: header.meta, arrays };
}
```
<!-- context:end -->

## Connections
- [[data.ts]] - `contains` [EXTRACTED]
- [[finished()]] - `calls` [EXTRACTED]
- [[look.test.ts]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107