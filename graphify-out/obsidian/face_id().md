---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 32"
location: "L89"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_32
---

# face_id()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:89](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:89)

```python
def face_id(patch):
    """The four numbers of provenance records: role, op_id, parent_a, parent_b.

    `patch` is one record or an array of them (uint64). For a face of today, op_id is the node
    that owns the surface, parent_a the node's own face number and parent_b its placement.
    """
    bits = np.asarray(patch, dtype=np.uint64)
    return (
        (bits >> np.uint64(56)).astype(np.uint8),
        (bits >> np.uint64(36)) & np.uint64(0xFFFFF),
        ((bits >> np.uint64(18)) & np.uint64(0x3FFFF)).astype(np.uint32),
        (bits & np.uint64(0x3FFFF)).astype(np.uint32),
    )
```
<!-- context:end -->

## Connections
- [[The four numbers of provenance records role, op_id, parent_a, parent_b.…]] - `rationale_for` [EXTRACTED]
- [[__init__.py]] - `contains` [EXTRACTED]
- [[numpy]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_32