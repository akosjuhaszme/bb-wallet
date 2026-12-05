# Roadmap

Milestones are tracked as GitHub milestones; every task is an issue. Items marked 🤖 are written so that a coding agent
(GitHub Copilot) can implement them without a BB10 device; 🧑‍💻 items need the BB10 SDK and/or a real device.

## M1 – MVP: add a card, show its barcode

Definition of done: on the Passport I can add a card by typing its number, it survives an app restart, and a till scanner reads the barcode from the screen.

| # | Task | Who |
|---|---|---|
| 1 | Card validation (required fields, per-format character sets and lengths, EAN/UPC check digits) | 🤖 |
| 2 | `BarcodeMatrix` + EAN-13 / EAN-8 / UPC-A encoders | 🤖 |
| 3 | Code 128 encoder (automatic subset B/C selection) | 🤖 |
| 4 | Code 39 encoder | 🤖 |
| 5 | QR encoder (vendor Nayuki qrcodegen) | 🤖 |
| 6 | `CardRepository` port + in-memory implementation | 🤖 |
| 7 | CI: compile core with GCC 4.8 to catch non-BB10-compatible C++ | 🤖 |
| 8 | Cascades app skeleton (`bar-descriptor.xml`, `.pro` including `core.pri`, `NavigationPane`, empty list page) | 🤖 writes, 🧑‍💻 builds |
| 9 | `SqlCardRepository` (QtSql, schema v1, migrations) | 🤖 writes, 🧑‍💻 tests on device |
| 10 | Card list page + add/edit card page | 🤖 writes, 🧑‍💻 tests on device |
| 11 | Barcode page: render `BarcodeMatrix` to `bb::ImageData`, full screen, rotate for 1-D codes | 🤖 writes, 🧑‍💻 tests on device |
| 12 | Set up BB10 Native SDK + debug token on the dev PC, first sideload | 🧑‍💻 |
| 13 | Real-world scanner test (at least 3 shops) and release `v0.1.0` | 🧑‍💻 |

## M2 – Scanning and points

Camera scanning with `BarcodeDetector`, points balance with transaction history, "prompt after use" setting, delete with undo, sort by name / most used.

## M3 – Personalisation

Custom colours and accent colour, logo and photos (front/back) per card, grid view with configurable columns, Hungarian translation, Active Frame with favourite card, "Quick barcode" action.

## M4 – Data safety and distribution

Backup / restore (versioned JSON, see architecture), import from CSV, release signing and distribution research (e.g. community app stores), optional community-maintained preset programs per region (HU first).

## M5 – Documents (encrypted)

Store copies of personal documents (ID card, driving licence, passport, health insurance card): front/back photos and key fields (number, expiry, issuing country), with expiry reminders.
Because this is sensitive personal data, M5 starts with a security design (ADR) and requires:
- App lock (password / PIN) before documents are shown; auto-lock on minimise and timeout.
- Encryption at rest for document fields and photos (key derived from the password, e.g. PBKDF2-HMAC-SHA256 + AES-256-GCM via a vetted library – no home-made crypto).
- Documents excluded from unencrypted backups; screenshots discouraged in the UI.
- Clear disclaimer: a copy is not a legal replacement of the document.
