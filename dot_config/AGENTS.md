# AGENTS.md — Chezmoi Dotfiles Guide

This file is for AI agents (and humans) working on this machine or its dotfiles repository.
Last updated: 2026-12-30.

## TL;DR

- Dotfiles are managed with **chezmoi v2.70.4**.
- Source repo: `~/.local/share/chezmoi` (remote: `git@github.com:usama-kanjo/My-config.git`, branch `main`).
- **Edit the live file first, then pull it into the repo with `chezmoi re-add <path>`.** Do not edit source files directly unless you must.
- Secrets must never be committed in plaintext. Use `chezmoi add --encrypt` (age) or KeePassXC.
- **Do not clear caches** (`~/.cache`, yarn/pip/npm/zen caches, etc.). The user is actively coding and does not want to re-download dependencies.
- Ask before deleting anything. Prefer `gio trash` over `rm -rf`.
- After every task: `chezmoi status` must be empty and `git -C ~/.local/share/chezmoi status` must be clean, then commit and push when the user asks.

## How chezmoi is configured

- Encryption: **age**
  - Config: `~/.config/chezmoi/chezmoi.toml` (identity path + public recipient; not managed by git)
  - Identity: `~/.config/chezmoi/key.txt` (never commit; backed up in KeePassXC)
  - Decrypt check: `chezmoi cat <target-path>` (prints plaintext; redirect to `/dev/null` to test)
- Target directory: `~` (home)
- Source directory: `~/.local/share/chezmoi`
- Shell umask is `002`; chezmoi normalizes modes to `664`/`775` (files/dirs), `600` for `private_`. Mode-only diffs in `chezmoi status` are fixed by `chezmoi apply`.

### Source naming conventions

| Prefix / suffix | Meaning |
|---|---|
| `dot_` | Leading dot on target (e.g. `dot_zshrc` → `.zshrc`) |
| `private_` | Target gets `chmod 600`. **Not encryption.** |
| `encrypted_...age` | age-encrypted ciphertext; decrypted to the target |
| `private_` + `encrypted_` | Both encrypted and `chmod 600` |
| `executable_` | Target is executable |
| `empty_` | Target is an empty file (e.g. `lazygit/empty_config.yml`) |

Plaintext `private_` examples that are **not** encrypted: `gh/hosts.yml`, `gh/config.yml`, `htoprc`, `vlcrc`, `gtk-*/settings.ini`, `opencode/cli.json`, `Nibbler/*`, `Claude` has encrypted config.

### Workflows

Edit an existing managed file:

```bash
# 1. edit live file, e.g. ~/.config/zsh/.zshrc
# 2. capture live state into source
chezmoi re-add ~/.config/zsh/.zshrc
# 3. verify
chezmoi diff ~/.config/zsh/.zshrc   # should be empty
chezmoi status                      # should be empty
# 4. commit + push
git -C ~/.local/share/chezmoi add -A
git -C ~/.local/share/chezmoi commit -m "feat(zsh): ..."
git -C ~/.local/share/chezmoi push origin main
```

Add a new config file (add specific files, not whole app dirs full of state):

```bash
chezmoi add ~/.config/app/config.toml
chezmoi add --encrypt ~/.config/app/secrets.json   # for secrets
```

Apply source → target (only when source is the desired state):

```bash
chezmoi diff           # preview what apply would change
chezmoi apply          # apply all
chezmoi apply ~/.ssh/config
chezmoi update         # git pull + apply
```

Ignore/untrack a file:

```bash
# add target path to ~/.local/share/chezmoi/.chezmoiignore (e.g. .config/foo/runtime.log)
git -C ~/.local/share/chezmoi rm --cached path/to/source/file   # or git rm
# target file stays in place; chezmoi status should stay clean
```

Note: once a path is in `.chezmoiignore`, `chezmoi forget <path>` reports "not managed"; remove the source file via `git rm` instead.

### Commit style

- Category/app-based commits: `feat(<app>): ...`, `chore(ssh): ...`, `chore(git): ...`, `chore(chezmoi): ...`, `docs: ...`
- Keep commits scoped to one app/topic.
- Push to `origin main` when the user asks (they usually expect push as part of "yap").

## Managed inventory

| Category | Managed contents |
|---|---|
| Shell | zsh (`.zshrc`, `.p10k.zsh`), encrypted `.zshenv` |
| Editors | Neovim (LazyVim config + `lazy-lock.json`), Vim (`.vimrc`, `colors/molokai.vim`, backup), Zed, Kate, clangd |
| Terminal/TUI | kitty, tmux, btop, htop, fastfetch (config + images), ranger, lazygit, herdr (`config.toml` only), metropolis |
| Development | git (`.gitconfig`, `.gitignore_global`, `.config/git/allowed_signers`), gh, opencode, yarn (global `package.json`/`yarn.lock`), Claude desktop config, Nibbler |
| Desktop/GUI | GTK 3/4 `settings.ini`, autostart (`KeePassXC`, `ntfy`, `Syncthing`), GIMP (`gimprc`, `sessionrc`, `colorrc`), VLC, Audacity, Wireshark (`preferences`, `extcap.cfg`), QtQR, Notati |
| Security | SSH (`~/.ssh/config`, `~/.ssh/id_ed25519` — both encrypted), KeepassXC `keepassxc.ini` (not the database) |
| Helpers | `~/.local/bin/xclip-secret.c` (pano yardımcısı kaynağı; binary derlenir, repoda yok), `~/.local/bin/prime-run` (NVIDIA PRIME offload sarmalayıcı), `~/Documents/tool.md` |

### Encrypted files (6)

- `~/.config/zsh/.zshenv`
- `~/.ssh/config`
- `~/.ssh/id_ed25519`
- `~/.config/opencode/service.json`
- `~/.config/opencode/usage-limits.jsonc`
- `~/.config/Claude/claude_desktop_config.json`

### Ignored in `.chezmoiignore`

```
.config/tmux/plugins
.config/yarn/global/node_modules/
.config/opencode/node_modules
.config/zsh/plugins
.config/zsh/.histfile
.config/vim/plugged
.config/vim/.viminfo
.config/zsh/.zcompdump
.config/btop/btop.log
.config/opencode/herdr-*
README.md
docs
```

Runtime files above stay on disk but are untracked. `README.md` and `docs` are repo documentation only and must not be installed to `~/README.md` or `~/docs`.

### Intentionally NOT in the repo

Backed up separately (KeePassXC for secrets, encrypted archive for app data), never commit:

- Cloudflare OAuth tokens (`~/.config/cloudflare/config/default.json`)
- Joplin notes database (`~/.config/joplin-desktop/database.sqlite`, `ipc_secret_key.txt`)
- GitHub Copilot auth (`~/.config/github-copilot/auth.db*` — tokens; file perms should be `600`)
- KDE Connect keys/trusted devices (`~/.config/kdeconnect`)
- `~/.config/antigravity/credential-user-scope`, `Antigravity IDE` app data
- Electron app state: `GitKraken`, `t3code-v2`, `ntfy-desktop`, rest of `Claude`
- KDE/Plasma rc files, LibreOffice profile, uv receipt, Proton (empty), mpv (empty)
- All caches (`~/.cache`, `~/.local/share/opencode/opencode.db` etc.)
- `~/.config/chezmoi/key.txt`, `chezmoi.toml` bootstrap, `chezmoistate.boltdb`
- KeePassXC database: `~/Documents/Bakup/keepassXC/Passwords.kdbx`

## What was done in this session (Dec 2026)

- **Secrets backed up to KeePassXC** (user-reported): `key.txt`, `Passwords.kdbx`, GPG private key, `.env`, `.git-credentials`, `~/.local/share/opencode/auth.json` and `mcp-auth.json`.
  - KDBX currently at `~/Documents/Bakup/keepassXC/Passwords.kdbx` (4.1M, Syncthing `.stfolder` present).
  - Permissions are `664` on the KDBX; recommended hardening (not done): `chmod 600`.
- **Home cleanup (partial)**: loose files in `Downloads` sorted/removed, stray root files removed, Trash emptied.
  - **Caches were NOT cleared** on purpose (yarn ~12G, pip ~5.3G, etc. remain).
  - Old Flatpak Zen data `~/.var/app/app.zen_browser.zen` (~2.5G) moved to Trash; override file removed.
  - Native Zen is active at `/opt/zen/zen` with profile `~/.zen/skrgzwyf.Default (release)` (1.7G). Older Flatpak profile is gone. Native Zen backup has **not** been taken yet (recommended: close Zen, `tar | age` the profile + `profiles.ini`, verify, store on external).
- **chezmoi repo updated** (28 commits since `e24c8c1`, pushed to `origin/main`):
  - `.chezmoiignore` expanded; `.viminfo`, `.zcompdump`, `btop.log` untracked (removed from source, kept on target).
  - Live configs re-added: zsh, nvim, kitty, tmux, btop, fastfetch, gh, opencode, `.gitconfig`; encrypted `id_ed25519` re-encrypted.
  - `.ssh/config`: target had extra `Host github.com` (ssh.github.com:443) and `Host kanjo-server` blocks that source lacked — re-added to source so blocks stay.
  - `.gitignore_global` applied to target.
  - New configs added: zed, clangd, lazygit, metropolis (+theme), notati, qr-tools, keepassxc, vlc, wireshark, audacity, herdr, Nibbler, GIMP, opencode `cli.json`/`tui.jsonc`, autostart, GTK 3/4, Claude config (encrypted), opencode `service.json` + `usage-limits.jsonc` (encrypted).
  - Docs: `README.md` is now English main; `docs/README.tr.md` (Turkish) and `docs/README.ar.md` (Arabic, RTL) with language links at the top of each.

## Hardening (Dec 2026, Faz 0-3)

- Transcript: `~/Documents/tool.md`; Lynis score **76** (0 warnings, 39 suggestions).
- **Secrets/panos:** `secret-tool` keyring (`service master-password`, `service restic-backup`); `sf` uses `~/.local/bin/xclip-secret 20`; `.zshenv` is empty. **Never** echo secrets to terminal (`secret-tool search` prints the value).
- **SSH/UFW:** `sshd_config.d/99-hardening.conf`, `ufw` with LAN-only SSH/Samba/mDNS + Syncthing 22000; fail2ban `jail.local` sshd enabled (0 failed/banned).
- **Kernel:** `/etc/sysctl.d/99-hardening.conf` applied (`ip_forward`/`rp_filter` intentionally skipped for Docker); `sudoers.d` 750.
- **Docker:** `/etc/docker/daemon.json` — json-file 10m×3, `live-restore: true`; do not prune containers/volumes.
- **Backup:** restic tested locally (check + restore OK, test repo removed); real external target + timer not yet set up.
- **Git:** commits SSH-signed (`gpg.format=ssh`); local verify via `~/.config/git/allowed_signers`; GitHub signing key installed; `~/.git-credentials` deleted, gh credential helper in use.
- **Power/GPU:** TLP active (battery 100% health, no charge threshold); zram zstd 25%; `prime-run` uses PRIME Render Offload on NVIDIA 840M, desktop stays on Intel; `update()` is apt-only (no flatpak; user declined).
- **Flatpak:** all apps from flathub; Postman/VS Code(→home)/go-for-it/TimeTracker/Joplin have user overrides (reduced filesystem access); updates manual (`flatpak update -y`), Flatseal installed.

## Known gotchas

- `~/.config/opencode/opencode.json` is a legacy unmanaged file; managed config is `opencode.jsonc` (plus `cli.json`, `tui.jsonc`, `service.json` encrypted, `usage-limits.jsonc` encrypted). `herdr-*` files are ignored.
- `herdr` logs/sockets/session state are runtime; only `herdr/config.toml` is managed.
- `lazygit/config.yml` is empty and stored as `empty_config.yml` in source.
- Nibbler config contains an absolute path (`/home/usama/Github/lc0/build/release/lc0`) — machine-specific.
- `gh/hosts.yml` and `gh/config.yml` are plaintext `private_` files; auth token is in the system keyring (`gh auth status` shows scopes).
- `.gitconfig` uses the `gh auth git-credential` helper for github.com/gist (token in keyring) and SSH commit signing (`user.signingkey`, `commit.gpgsign=true`, `gpg.ssh.allowedSignersFile`). `~/.git-credentials` no longer exists (it is still in old history/KDBX; rotate if ever exposed).
- Wireshark `preferences` was checked: only default/commented lines match secret keywords; no real credentials.
- Vim plugins (`~/.config/vim/plugged`, 144M), `node_modules`, tmux/zsh plugins are not in the repo; reinstall with vim-plug / LazyVim / TPM / zsh plugin manager on a new machine.
- `chezmoi status` mode-only lines happen because the shell umask is `002`; `chezmoi apply` normalizes modes (`644`↔`664`, `755`↔`775`). Do not panic about mode-only diffs.
- On a new machine both `~/.config/chezmoi/key.txt` **and** `~/.config/chezmoi/chezmoi.toml` must be copied before `chezmoi apply`, otherwise age decryption fails.

## Quick command reference

```bash
chezmoi status                       # target vs source state
chezmoi diff                         # preview apply changes
chezmoi re-add <target-path>         # capture live file into source
chezmoi add <target-path>            # start managing a file
chezmoi add --encrypt <target-path>  # manage as age-encrypted
chezmoi cat <target-path>            # decrypt/print managed content
chezmoi apply [path]                 # write source state to target
chezmoi update                       # git pull + apply
chezmoi managed | grep <app>         # what is managed
chezmoi source-path                  # ~/.local/share/chezmoi

git -C ~/.local/share/chezmoi log --oneline -10
git -C ~/.local/share/chezmoi status --short --branch
```

## Related documentation

- English: https://github.com/usama-kanjo/My-config/blob/main/README.md
- Türkçe: https://github.com/usama-kanjo/My-config/blob/main/docs/README.tr.md
- العربية: https://github.com/usama-kanjo/My-config/blob/main/docs/README.ar.md
