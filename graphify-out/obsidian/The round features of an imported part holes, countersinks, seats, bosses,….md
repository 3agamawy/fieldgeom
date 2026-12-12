---
source_file: "python/fieldgeom/__init__.py"
type: "rationale"
community: "Community 188"
location: "L146"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_188
---

# The round features of an imported part: holes, countersinks, seats, bosses,…

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[__init__.py|python/fieldgeom/__init__.py]] · [python/fieldgeom/__init__.py:146-157](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:146)

```python
        """The round features of an imported part: holes, countersinks, seats, bosses, cones and
        round walls, each `recognized`, `ambiguous` or `unsupported` with its reason. The list is
        the engine's own, the one `fg features --json` prints under "round". A design has no
        imported solid, and so an empty list."""
        text = c.create_string_buffer(_ROOM)
        length = _lib.fg_round_features(self._handle, text, _ROOM)
        if length >= _ROOM:
            text = c.create_string_buffer(length + 1)
            length = _lib.fg_round_features(self._handle, text, length + 1)
        if length < 0:
            raise Error(_said(text))
        return json.loads(_said(text))
```
<!-- context:end -->

## Connections
- [[dot-round_features()_1]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_188