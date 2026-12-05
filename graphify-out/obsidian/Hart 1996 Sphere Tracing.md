---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reference Rules and Papers"
location: "L1095"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reference_Rules_and_Papers
---

# Hart 1996: Sphere Tracing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Added by Claude
> **Hart. Sphere Tracing: A Geometric Method for the Antialiased Ray Tracing of Implicit Surfaces**
>
> - **Venue / year:** The Visual Computer 12 (1996), 527-545.
> - **Link:** https://doi.org/10.1007/s003710050084 (the open copy used is on a university course
>   page, see `sources.tsv`)
> - **File:** `Hart-1996-SphereTracing.pdf`, retrieved in the second pass.
> - **Status:** Skimmed (the definition of distance bounds, the rules for operations and
>   transformations, the primitive list).
> - **Phase it matters for:** Phase 1: P2 (distance-class rules) and P4 (ray casting for picking).
> - **Summary:** Defines a signed distance bound as a function whose magnitude never exceeds the
>   true distance, shows that dividing a function by a bound on its rate of change gives one, gives
>   the rules by which such bounds pass through union, intersection, complement and
>   transformations, and uses them to step along rays safely.
> - **What it means for our design:**
>   - It is the classical precedent for our LOWER BOUND class and for treating an UNKNOWN node with
>     a finite rate bound as usable after dividing by that bound. Its rules for union,
>     intersection, complement and difference agree with our table.
>   - One addition. Uniform scaling by a factor `s` keeps the class when the value is multiplied by
>     `s`. Our table had rigid transforms only. A uniform-scale transform is now listed in the
>     architecture as class-preserving.
>   - One caution. The cone distance it gives does not treat the region nearest the apex
>     separately, so there it is a bound and not the exact distance. Our cone kernel must handle
>     the apex region to declare EXACT, and the P2 kernel tests compare it with brute force.
>   - It does not track the two sides separately and has no certificate. The per-side classes and
>     the witness check remain our own derivation, with Bálint 2019 for offsets and Pei 2026 for
>     the idea of a certificate.
> - **Brief section 4:** No claim concerns it. It supports "min/max composition gives an exact zero
>   surface but only bounds elsewhere".
>

Open in VS Code: [docs/refs/READING_LIST.md:1095](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:1095)
<!-- context:end -->

## Connections
- [[Added by Claude (first pass)]] - `references` [EXTRACTED]
- [[Composition rules for distance classes union, intersection, difference, offset, sweep]] - `cites` [EXTRACTED]
- [[Distance classes (section 3.2) EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `cites` [EXTRACTED]
- [[Reference documents and reading rules (brief section 11)]] - `cites` [EXTRACTED]
- [[Resolved since the first pass Hasegawa, Kabaldin, Barbier, Hart, Saye]] - `references` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reference_Rules_and_Papers