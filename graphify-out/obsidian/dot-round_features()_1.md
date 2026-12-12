---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 188"
location: "L145"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_188
---

# .round_features()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:145](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:145)

```python
    def round_features(self) -> dict:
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
- [[23. Round features recognised on an imported part]] - `references` [INFERRED]
- [[Scene_3]] - `method` [EXTRACTED]
- [[The round features of an imported part holes, countersinks, seats, bosses,…]] - `rationale_for` [EXTRACTED]
- [[_said()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_188