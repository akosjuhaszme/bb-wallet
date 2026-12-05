# Related projects and reuse

Surveyed 2026-12-05. Licence decides *how* we can reuse: this repo is MIT, so we can copy MIT/Apache-2.0 code (keeping notices),
but only learn from / interoperate with GPL code.

| Project | Licence | What we take |
|---|---|---|
| [blackberry/Cascades-Samples](https://github.com/blackberry/Cascades-Samples) – `barcodereader`, `custombarcodescanner`, `custombarcodeinvoker`, `hellocascades` | Apache-2.0 | Official reference for the app skeleton (`.pro`, `bar-descriptor.xml`, `config.pri`) and for camera barcode scanning with `BarcodeDetector` (M2). Code may be adapted; keep the Apache-2.0 notice in adapted files. |
| [blackberry/Cascades-Community-Samples](https://github.com/blackberry/Cascades-Community-Samples) – `SimpleSQL`, `AESCryptoDemo`, `PasswordSample`, `TimerInActiveFrame`, `HelloSceneCover` | per-sample LICENSE (mostly Apache-2.0) | Patterns for SQLite access (M1), encryption and password handling (M5), Active Frame (M3). |
| [nayuki/QR-Code-generator](https://github.com/nayuki/QR-Code-generator) | MIT | QR encoder (#6), vendored. |
| [doctest](https://github.com/doctest/doctest) | MIT | Unit-test framework (already vendored). |
| [CatimaLoyalty/Android](https://github.com/CatimaLoyalty/Android) (successor of Loyalty Card Locker) | GPL-3.0 | **No code.** Interoperability only: import Catima's export format so Android users can move their cards over (M4). Useful as a feature/UX reference for a modern loyalty card app. |
| [sw7ft/BerryBridge](https://github.com/sw7ft/BerryBridge) | MIT | Desktop tool to install `.bar` files on a dev-mode device over Wi-Fi – an alternative to Momentics for testers. Mention in install docs. |
| [sw7ft/BerryCore](https://github.com/sw7ft/BerryCore) | various | On-device QNX userland (Term49, `qpkg`, GCC 9 for QNX 8). Not needed for the app; possible way to run core unit tests on the Passport itself. |
| [LianglRen/bb10-native-tools](https://github.com/LianglRen/bb10-native-tools) | see repo | Same idea as BerryCore's GCC: build tools for the device. |

Nothing suitable was found for an existing open-source BB10 loyalty card app or a ready-made BB10 barcode *generator*, so encoders stay in `core/`.
