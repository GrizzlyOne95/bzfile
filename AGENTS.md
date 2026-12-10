# bzfile

Lua-accessible file I/O for Battlezone 98 Redux, including tightly constrained update/deployment helpers. Keep this root file repo-specific; general model prompting belongs in Codex configuration rather than every task's repository context.

## Ownership and local sources

- **bzfile** owns Lua file I/O and constrained update/replacement primitives. Route low-level hooks to **OpenShim**, reusable runtime APIs to **EXU**, and campaign consumers/packaging to **CR**.
- Sibling repositories normally live under `%USERPROFILE%\Documents\GIT`; verify `origin` and branch before relying on them. CR's only editable source is `%USERPROFILE%\Documents\GIT\Campaign-Reimagined`; never edit or reverse-sync its retained Google Drive legacy tree or deployed runtime.
- Read a sibling's `AGENTS.md` before editing it.

## Load only when relevant

- Lua behavior or Lua-facing APIs: read `Docs/BZR_LUA_AGENT_REFERENCE.md`.
- Native loading, paths, filesystem/process behavior, discovery, installers, deployment, packaging, or updates: read `Docs/BZR_PLATFORM_COMPATIBILITY.md` and account for Windows/GOG, Windows/Steam, Proton, and Wine.
- Exposed APIs or update helpers: read the relevant `README.md` section.
- Any write, copy, delete, replacement, or update behavior: read `.jules/sentinel.md` first. Keep critical-DLL protection centralized and applied to every mutating path.
- The shared Lua and platform documents must remain byte-identical across bzfile, OpenShim, EXU, and CR; update all four in one workstream if either changes. `tests/linux/run.sh` pins their SHA-256 hashes; update the pinned hashes in all four repositories' checks too.

## Safety and platform boundaries

- Preserve the constrained nature of OpenShim update helpers; scripts must not gain arbitrary destinations for convenience.
- Game-facing binaries remain Win32 (`bzfile.dll`, `bzfile_replace_helper.exe`) and build with MSVC. Linux runs those binaries through Proton/Wine; do not add or claim a native Linux `.so` or MinGW DLL target.
- Shipped native binaries link the VC++ runtime statically (`/MT`, Debug `/MTd`), so players never need a redistributable. CI checks the projects and both binaries; add each new shipped binary to that check. Never pass CRT objects (`FILE*`, `std::` types, memory one side frees) between our DLLs.
- Never overwrite a player's existing config values in an update, installer or migration; only the defaults of absent keys may change.
- Linux host checks use `tests/linux/run.sh`. Proton installation/deployment uses `scripts/install_linux.sh` and `scripts/deploy_linux_proton.sh`; live deployment requires explicit user instruction.

## Work and validation

- Inspect `git status -sb` and the relevant diff before editing. Preserve unrelated work.
- Use one `agent/<short-description>` branch per workstream, normally from current `origin/main`; do not reuse finished branches or mix unrelated follow-ups.
- Start with the smallest implementation and targeted checks. Run the broader platform matrix only when the affected behavior or a release gate requires it.
- `origin/main` is not always the newest code. Before cutting a branch, run `gh pr list --state open` and `git log --all --since="3 weeks ago" --oneline -- <files you will touch>`. If an open PR or recent branch changes those files, base on it as a stacked PR or ask the user.
- Live tests share one game install with other agents. Before deploying to it or launching the game, read the live-test entry ("Any game launch or harness work") in OpenShim's `AGENTS.md`: take `bzr_livetest.lock` in the game root, use `BZRHarness.ps1`, back up and hash-restore every file you replace, and stop only the game you started, by PID, never by image name.
- Before asking to merge a risky native change (hooks, D3D state, memory, threads, shutdown, multiplayer), get an independent review from an agent that sees only the diff and the touched files.
- Stage only task-owned files. Never blanket-stage, clean, restore, or overwrite unrelated work. Do not force-push or rewrite shared history unless explicitly requested.
- Agents may commit and push coherent task-owned checkpoints. PR merges, releases/tags, Workshop publication, and live deployment require explicit user instruction.
- Do not commit secrets, credentials, transient build/runtime output, crash dumps, or scratch artifacts.
