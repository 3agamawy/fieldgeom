# Task list

Status of the work authorized by `PROJECT_BRIEF.md` sections 0, 9 and 10.
Legend: `[x]` done, `[~]` in progress, `[ ]` not started, `[!]` blocked or needs the user.

## Section 0 - first actions

- [x] 0a. Git repository and `.gitignore`
- [x] 0b. Brief saved verbatim to `docs/PROJECT_BRIEF.md`; `CLAUDE.md` written
- [~] 0c. `docs/ENVIRONMENT.md`
- [ ] 0d. Gather and read the reference documents

## Section 9 - deliverables, in order

- [~] 1. `docs/ENVIRONMENT.md`
- [ ] 2. `docs/refs/READING_LIST.md`, `docs/refs/MISSING.md`, downloaded PDFs (local only)
- [ ] 3. `docs/ARCHITECTURE.md` (with the "CAD readiness" section)
- [ ] 4. M0 and M1 specifications and the test plan (`docs/specs/`)
- [ ] 5. Tooling choices in `docs/DECISIONS.md`
- [ ] 6. `docs/OPEN_QUESTIONS.md`
- [ ] 7. Build M0 (CMake skeleton, test runner, empty benchmark harness, one trivial passing test)
- [ ] 8. Commit M0 and stop at the approval gate

## Approval gate

M1 implementation does not start until the user approves `docs/ARCHITECTURE.md` and
`docs/specs/M1.md`.
