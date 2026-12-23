# AGENTS.md

## Scope

Android/Termux AAudio shims for Antigravity CLI (`agy`). Preserve the ALSA-compatible command names, argument handling, PCM stream format, Android permission behavior, and public installation path.

## Repository map

- [arecord.c](arecord.c): capture PCM from AAudio and write to stdout.
- [aplay.c](aplay.c): play PCM received on stdin through AAudio.
- [build.sh](build.sh): Termux installation entry point.
- [.github/workflows/ci.yml](.github/workflows/ci.yml): Android NDK aarch64 build on the configured self-hosted runner.
- [README.md](README.md): setup and interface details.
- [CONTRIBUTING.md](CONTRIBUTING.md): file conventions and validation.

## Conventions

- C: lowercase file names, `snake_case` internal identifiers; retain `aplay.c` and `arecord.c`.
- Shell: lowercase, hyphen-separated script names; retain the documented `build.sh` entry point.
- Markdown: conventional uppercase root files; lowercase, hyphen-separated names under `docs/`.
- Update all affected references for a rename. Do not change runtime behavior, documented flags, environment variables or executable names in a naming-only PR.

## Validation

- `git diff --check`
- `bash -n build.sh`
- Verify relative Markdown links against tracked files.
- Run the existing CI NDK build; it compiles both shims with `-Wall -Wextra -Werror`.
- Device/audio tests require a compatible Android/Termux environment. Mark them not run unless actually executed.

Keep bug fixes and functional changes in separate issues/PRs.
