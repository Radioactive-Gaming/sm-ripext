# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com), and this project adheres to [Semantic Versioning](https://semver.org).

## 1.4.0 - 2026-12-11

### Changed
- **Upgraded `libcurl`** from `7.75.0` to `8.11.1` to resolve accumulated HTTP/2, TLS, and redirect security vulnerabilities.
- **Upgraded `mbedTLS`** from `2.25.0` to `3.6.2 LTS` for full TLS 1.3 support and modern cryptographic cipher suites.
- **Upgraded `libuv`** from `1.41.0` to `1.49.2` for improved asynchronous event loop stability on modern Linux kernels.
- **Upgraded `nghttp2`** from `1.43.0` to `1.64.0`.
- **Upgraded `Jansson`** from `2.13.1` to `2.14.1`.
- **Upgraded `zlib`** from `1.2.11` to `1.3.1` (resolving CVE-2018-25032 and CVE-2022-37434).
- Updated AMBuild scripts (`curl`, `mbedtls`, `libuv`, `nghttp2`, `jansson`) and `curl_config-linux.h` to compile cleanly with GCC 15+ and glibc 2.43+ across both `x86` and `x86_64` targets.

---

## Upstream History (`ErikMinekus/sm-ripext`)

### 1.3.2 - 2025-07-20
- **Added** request body size to cURL options (thanks `@CrazyHackGUT`).
- **Added** support for retrieving JSON integers as floats (thanks `@Wend4r`).
- **Improved** access rights for SourceMod handle types.
- **Improved** error reporting by showing the underlying error code when a handle cannot be created.

### 1.3.1 - 2021-08-22
- **Fixed** typo in the default `Content-Type` header (thanks `@ZakharYA`).

### 1.3.0 - 2021-06-06
- **Added** `HTTPRequest` methodmap as the primary replacement for the deprecated `HTTPClient` API.
- **Added** `HTTPRequest.AppendQueryParam` to append URL-encoded query parameters.
- **Added** `HTTPRequest.SetBasicAuth` for HTTP Basic authentication credentials.
- **Added** `HTTPRequest.MaxRedirects` to configure the maximum number of redirects to follow.
- **Added** `HTTPRequest.AppendFormParam` and `HTTPRequest.PostForm` for `application/x-www-form-urlencoded` form submissions.
- **Added** support for user-defined `Accept` and `Content-Type` headers (thanks `@Peak-CDE`).
- **Deprecated** the `HTTPClient` methodmap.
- **Fixed** HTTP/2 timeouts during file transfers on Windows by enforcing HTTP/1.1 for file transfers.
- **Fixed** response body being printed to the server console during file uploads.
- **Fixed** missing argument validation by throwing errors when empty values are passed to natives.

### 1.2.3 - 2021-02-07
- **Fixed** crash when download or upload file paths cannot be opened.
- **Fixed** build compatibility for SourceMod 1.11.
- **Fixed** file stream closure order so streams close before firing HTTP file callbacks.
- **Changed** documentation for `HTTPClient` property defaults and invalid JSON response handling in `HTTPResponse.Data`.

### 1.2.2 - 2020-09-13
- **Added** 64-bit (`x64`) and macOS builds.
- **Added** JSON decoding flags.
- **Added** ability to limit send and receive speed (thanks `@Kxnrl`).
- **Changed** default `User-Agent` header and updated the `HTTPStatus` enum and documentation.

### 1.2.1 - 2020-07-16
- **Added** 64-bit integer support (`JSONObject.GetInt64` / `JSONObject.SetInt64` and `JSONArray` equivalents, thanks `@gunslinger23`).
- **Fixed** HTTP context destructors not being called (resolving the request cleanup leak in `1.2.0`).

### 1.2.0 - 2020-06-21
- **Added** asynchronous file upload and download support (`HTTPClient.UploadFile` / `HTTPClient.DownloadFile`).
- **Added** ability to iterate over keys in a JSON object (`JSONObject.Keys()` / `JSONObjectKeys`).
- **Improved** request and JSON processing performance (thanks `@gunslinger23`).

### 1.1.1 - 2020-03-24
- **Fixed** memory leak when performing an HTTP request without accessing `response.Data`.

### 1.1.0 - 2019-12-28
- **Changed** HTTP backend to the `libcurl` multi interface paired with `libuv` for higher throughput and non-blocking event loop performance.
- **Added** HTTP/2 support over HTTPS.
- **Added** ability to read response headers (`HTTPResponse.GetHeader`).

### 1.0.7 - 2019-12-22
- **Added** `JSONObject.HasKey` native (thanks `@Rachnus`).
- **Changed** build target to SourceMod 1.10 and updated bundled `cURL`, `Jansson`, and `mbedTLS` libraries.
- **Fixed** memory leaks when a handle could not be created (`#15`).
- **Fixed** percent signs (`%`) breaking JSON file paths.
- **Fixed** `JSONObject.GetString` to return `false` instead of throwing an error when a key is not found.

### 1.0.6 - 2018-11-22
- **Fixed** `JSONObject.FromFile()` / `JSONArray.FromFile()` failing to resolve relative paths inside the game directory (such as `Path_SM`).

### 1.0.5 - 2018-03-28
- **Fixed** stability and compatibility issues reported on the [AlliedModders release thread](https://forums.alliedmods.net/showthread.php?t=298024).

### 1.0.4 - 2017-10-30
- **Fixed** runtime stability and compatibility issues on Linux servers.

### 1.0.3 - 2017-08-31
- **Added** bundled Mozilla CA certificate file at `addons/sourcemod/configs/ripext/ca-bundle.crt`, replacing the hardcoded `/etc/ssl/certs/ca-certificates.crt` path on Linux and allowing custom CA bundles.

### 1.0.2 - 2017-08-01
- **Fixed** early HTTP/HTTPS client and JSON methodmap issues reported after launch.

### 1.0.1 - 2017-07-09
- **Fixed** initial post-release bug fixes and stability improvements.

### 1.0.0 - 2017-05-30
- **Initial Release** on [AlliedModders](https://forums.alliedmods.net/showthread.php?t=298024) by DJ Tsunami (`ErikMinekus`).
- Introduced asynchronous HTTP/HTTPS REST client (`HTTPClient`) supporting `GET`, `POST`, `PUT`, `PATCH`, and `DELETE` with `gzip` compression and custom headers.
- Introduced native JSON object and array methodmaps (`JSONObject`, `JSONArray`) with file and string serialization.
