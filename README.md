# Wallet10

**Open-source card wallet for BlackBerry 10** (Passport, Classic, Q10, Z30, ...).
Keep every loyalty card on your phone: scan the barcode once, show it at the till, track your points.
Later also: encrypted copies of your ID documents.

*Not related to the discontinued BlackBerry Wallet app.*

> Bug reports and ideas are welcome in English (Hungarian is fine too) via [Issues](../../issues/new/choose).

> **Status: early development (pre-alpha).** No installable `.bar` yet – see the [roadmap](docs/ROADMAP.md).

## Features

Planned for the first release (M1 – MVP):

- Add a card manually: name, card number, barcode type, colour
- Store cards locally on the device (SQLite, nothing leaves the phone)
- Show the card's barcode large and high-contrast (white background), ready to scan
- Barcode types: EAN-13, EAN-8, UPC-A, Code 128, Code 39, QR, or "number only"

Later milestones:

- Scan a card's barcode with the camera
- Points balance and transaction history, optional prompt after each use
- Custom colours, logos and photos of the physical card
- List and grid view, sorting, quick-barcode action and Active Frame
- Backup / restore to a file
- Optional preset programs per region (community maintained)
- Copies of ID documents (ID card, driving licence, passport, insurance card): photos and key fields, encrypted and behind an app lock

Magnetic-stripe-only cards cannot be supported – there is no way to emulate a stripe from a phone.

## Requirements

- BlackBerry 10 device with OS **10.3** or newer
- Development mode enabled for sideloading (until the app is distributed in a store)

## Install

Not released yet. When it is, signed `.bar` files will be attached to [GitHub Releases](../../releases)
and can be sideloaded e.g. with Sachesi, the BB10 Native SDK (`blackberry-deploy`) or any sideload tool.

## Build

The repository has two parts:

| Part | Path | Build | Runs on |
|---|---|---|---|
| Core logic (cards, barcode encoders, validation, backup format) | `core/` | CMake, any C++11 compiler | Desktop (CI) and BB10 |
| BB10 app (Cascades QML UI, camera, SQLite) | `app/` | BlackBerry 10 Native SDK 10.3 (Momentics / qmake) | BB10 only |

### Core + tests (Linux / macOS / Windows)

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

### BB10 app

See [docs/DEV_SETUP.md](docs/DEV_SETUP.md) and [app/README.md](app/README.md). You need the BlackBerry 10 Native SDK (API level 10.3.1.995) (Momentics IDE or command line tools) and a device in development mode.

## Documentation

- [Architecture](docs/ARCHITECTURE.md)
- [Roadmap and milestones](docs/ROADMAP.md)
- [Testing strategy](docs/TESTING.md)
- [Developer setup (BB10 SDK)](docs/DEV_SETUP.md)
- [Related projects and reuse](docs/RELATED_PROJECTS.md)
- [Architecture decision records](docs/adr/)
- [Contributing](CONTRIBUTING.md)

## Reporting bugs

Use [Issues → New issue](../../issues/new/choose) and pick the bug report template. Please include your device model and OS version (Settings → About).

## Credits

Inspired by the BlackBerry 10 era loyalty card apps. Wallet10 is an independent project with its own code and design;
it is not affiliated with any app, retailer or loyalty program. Program names and logos belong to their owners.

## License

[MIT](LICENSE). Third-party code: [doctest](https://github.com/doctest/doctest) (MIT, tests only).
