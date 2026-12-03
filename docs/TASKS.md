# Task list

Status of the work authorized by `PROJECT_BRIEF.md` sections 0, 9 and 10.
Legend: `[x]` done, `[~]` in progress, `[ ]` not started, `[!]` blocked or needs the user.

**Current state (2026-12-03): stopped at the approval gate.** Everything the brief authorized
before approval is done. Nothing further starts until `docs/ARCHITECTURE.md` and `docs/specs/M1.md`
are approved.

## Section 0 - first actions

- [x] 0a. Git repository and `.gitignore`
- [x] 0b. Brief saved verbatim to `docs/PROJECT_BRIEF.md`; `CLAUDE.md` written
- [x] 0c. `docs/ENVIRONMENT.md`
- [x] 0d. Reference documents gathered and read

## Section 9 - deliverables, in order

- [x] 1. `docs/ENVIRONMENT.md`
- [x] 2. `docs/refs/READING_LIST.md`, `docs/refs/MISSING.md`, downloaded PDFs (local only).
  7 priority-A papers read, 24 of the 26 priority-B documents skimmed, 3 of the papers expected to be local
  found and skimmed, 9 papers added (4 skimmed, 5 not read). 2 listed documents and 2 expected
  papers could not be retrieved
- [x] 3. `docs/ARCHITECTURE.md` (with the "CAD readiness" section)
- [x] 4. `docs/specs/M0.md`, `docs/specs/M1.md`, `docs/specs/TEST_PLAN.md`
- [x] 5. Tooling choices in `docs/DECISIONS.md`
- [x] 6. `docs/OPEN_QUESTIONS.md`
- [x] 7. M0 built: CMake skeleton, test runner, empty benchmark harness, passing tests
  (measured outcome in `docs/specs/M0.md`)
- [x] 8. M0 committed. Stopped at the approval gate

## Approval gate

- [!] Approve `docs/ARCHITECTURE.md` (questions A1, A3 in `OPEN_QUESTIONS.md`)
- [!] Approve the M1 pass criteria in `docs/specs/M1.md` (question A2)
- [!] Confirm name, location and dependencies (questions A4, A5)

## Next, after approval

- [ ] M1: tests first, then implementation, then a report with every measured number
