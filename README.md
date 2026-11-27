# FrostLoader

A black-and-white PS4 homebrew payload staging UI with animated snowfall and an on-console event panel. This project is not GoldHEN and does not contain a jailbreak or kernel exploit.

## Payload behavior

The configured .bin URL is a placeholder. The application UI and staging workflow are being built separately from any exploit or kernel-memory injection mechanism. A normal PS4 application cannot inject a kernel payload by itself. A compatible, separately installed loader is required for that final handoff. Never use an untrusted payload URL.

## Build

Push to main or run the Build PKG workflow manually in GitHub Actions. The workflow is intended to publish the PS4 package and EBOOT as run artifacts. Check the Actions run log: a workflow being committed does not mean the package has already compiled successfully.
