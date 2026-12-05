# ADR-0001: Build a native BlackBerry 10 Cascades app

- Status: accepted (2026-12-05)
- Deciders: @akosjuhaszme

## Context
The project's purpose is to keep using a (rooted) BlackBerry Passport as an everyday phone and to publish open-source native `.bar` apps for BB10.
Alternatives were an Android app running in the BB10 Android runtime (4.3), or a web/PWA app.

## Decision
Write a native BB10 app with Cascades (QML + C++, Qt 4.8) using the BB10 Native SDK 10.3.

## Consequences
- + Native look and feel, keyboard shortcuts on the Passport, Active Frames, direct camera barcode detection.
- + Fits the project's goal and the wider BB10 community.
- − The SDK is frozen and not available in CI; app code can only be built on a developer machine. Mitigated by ADR-0002.
- − Coding agents cannot run the UI; UI work needs on-device verification by a human.
