# REST in Pawn

*Forked from [ErikMinekus/sm-ripext](https://github.com) and maintained by the Radioactive Gaming Clan with updated networking, TLS, and JSON dependencies.*

A high-performance, asynchronous SourceMod C++ extension that provides HTTP/HTTPS REST client and JSON manipulation APIs for SourcePawn plugins without blocking the main game server thread.

## Features

- **Asynchronous HTTP/HTTPS Client:** Executes non-blocking `GET`, `POST`, `PUT`, `PATCH`, and `DELETE` requests on a dedicated `worker thread so network latency never stalls server frames.
- **Modern TLS 1.3 & HTTP/2 Support:** Supports modern root certificate bundles, SNI, HTTP/2 multiplexing, and Basic authentication.
- **Streaming File Transfers & Form Data:** Supports direct asynchronous file uploads/downloads and URL-encoded form submissions without loading large payloads into SourcePawn memory.
- **Native JSON Parsing & Serialization:** Supports nested objects, arrays, 64-bit integers, booleans, floats, strings, and file/string serialization.
- **32-bit & 64-bit Architecture Support:** Pre-configured AMBuild targets for both 32-bit and 64-bit SRCDS environments.

## Bundled Dependencies

| Library | Version | Repository | Purpose |
| :--- | :--- | :--- | :--- |
| **libcurl** | `8.11.1` | [curl/curl](https://github.com/curl/curl) | HTTP/HTTPS transfer engine |
| **mbedTLS** | `3.6.2` (LTS) | [Mbed-TLS/mbedtls](https://github.com/Mbed-TLS/mbedtls) | TLS 1.2 / TLS 1.3 cryptographic backend |
| **libuv** | `1.49.2` | [libuv/libuv](https://github.com/libuv/libuv) | Asynchronous event loop and worker thread scheduling |
| **nghttp2** | `1.64.0` | [nghttp2/nghttp2](https://github.com/nghttp2/nghttp2) | HTTP/2 framing and multiplexing |
| **Jansson** | `2.14.1` | [akheron/jansson](https://github.com/akheron/jansson) | JSON parser and serializer |
| **zlib** | `1.3.1` | [madler/zlib](https://github.com/madler/zlib) | HTTP response decompression (`gzip` / `deflate`) |

## Requirements

- **Game:** Team Fortress 2 (or compatible Source engine game)
- **SourceMod:** 1.12 or newer (32-bit or 64-bit)

## Server Hibernation

**Note:** On games that support server hibernation (such as TF2 and CS:GO), SourceMod's `OnGameFrame` hook stops ticking while the server is hibernating with zero players connected. Because `sm-ripext` polls its `libuv` completion queue on game frames, HTTP request callbacks will remain queued until either a player joins or hibernation is disabled.

If your plugins send HTTP requests while the server is empty (e.g., server status heartbeats, Discord logging on map load, or RCON-triggered API calls), set the following ConVar in your `cfg/server.cfg`:
```cfg
sv_hibernate_when_empty 0
```

## Installation

1. Download the latest release archive from the [Releases](https://github.com/Radioactive-Gaming/sm-ripext/releases) page.
2. Extract the `addons/` folder directly into your game server's mod directory (e.g., `tf/addons/`):
   - **32-bit servers:** `addons/sourcemod/extensions/rip.ext.so`
   - **64-bit servers:** `addons/sourcemod/extensions/x64/rip.ext.so`
   - **TLS Root Certificates:** `addons/sourcemod/configs/ripext/ca-bundle.crt`
3. Restart your server or load the extension via server console:
   ```text
   sm exts load rip
   ```
4. Verify the extension loaded cleanly:
   ```text
   sm exts list
   ```

## Example Usage (SourcePawn)

```sourcepawn
#include <sourcemod>
#include <ripext>

public void OnPluginStart()
{
    HTTPRequest request = new HTTPRequest("https://httpbin.org");
    request.SetHeader("Accept", "application/json");
    request.AppendQueryParam("version", "1");

    JSONObject payload = new JSONObject();
    payload.SetString("server", "Radioactive-Gaming");
    payload.SetInt("players", GetClientCount(true));

    request.Post(payload, OnRequestComplete);
    delete payload;
}

void OnRequestComplete(HTTPResponse response, any value, const char[] error)
{
    if (response == null)
    {
        LogError("HTTP request failed: %s", error);
        return;
    }

    PrintToServer("HTTP Status: %d", response.Status);

    JSONObject data = view_as<JSONObject>(response.Data);
    if (data != null)
    {
        char origin[64];
        data.GetString("origin", origin, sizeof(origin));
        PrintToServer("Origin IP: %s", origin);
    }
}
```

## Compiling from Source

It is recommended to configure a Python virtual environment for building extensions. If you do, then make sure that you update which Python binary you use to configure and build.

### Prerequisites
- Python 3 with [AMBuild](https://github.com) installed (`pip install git+https://github.com`)
- GCC / G++ (with `gcc-multilib` and `g++-multilib` on Linux if compiling 32-bit targets) or MSVC Build Tools on Windows
- Local checkouts of [SourceMod](https://github.com) (`--recursive`), [Metamod:Source](https://github.com), and the target [HL2SDK](https://github.com)

### Build Steps (Linux)
```bash
git clone https://github.com/Radioactive-Gaming/sm-ripext
cd sm-ripext
mkdir build && cd build

# Download Mozilla's CA certificate bundle for packaging
curl -L https://curl.se -o ca-bundle.crt

# Configure AMBuild
CC="gcc -std=gnu17 -Wno-error=discarded-qualifiers" CXX="g++" /path/to/venv/bin/python3 ../configure.py \
  --sm-path=/path/to/sourcemod \
  --mms-path=/path/to/metamod-source \
  --hl2sdk-root=/path/to/sdks \
  --sdks=tf2 \
  --targets=x86,x86_64 \
  --enable-optimize

# Compile
/path/to/venv/bin/ambuild
```

Compiled binaries and packaged files will be output to `build/package/addons/sourcemod/`.

## Verification & Testing

| Test Case | Steps | Expected Result |
| :--- | :--- | :--- |
| **Extension Load** | Run `sm exts load rip` and `sm exts info <id>` in server console. | Extension loads with status `RUNNING` and zero symbol or dependency errors. |
| **HTTPS & TLS 1.3 Verification** | Send an `HTTPRequest` to a TLS 1.3 HTTPS endpoint (e.g., Discord webhook or modern REST API) with valid `ca-bundle.crt`. | Request succeeds (`HTTPStatus_OK` / `200`) with valid certificate verification; fails cleanly if `ca-bundle.crt` is missing or invalid. |
| **Async Non-Blocking Load** | Dispatch 20+ concurrent `HTTPRequest` calls while players are active on the server. | Worker thread processes requests concurrently with zero server frame spikes (`sv` / `var` stability). |
| **JSON Parsing & 64-bit Integers** | Parse a JSON response containing nested objects, arrays, UTF-8 strings, and 64-bit SteamID integers via `JSONObject.GetInt64`. | Values deserialize accurately without truncation or handle leaks (`sm_dump_handles`). |
| **File Upload & Download** | Execute `HTTPRequest.DownloadFile` and `HTTPRequest.UploadFile` on an existing path and an unwritable path. | Valid paths transfer cleanly without blocking; invalid/unwritable paths invoke the callback with an error message instead of crashing. |

## Credits & Authors

- **Original Author:** [ErikMinekus](https://github.com) (`sm-ripext`)
- **Maintainers:** [Radioactive-Gaming](https://github.com)
  - TheOGCaptainUndies

## License

Licensed under the [GNU General Public License v3.0](COPYING).
