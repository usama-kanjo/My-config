<div dir="rtl">

# My Config

[English](../README.md) | [Türkçe](README.tr.md) | **العربية**

ملفات الإعدادات الشخصية (dotfiles) التي أديرها باستخدام [chezmoi](https://chezmoi.io).

### 📦 المحتويات

| الفئة | المحتويات |
|----------|----------|
| 🐚 **Shell** | zsh (`.zshrc`، `.p10k.zsh`)، و`.zshenv` مشفّر |
| ✍️ **المحررات** | Neovim (LazyVim)، Vim، Zed، Kate، clangd |
| 🖥️ **الطرفية / TUI** | kitty، tmux، btop، htop، fastfetch (مع الصور)، ranger، lazygit، herdr، metropolis |
| 🛠️ **التطوير** | git، gh، opencode (+ أسرار مشفّرة)، yarn، Claude (إعداد مشفّر)، Nibbler |
| 🎨 **سطح المكتب / GUI** | إعدادات GTK 3/4، autostart (KeePassXC، ntfy، Syncthing)، GIMP، VLC، Audacity، Wireshark، QtQR، Notati |
| 🔐 **الأمان** | إعداد ومفتاح SSH مشفّران، إعداد KeepassXC (وليس قاعدة البيانات) |

### 🚀 التثبيت على جهاز آخر

#### 1. تثبيت المتطلبات

```bash
sudo apt install curl git age
```

#### 2. تثبيت chezmoi

```bash
sh -c "$(curl -fsLS chezmoi.io/get)"
```

#### 3. نسخ مفتاح age وإعداد chezmoi

كلاهما مطلوب: `key.txt` لفك تشفير الملفات، و`chezmoi.toml` يحتوي على إعدادات age (identity و recipient). أبقِ الاثنين خارج git.

```bash
# على جهازك الحالي:
scp ~/.config/chezmoi/key.txt      new-machine:~/.config/chezmoi/key.txt
scp ~/.config/chezmoi/chezmoi.toml new-machine:~/.config/chezmoi/chezmoi.toml
```

#### 4. تهيئة المستودع وتطبيقه

```bash
chezmoi init https://github.com/usama-kanjo/My-config.git
chezmoi diff       # معاينة التغييرات
chezmoi apply      # تطبيق التغييرات
chezmoi status     # يجب أن يكون فارغًا بعد apply
```

#### 5. (اختياري) التحديث

```bash
chezmoi update     # git pull + chezmoi apply
```

### 🔒 الملفات المشفّرة

تُشفَّر هذه الملفات باستخدام `age` وتُخزَّن في المصدر بالبادئة `encrypted_` والامتداد `.age`:

- `~/.config/zsh/.zshenv`
- `~/.ssh/config`
- `~/.ssh/id_ed25519`
- `~/.config/opencode/service.json`
- `~/.config/opencode/usage-limits.jsonc`
- `~/.config/Claude/claude_desktop_config.json`

يلزم `key.txt` لفك تشفيرها؛ لا تُضِفه إلى git أبدًا.

### 🚫 غير متتبَّعة (مستثناة)

تُستثنى ملفات التشغيل والملفات المُولَّدة تلقائيًا عبر `.chezmoiignore`:

- `~/.config/vim/plugged`، `node_modules`، إضافات tmux/zsh
- `.viminfo`، `.zcompdump`، `btop.log`، `README.md`، `docs`

مستثناة عمدًا من هذا المستودع: رموز Cloudflare OAuth، قاعدة بيانات Joplin، مصادقة GitHub Copilot، ملفات KDE/Plasma rc، والذاكرة المؤقتة. انسخها احتياطيًا بشكل منفصل (KeePassXC للأسرار، وأرشيف مشفّر لبيانات التطبيقات).

### 📝 ملاحظات

- الملفات ذات البادئة `private_` تُنشأ بصلاحية `chmod 600` على الجهاز الهدف؛ هذه بادئة صلاحيات وليست تشفيرًا (مثل `gh/hosts.yml` و`htoprc` و`vlcrc` و`settings.ini` الخاصة بـ GTK موجودة كنص عادي في هذا المستودع).
- بعض الإعدادات تحتوي على قيم خاصة بالجهاز (مثل مسار محرك Nibbler، أبعاد النافذة، تفضيلات Wireshark).
- `README.md` مدرج في `.chezmoiignore` لذلك لا يُثبَّت كـ `~/README.md`.

</div>
