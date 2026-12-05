# BB10 app (Cascades)

This minimal Cascades app targets the **BlackBerry 10 Native SDK 10.3.1.995** and compiles the shared core through
`../core/core.pri`.

## Command-line build and package

Run these commands from a Native SDK shell configured for the 10.3.1 target:

```sh
cd app
qmake wallet10.pro
make
blackberry-nativepackager -package Wallet10.bar bar-descriptor.xml \
    -devMode -debugToken /path/to/debug_token.bar
```

Replace `/path/to/debug_token.bar` with the debug token installed for the development device. The device must be in
Development Mode. The resulting `Wallet10.bar` can be deployed with `blackberry-deploy`.

The corresponding build and package steps on a Windows SDK shell are:

```bat
cd app
qmake wallet10.pro
make
blackberry-nativepackager -package Wallet10.bar bar-descriptor.xml -devMode -debugToken C:\path\to\debug_token.bar
```

## References and verification

- [BlackBerry Cascades Hello Cascades sample](https://github.com/blackberry/Cascades-Samples/tree/master/hellocascades) demonstrates the `Application`, `QmlDocument`, and `AbstractPane` startup pattern.
- [BlackBerry Cascades Barcode Reader sample](https://github.com/blackberry/Cascades-Samples/tree/master/barcodereader) demonstrates the corresponding project and descriptor structure; this app omits its camera permission and multimedia library.
- [Application](https://developer.blackberry.com/native/reference/cascades/bb__cascades__application.html), [QmlDocument](https://developer.blackberry.com/native/reference/cascades/bb__cascades__qmldocument.html), and [AbstractPane](https://developer.blackberry.com/native/reference/cascades/bb__cascades__abstractpane.html) API references document the C++ startup classes.
- [NavigationPane](https://developer.blackberry.com/native/reference/cascades/bb__cascades__navigationpane.html), [Page](https://developer.blackberry.com/native/reference/cascades/bb__cascades__page.html), [TitleBar](https://developer.blackberry.com/native/reference/cascades/bb__cascades__titlebar.html), [Label](https://developer.blackberry.com/native/reference/cascades/bb__cascades__label.html), and [ActionItem](https://developer.blackberry.com/native/reference/cascades/bb__cascades__actionitem.html) API references cover the QML controls.
- [ImageData](https://developer.blackberry.com/native/reference/cascades/bb__imagedata.html) and [Image](https://developer.blackberry.com/native/reference/cascades/bb__cascades__image.html) API references cover barcode pixel data and the Cascades image value.

The Native SDK and a BB10 device are not available in CI, and the archived API reference pages could not be fetched during
implementation. The qmake build, package command, installation, and rendering on Passport, Classic, and Z-series hardware
still need to be verified manually against the installed 10.3.1 SDK. No device-specific APIs beyond Cascades 10.3.1
(QML import 1.4) are used.

For barcode rendering, build and install the app, open **Show sample barcode**, and verify the EAN-13 code and number are
centred on a white page and scan successfully. Repeat in portrait orientation and confirm the 1-D modules remain sharp
and use the longer screen axis.
