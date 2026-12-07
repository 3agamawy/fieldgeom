---
source_file: "bench/speed_check.cpp"
type: "code"
community: "Community 213"
location: "L130"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_213
---

# kVoteCorner

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[speed_check.cpp]] · [bench/speed_check.cpp:130](vscode://file/C:/Users/3agamawy/fieldgeom/bench/speed_check.cpp:130)

```cpp
// Why the votes of the nearest face that could not tell could not: what the piece of its boundary
// nearest to the foot is.
enum VoteWhy { kVoteBox, kVoteFoot, kVoteCorner, kVoteLink, kVoteLine, kVoteArc, kVoteWhys };
```
<!-- context:end -->

## Connections
- [[VoteWhy]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_213