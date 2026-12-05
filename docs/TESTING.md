# Testing strategy

The riskiest failures in a loyalty card app are silent: a barcode that *looks* right but does not scan, or data lost on upgrade.
The test strategy is built around catching those without needing a BB10 device for every change.

## Layers

| Layer | What | Where it runs | Gate |
|---|---|---|---|
| Unit (core) | Validation, encoders, backup format, repository contract | CI on every PR (`ctest`), doctest | Required |
| Compatibility | Core compiled with GCC 4.8 in C++11 mode (same as BB10 qcc) | CI | Required |
| Golden barcodes | Encoder output compared to reference module patterns from the standards / known-good generators (e.g. EAN-13 `4006381333931`) | CI | Required |
| Repository contract | One test suite run against every `CardRepository` implementation (in-memory in CI, SQL on device) | CI + device | Required for in-memory |
| On-device smoke | Install `.bar`, add card, restart app, show barcode | Passport, manual checklist in the PR | Required for `app/` changes |
| Real scanner | Show barcode at real tills / with a second phone's scanner app | Manual, before each release | Release gate |

## Rules

- Every bug fix to core starts with a failing test.
- Encoder tests must check full module patterns, not only lengths.
- Tests must not depend on locale, time zone or current time (inject timestamps).
- `app/` changes that cannot be tested in CI must list the manual steps performed in the PR description.

## Manual on-device checklist (M1)

1. Fresh install launches without error.
2. Add an EAN-13 card, a Code 128 card and a QR card.
3. Close the app (swipe away) and reopen: cards still there.
4. Open each barcode page; scan with a phone scanner app (and at a till when possible).
5. Edit a card, delete a card.
6. Check layout on 1440×1440 (Passport); if available also 720×720 and 720×1280.
