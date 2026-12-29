# My Config

**English** | [Türkçe](docs/README.tr.md) | [العربية](docs/README.ar.md)

Personal dotfiles managed with [chezmoi](https://chezmoi.io).

### 📦 Contents

| Category | Contents |
|----------|----------|
| 🐚 **Shell** | zsh (`.zshrc`, `.p10k.zsh`), encrypted `.zshenv` |
| ✍️ **Editors** | Neovim (LazyVim), Vim, Zed, Kate, clangd |
| 🖥️ **Terminal / TUI** | kitty, tmux, btop, htop, fastfetch (with images), ranger, lazygit, herdr, metropolis |
| 🛠️ **Development** | git, gh, opencode (+ encrypted secrets), yarn, Claude (encrypted config), Nibbler |
| 🎨 **Desktop / GUI** | GTK 3/4 settings, autostart (KeePassXC, ntfy, Syncthing), GIMP, VLC, Audacity, Wireshark, QtQR, Notati |
| 🔐 **Security** | encrypted SSH config and key, KeepassXC config (not the database) |

### 🚀 Setup on Another Machine

#### 1. Install prerequisites

```bash
sudo apt install curl git age
```

#### 2. Install chezmoi

```bash
sh -c "$(curl -fsLS chezmoi.io/get)"
```

#### 3. Copy the age key and chezmoi config

Both `key.txt` and `chezmoi.toml` are required: `key.txt` decrypts encrypted files, and `chezmoi.toml` contains the age settings (identity and recipient). Keep both out of git.

```bash
# On your current machine:
scp ~/.config/chezmoi/key.txt     new-machine:~/.config/chezmoi/key.txt
scp ~/.config/chezmoi/chezmoi.toml new-machine:~/.config/chezmoi/chezmoi.toml
```

#### 4. Initialize and apply

```bash
chezmoi init https://github.com/usama-kanjo/My-config.git
chezmoi diff       # preview changes
chezmoi apply      # apply changes
chezmoi status     # should be empty after apply
```

#### 5. (Optional) Update

```bash
chezmoi update     # git pull + chezmoi apply
```

### 🔒 Encrypted Files

These files are encrypted with `age` and stored in the source with the `encrypted_` prefix and `.age` extension:

- `~/.config/zsh/.zshenv`
- `~/.ssh/config`
- `~/.ssh/id_ed25519`
- `~/.config/opencode/service.json`
- `~/.config/opencode/usage-limits.jsonc`
- `~/.config/Claude/claude_desktop_config.json`

`key.txt` is required to decrypt them; never commit it to git.

### 🚫 Not Tracked (Ignored)

Runtime and generated files are excluded via `.chezmoiignore`:

- `~/.config/vim/plugged`, `node_modules`, tmux/zsh plugins
- `.viminfo`, `.zcompdump`, `btop.log`, `README.md`, `docs`

Intentionally kept out of this repository: Cloudflare OAuth tokens, Joplin database, GitHub Copilot auth, KDE/Plasma rc files, caches. Back them up separately (KeePassXC for secrets, encrypted archive for app data).

### 📝 Notes

- Files with the `private_` prefix are created with `chmod 600` on the target; this is a permission prefix, **not** encryption (e.g. `gh/hosts.yml`, `htoprc`, `vlcrc`, GTK `settings.ini` are plain text in this repo).
- Some configs contain machine-specific values (e.g. Nibbler engine path, window geometry, Wireshark preferences).
- `README.md` is listed in `.chezmoiignore` so it is not installed to `~/README.md`.
