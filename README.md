# My Config

- [English](#english)
- [Türkçe](#türkçe)

## English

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
scp ~/.config/chezmoi/key.txt   new-machine:~/.config/chezmoi/key.txt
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
- `.viminfo`, `.zcompdump`, `btop.log`, `README.md`

Intentionally kept out of this repository: Cloudflare OAuth tokens, Joplin database, GitHub Copilot auth, KDE/Plasma rc files, caches. Back them up separately (KeePassXC for secrets, encrypted archive for app data).

### 📝 Notes

- Files with the `private_` prefix are created with `chmod 600` on the target; this is a permission prefix, **not** encryption (e.g. `gh/hosts.yml`, `htoprc`, `vlcrc`, GTK `settings.ini` are plain text in this repo).
- Some configs contain machine-specific values (e.g. Nibbler engine path, window geometry, Wireshark preferences).
- `README.md` is listed in `.chezmoiignore` so it is not installed to `~/README.md`.

## Türkçe

Kişisel dotfiles yapılandırmalarım — [chezmoi](https://chezmoi.io) ile yönetiliyor.

### 📦 İçindekiler

| Kategori | İçerik |
|----------|--------|
| 🐚 **Shell** | zsh (`.zshrc`, `.p10k.zsh`), şifreli `.zshenv` |
| ✍️ **Editörler** | Neovim (LazyVim), Vim, Zed, Kate, clangd |
| 🖥️ **Terminal / TUI** | kitty, tmux, btop, htop, fastfetch (görsellerle), ranger, lazygit, herdr, metropolis |
| 🛠️ **Geliştirme** | git, gh, opencode (+ şifreli secret'lar), yarn, Claude (şifreli config), Nibbler |
| 🎨 **Masaüstü / GUI** | GTK 3/4 ayarları, autostart (KeePassXC, ntfy, Syncthing), GIMP, VLC, Audacity, Wireshark, QtQR, Notati |
| 🔐 **Güvenlik** | şifreli SSH config ve anahtar, KeepassXC config (veritabanı değil) |

### 🚀 Başka Bir Makineye Kurulum

#### 1. Gereksinimleri yükle

```bash
sudo apt install curl git age
```

#### 2. Chezmoi'yi yükle

```bash
sh -c "$(curl -fsLS chezmoi.io/get)"
```

#### 3. Age anahtarını ve chezmoi config'ini kopyala

İkisi de gerekli: `key.txt` şifreli dosyaları çözer, `chezmoi.toml` ise age ayarlarını (identity ve recipient) içerir. İkisini de git dışında tut.

```bash
# Mevcut makinede:
scp ~/.config/chezmoi/key.txt      yeni-makine:~/.config/chezmoi/key.txt
scp ~/.config/chezmoi/chezmoi.toml yeni-makine:~/.config/chezmoi/chezmoi.toml
```

#### 4. Repoyu init et ve uygula

```bash
chezmoi init https://github.com/usama-kanjo/My-config.git
chezmoi diff       # değişiklikleri önizle
chezmoi apply      # uygula
chezmoi status     # apply sonrası boş olmalı
```

#### 5. (İsteğe bağlı) Güncellemeleri çek

```bash
chezmoi update     # git pull + chezmoi apply
```

### 🔒 Şifreli Dosyalar

Bu dosyalar `age` ile şifrelenir ve kaynakta `encrypted_` öneki + `.age` uzantısıyla saklanır:

- `~/.config/zsh/.zshenv`
- `~/.ssh/config`
- `~/.ssh/id_ed25519`
- `~/.config/opencode/service.json`
- `~/.config/opencode/usage-limits.jsonc`
- `~/.config/Claude/claude_desktop_config.json`

Çözmek için `key.txt` gerekir; asla git'e commit edilmez.

### 🚫 Takip Edilmeyenler (Ignore)

Runtime ve otomatik üretilen dosyalar `.chezmoiignore` ile dışarıda tutulur:

- `~/.config/vim/plugged`, `node_modules`, tmux/zsh plugin'leri
- `.viminfo`, `.zcompdump`, `btop.log`, `README.md`

Bilinçli olarak bu repoda olmayanlar: Cloudflare OAuth token'ları, Joplin veritabanı, GitHub Copilot auth, KDE/Plasma rc dosyaları, cache'ler. Bunlar ayrıca yedeklenmeli (sırlar için KeePassXC, uygulama verisi için şifreli arşiv).

### 📝 Notlar

- `private_` önekli dosyalar hedefte `chmod 600` ile oluşturulur; bu bir izin önekidir, **şifreleme değildir** (ör. `gh/hosts.yml`, `htoprc`, `vlcrc`, GTK `settings.ini` bu repoda düz metindir).
- Bazı config'ler makineye özel değerler içerir (ör. Nibbler engine yolu, pencere geometrisi, Wireshark tercihleri).
- `README.md`, `.chezmoiignore` içinde olduğu için `~/README.md` olarak kurulmaz.
