# My Config

[English](../README.md) | **Türkçe** | [العربية](README.ar.md)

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
- `.viminfo`, `.zcompdump`, `btop.log`, `README.md`, `docs`

Bilinçli olarak bu repoda olmayanlar: Cloudflare OAuth token'ları, Joplin veritabanı, GitHub Copilot auth, KDE/Plasma rc dosyaları, cache'ler. Bunlar ayrıca yedeklenmeli (sırlar için KeePassXC, uygulama verisi için şifreli arşiv).

### 📝 Notlar

- `private_` önekli dosyalar hedefte `chmod 600` ile oluşturulur; bu bir izin öneki, **şifreleme değildir** (ör. `gh/hosts.yml`, `htoprc`, `vlcrc`, GTK `settings.ini` bu repoda düz metindir).
- Bazı config'ler makineye özel değerler içerir (ör. Nibbler engine yolu, pencere geometrisi, Wireshark tercihleri).
- `README.md`, `.chezmoiignore` içinde olduğu için `~/README.md` olarak kurulmaz.
