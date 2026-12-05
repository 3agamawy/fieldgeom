---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "View Page and Decisions"
location: "L126"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/View_Page_and_Decisions
---

# R1: a fault is reported at the instance where it is found; what depends on it reports step.unusable

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** One fault gives one message at the place to look

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R1 | **Who reports a fault: the instance where it is found. What depends on it reports `step.unusable`.** Error: something in a returned solid is wrong or missing, or the file is damaged. Warning: shape-like content that is not converted, or something suspicious. Info: a skip that is by design | One fault gives one message at the place to look, and the severity says whether the solid can be trus …

Open in VS Code: [docs/DECISIONS.md:126](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:126)

Groups it belongs to:

- Nothing is dropped or guessed: S8, N12 and R1 keep every fault and every unevaluated face visible: with [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]], [[N12 a face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume]], [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]]
<!-- context:end -->

## Connections
- [[Diagnostics]] - `rationale_for` [INFERRED]
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/View_Page_and_Decisions