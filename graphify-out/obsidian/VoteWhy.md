---
source_file: "bench/speed_check.cpp"
type: "code"
community: "Community 213"
location: "L131"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_213
---

# VoteWhy

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[speed_check.cpp]] · [bench/speed_check.cpp:131](vscode://file/C:/Users/3agamawy/fieldgeom/bench/speed_check.cpp:131)

```cpp
// Why the votes of the nearest face that could not tell could not: what the piece of its boundary
// nearest to the foot is.
enum VoteWhy { kVoteBox, kVoteFoot, kVoteCorner, kVoteLink, kVoteLine, kVoteArc, kVoteWhys };
```
<!-- context:end -->

## Connections
- [[kVoteArc]] - `case_of` [EXTRACTED]
- [[kVoteBox]] - `case_of` [EXTRACTED]
- [[kVoteCorner]] - `case_of` [EXTRACTED]
- [[kVoteFoot]] - `case_of` [EXTRACTED]
- [[kVoteLine]] - `case_of` [EXTRACTED]
- [[kVoteLink]] - `case_of` [EXTRACTED]
- [[kVoteWhys]] - `case_of` [EXTRACTED]
- [[speed_check.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_213