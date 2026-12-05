# Developer setup (BB10 Native SDK, Windows)

BlackBerry shut down its developer servers on 2022-01-04, so the Momentics IDE can no longer download API levels.
This guide installs everything **offline** on a Windows PC. Based on a community write-up originally published at
sizeof.cat ("BlackBerry 10 development in 2022", now offline) and the files preserved on the Internet Archive.

> The newest API level that is still available is **10.3.1.995** (10.3.3.3204 is lost). Apps built against 10.3.1
> run on 10.3.3 devices such as a Passport on 10.3.3.3216. Do not use newer APIs than 10.3.1 in `app/`.

## 1. Download (Internet Archive item `bbdevtools`)

From <https://archive.org/details/bbdevtools>:

| File | Size | Purpose |
|---|---|---|
| `momentics-2.1.2-201503050937.win32.x86_64.setup_2.exe` | ~373 MB | Momentics IDE 2.1.2 (64-bit Windows) |
| `bbndk.win32.tools.10.3.1.12.zip` | ~291 MB | Host tools (qcc, qmake, packager) → `host_10_3_1_12` |
| `bbndk.win32.libraries.10.3.1.995.zip` | ~1.5 GB | Target libraries and headers → `target_10_3_1_995` |
| `bbndk.win32.cshost.10.3.1.995.zip` | ~20 MB | merged into target |
| `bbndk.win32.documents.10.3.1.995.zip` | ~31 MB | API docs, merged into target |
| `bbndk.win32.qconfigmk.10.3.1.995.zip` | ~5 KB | merged into target |
| `bbndk.win32.samples.10.3.1.995.zip` | ~100 KB | samples, merged into target |

Record the SHA-256 of each file you used in this table (`Get-FileHash <file>` in PowerShell) so others can verify their copies.
An alternative mirror is <https://archive.org/download/native-SDK-for-blackberry10/>.

## 2. Unpack the API level

1. Create `C:\bbndk_api\`.
2. Extract `bbndk.win32.tools.10.3.1.12.zip` there → `C:\bbndk_api\host_10_3_1_12\`.
3. Extract `bbndk.win32.libraries.10.3.1.995.zip` there → `C:\bbndk_api\target_10_3_1_995\`.
4. Extract the `cshost`, `documents`, `qconfigmk` and `samples` zips into `C:\bbndk_api\` as well; their contents merge into `target_10_3_1_995`.

## 3. Install Momentics

1. Run the Momentics setup, keep the destination `C:\bbndk`.
2. Start Momentics → **Help → Update API Levels… → Custom → Add New Custom SDK**.
3. Use the *Browse* buttons: Target path `C:\bbndk_api\target_10_3_1_995\`, Host path `C:\bbndk_api\host_10_3_1_12\`. The version should fill in as `10.3.1.995`. Finish.
4. Smoke test: create a Cascades sample project and build it for *Device – Debug*.

## 4. Device: deploy without BlackBerry's signing servers

Debug tokens can no longer be requested from BlackBerry. Options known to the community (to be verified – see issue #12):

- **Rooted device + patched Momentics plugins** (community `momentics-plugins.zip`, unofficial binaries – this project does not redistribute them):
  1. Close Momentics and back up `C:\bbndk\plugins`.
  2. Copy the four JARs into `C:\bbndk\plugins` (they replace the stock BlackBerry tools plugins). Known-good SHA-256:

     | File | SHA-256 |
     |---|---|
     | `com.qnx.tools.bbt.core_3.5.0.v201502232117.jar` | `2940e1eb43d5f2e9bb9e55bd17cd9119dd6dbbc70ea92f438aa6bd4ece847495` |
     | `com.qnx.tools.bbt.ui_3.2.0.v201502231658.jar` | `7cb8944c910d9ac9fc6e3c235473f862529c6fa3f5bb684d987f7b87b5be8288` |
     | `com.qnx.tools.ide.bbt.target.ui_1.0.0.v201409121605.jar` | `64ee0302a87bd586b7f7a85b6edca3432bf70196ab62a602c72f3d57481c83d7` |
     | `com.qnx.tools.ide.bbt.ui_1.0.0.v201502172226.jar` | `44694cb5c808a22763ad070fb33a57e045452716bc1f89f861b1b6e2bce75643` |

  3. Restart Momentics and pair the device as usual; at the BlackBerry ID login step just click **Finish** (no account needed).
  4. If it complains about missing debug symbols / API level mismatch (SDK 10.3.1 vs device 10.3.3): *Preferences → BlackBerry → Targets → Ignore API Level mismatch when launching an app*.
- Command line deploy of a development-mode package with `blackberry-deploy` (from the host tools) to a device in Development Mode.

Document what actually worked on the Passport (SQW100-4, OS 10.3.3.3216) in issue #12 and update this section.

## 5. Build this repository

```bat
C:\bbndk\bbndk-env_10_3_1_995.bat   :: or the env script Momentics created for the custom API level
cd app
qmake wallet10.pro
make
```

Exact packaging and deploy commands will be added with the app skeleton (#7).
