# Security Policy

## Supported Versions

Only the latest release of `Radioactive-Gaming/sm-ripext` receives security updates and bundled dependency patches.

| Version | Supported |
| :--- | :--- |
| `1.4.x` (Latest) | :white_check_mark: |
| `< 1.4.0` (Upstream 2021 builds) | :x: |

## Reporting a Vulnerability

If you discover a security vulnerability in `sm-ripext` (such as memory corruption, TLS certificate validation bypass, credential leakage across redirects, or crashes triggered by malformed HTTP/JSON responses):

1. **Do not open a public GitHub issue** with exploit details or proof-of-concept payloads.
2. Report the vulnerability privately through GitHub's **Private Vulnerability Reporting** feature under the **Security** tab of this repository, or contact the Radioactive-Gaming maintainers directly.
3. Include:
   - The extension version and server architecture (`x86` or `x86_64`)
   - Steps or minimal SourcePawn snippet to reproduce the issue
   - Any relevant crash dumps or console error logs

We will acknowledge receipt within 48 hours and work to release a patched binary promptly.

## Security Best Practices for Server Operators

- **Keep `ca-bundle.crt` Up to Date:** Always deploy the bundled `addons/sourcemod/configs/ripext/ca-bundle.crt` (derived from Mozilla's root CA store) so `mbedTLS` and `libcurl` properly verify HTTPS server certificates against man-in-the-middle attacks.
- **Protect API Tokens & Webhooks:** Never hardcode Discord webhook URLs, bearer tokens, or Basic auth credentials directly into `.sp` source files committed to public repositories. Load secrets from protected server config files (`cfg/`).
- **Validate Untrusted JSON Payloads:** Always check `response.Status` and verify `response.Data != null` before casting or reading fields from external endpoints.
