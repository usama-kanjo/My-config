# Kullandığımız Araçlar (tool.md)

Bu dosya, Debian 13 KDE (X11) sistemimizde güvenlik, bakım ve günlük kullanım için
kullandığımız araçları ve ne işe yaradıklarını özetler.

---

## 1. Gizli bilgi ve pano

### secret-tool (libsecret-tools)
GNOME Keyring'e gizli bilgi kaydeder/okur.
- `secret-tool store --label='Master password' service master-password` -> parolayı keyring'e yazar (iki kez sorar)
- `secret-tool lookup service master-password` -> parolayı stdout'a basar (satır sonu eklemez)
- `secret-tool search service ...` -> kaydı gösterir; **dikkat: secret değerini de ekrana basar**
- Kullanımımız: ana parola ve restic repo parolası keyring'de; `sf` fonksiyonu buradan okuyor.

### xclip
X11 pano (CLIPBOARD) aracı.
- `xclip -o -selection clipboard` -> panoyu yazdırır
- X11'de pano oturumdaki her uygulama tarafından okunabilir; bu yüzden hassas veri sadece kısa süre tutulmalı.

### xclip-secret (kendi yardımcımız)
`~/.local/bin/xclip-secret.c` -> `gcc -O2 -Wall -Wextra -o ~/.local/bin/xclip-secret ~/.local/bin/xclip-secret.c -lX11`
- Stdin'den parolayı alır, CLIPBOARD sahibi olur.
- `TARGETS`, `UTF8_STRING`, `STRING`, `TEXT` ve `x-kde-passwordManagerHint=secret` hedeflerini sunar.
- `N` saniye sonra çıkar; pano boşalır. Klipper "secret" işaretli içeriği geçmişe yazmaz.
- Kullanım: `secret-tool lookup service master-password | ~/.local/bin/xclip-secret 20`

### qdbus6
KDE DBus servislerine sorgu atar. Klipper'ın DBus API'sini incelemek için kullanıldı
(`org.kde.klipper /klipper ...`); tek kayıt silme metodu olmadığını doğruladık.

### xdotool
Tuş/fare simülasyonu. Klavye ile yazma alternatifi (`sft`) için düşünüldü, kullanılmadı.

### gcc, libx11-dev
C derleyici ve X11 başlıkları; `xclip-secret` derlemesi için.

---

## 2. Paket yönetimi ve güncelleme

### apt
- `apt update`, `apt upgrade -y`, `apt install`, `apt purge`, `apt autoremove --purge`, `apt clean`
- `apt list --upgradable`, `apt-cache policy` (depo öncelikleri), `apt-cache show`
- Kaynaklar: `/etc/apt/sources.list` (resmi `trixie`, `trixie-updates`, `trixie-security`), `/etc/apt/sources.list.d/` (docker, claude-desktop; kullanılmayan metasploit ve antigravity repoları kaldırıldı)
- Not: İnternet bazen dalgalı (Suriye); `apt update` "Waiting for headers"ta takılırsa VPN açıp tekrar dene, sistem arızası değil.

### dpkg
- `dpkg -l 'paket*'` -> kurulu paketler (`^ii` satırları)
- `dpkg -l 'linux-image-*' 'linux-headers-*'`

### unattended-upgrades + apt-listchanges
- `20auto-upgrades`: `Update-Package-Lists "1"`, `Unattended-Upgrade "1"`
- `systemctl enable --now unattended-upgrades`
- `unattended-upgrade --dry-run --debug`

### update() (kendi zsh fonksiyonumuz)
`apt update && apt upgrade -y` çalıştırır, `ntfy-mesaj` ile telefona bildirir.
Flatpak eklenmedi (kullanıcı istemedi); sadece apt. Flatpak güncellemesi gerektiğinde VPN açıkken elle: `flatpak update -y`.

### flatpak
- `flatpak update -y`
- `flatpak uninstall --unused -y` -> kullanılmayan runtime'ları siler

### pip / npm
- `pip cache purge` (~5.3 GB), `npm cache clean --force` (~2.5 GB)
- Biz bilerek çalıştırmadık; cache'ler kullanıcı isteğiyle korunuyor.

### fwupd / fwupdmgr
Firmware güncellemeleri: `fwupdmgr refresh --force`, `fwupdmgr get-updates`.
Casper dizüstünde destek sınırlı (UEFI Platform Key cihazı görünüyor).

---

## 3. Servis, log ve systemd

### systemctl
- `status`, `start`, `stop`, `restart`, `reload`
- `enable`, `disable`, `enable --now`, `disable --now`
- `is-active`, `is-enabled`, `list-unit-files --state=enabled`, `--failed`
- `cat`, `show -p ...`
- Kullanımımız: cups, cups-browsed, ModemManager, haveged, winbind, samba-ad-dc, openvpn, dnsmasq kapatıldı; smbd+nmbd, ssh, docker, fail2ban, ollama, fancontrol kaldı.

### journalctl
- `journalctl --disk-usage`
- `sudo journalctl --vacuum-size=100M`
- `journalctl -u servis` (adm/systemd-journal grubu olmadan tüm log görünmez)
- Kalıcı sınır: `/etc/systemd/journald.conf.d/99-limit.conf` -> `[Journal] SystemMaxUse=200M`

### /etc/default/zramswap, zramswap.service
- `zramswap` servisi `/etc/default/zramswap` dosyasını okur: `ALGO=zstd`, `PERCENT=25`, `PRIORITY=100`.
- Config değişince `sudo systemctl restart zramswap` gerekir.

---

## 4. Güvenlik

### ufw
- `ufw default deny incoming`, `ufw default allow outgoing`
- `ufw allow from 192.168.1.0/24 to any port 22 proto tcp comment '...'`
- `ufw allow 22000/tcp`, `ufw enable`, `ufw status verbose`
- Debian'da `ufw enable` kuralları `ufw-init` ile doğrudan yükler; `systemctl is-active ufw` "inactive" görünür, normaldir (systemd servisi boot'ta çalışır). Docker'ın `-p` portları ufw'yi atlar.

### sshd / ssh
- Sunucu: `/etc/ssh/sshd_config.d/99-hardening.conf` (`PermitRootLogin no`, `PasswordAuthentication no`, `KbdInteractiveAuthentication no`, `PubkeyAuthentication yes`, `MaxAuthTries 3`, `AllowUsers usama`)
- `sudo sshd -t` (config testi), `sudo sshd -T` (etkin config), `sudo systemctl reload ssh`
- İstemci: `~/.ssh/config` (Host blokları), `ssh -T git@github.com`, `~/.ssh/authorized_keys`

### fail2ban
SSH başarısız giriş denemelerini izler, IP'yi geçici yasaklar.
- `/etc/fail2ban/jail.local`: `[sshd]` → `enabled = true` (jail.conf kopyalanmadı, sadece override)
- `sudo fail2ban-client status` -> etkin jail'ler
- `sudo fail2ban-client status sshd` -> failed/banned sayıları, journal eşleşmesi (`ssh.service + _COMM=sshd`)
- `sudo fail2ban-client set sshd unbanip <IP>` -> yanlışlıkla yasaklanan IP'yi açar
- `sudo journalctl -u fail2ban` -> servis logu
- Durum: `sshd` jail'i aktif; 0 failed / 0 banned.

### lynis
Açık kaynak sistem denetim aracı; sistemi **okur**, değiştirmez, puan + öneri raporu verir.
- `sudo lynis audit system` (~1-2 dk sürer; `^C` ile durdurmak zararsız)
- Özet: `sudo lynis audit system 2>/dev/null | grep -E "Hardening index|warnings|Suggestions"`
- Rapor: `/var/log/lynis.log`, `/var/log/lynis-report.dat`
- Kurulumla `lynis.timer` etkinleşir (haftalık denetim).
- Sonuç: Hardening index **76** (önceki 67), 0 uyarı, 39 öneri; Docker uyarısı yok.

### AppArmor
`sudo aa-status` -> etkin profiller; SELinux kurulu değil.

### sudo / visudo
`sudo visudo -c` (sözdizimi), `/etc/sudoers.d` izinleri → `sudo chmod 750 /etc/sudoers.d` yapıldı, doğrulandı (750).

### ss
`ss -tulpn` -> dinlenen TCP/UDP portları ve süreçler.

### smartmontools / smartctl
`sudo smartctl -H /dev/sda` -> disk sağlığı (sda Debian/Windows NTFS, sdb Windows SSD).

### sysctl (uygulandı)
Kernel parametrelerini çalışma anında ve boot'ta ayarlar.
- Dosya: `/etc/sysctl.d/99-hardening.conf`
  - `kernel.kptr_restrict=2`, `kernel.dmesg_restrict=1`, `kernel.yama.ptrace_scope=1`
  - `kernel.unprivileged_bpf_disabled=2`, `kernel.bpf_jit_harden=2`
  - `fs.protected_fifos=2`, `fs.protected_regular=2`, `fs.suid_dumpable=0`
  - `kernel.tty.ldisc_autoload=0`
- `sudo sysctl --system` -> tüm dosyaları yükler; `sysctl kernel.kptr_restrict` -> tek değer
- Not: `ip_forward` ve `rp_filter` **bilinçli atlandı** (Docker ağını bozmamak için).

### find / chmod / gio
- `find ~ -xdev -type f -perm -o+w` -> dünya-yazılabilir dosya taraması
- `chmod 600/700` -> `~/.ssh/config`, `~/.config/zsh/.zshenv`, `.histfile`
- `gio trash --empty` -> çöp kutusunu boşaltır

---

## 5. Ağ ve DNS

### ip
- `ip -4 -o addr show scope global` -> arayüz IP'leri (wlp2s0: 192.168.1.14/24)
- `ip route` -> varsayılan gateway 192.168.1.1

### ss
Dinlenen portlar: 22, 137-138, 139, 445, 1714-1764, 22000, 5353 (53 kapandı).

### resolvectl / getent
- `resolvectl status` -> DNS çözümleyici durumu
- `getent hosts debian.org` -> DNS testi

### dnsmasq (kapatıldı)
53/udp'de özel config olmadan çalışıyordu; kapatıldı, DNS'i NetworkManager sağlıyor.

---

## 6. Donanım, güç ve performans

### tlp / tlp-rdw / tlp-stat
- `sudo apt install tlp tlp-rdw thermald`, `systemctl enable --now tlp thermald`
- `sudo systemctl disable --now power-profiles-daemon` (TLP ile çakışır)
- `sudo tlp-stat -s` -> State/Mode/AC-BAT
- Yapılandırma: `/etc/tlp.conf`

### thermald
Intel CPU ısı yönetimi (Haswell i7-4700MQ).

### zram-tools / zramctl / swapon
- zram: RAM'de sıkıştırılmış swap (`/dev/zram0`)
- `zramctl`, `swapon --show` (öncelik 100 -> disk swap'ten önce)
- `/etc/default/zramswap`: `ALGO=zstd`, `PERCENT=25`; `sudo systemctl restart zramswap`

### sensors (lm-sensors)
`sensors` -> coretemp/acpitz sıcaklıkları.

### df / du / free / lsblk
- `df -h /` -> disk doluluğu
- `du -h --max-depth=1 ~ | sort -hr` -> dizin boyutları
- `du -sh ~/.cache ~/.npm ~/.local/share/Trash`
- `free -h` -> RAM/swap
- `lsblk -o NAME,SIZE,FSTYPE,LABEL,MOUNTPOINTS` -> disk/partisyon/bağlama noktaları

### powertop
Kurulu; enerji tüketimi analizi için (henüz kullanılmadı).

### fancontrol
Fan kontrol servisi; şu an inaktif, `systemctl --failed` boş.

### systemd-analyze security
Servis başına sertleştirme puanı (`systemd-analyze security servis`); lynis içinden listelendi.

---

## 7. Konteyner

### docker
- `docker images`, `docker ps -a`, `docker volume ls`, `docker system df`
- `docker info` -> Logging Driver, Live Restore, Docker Root Dir
- `docker container prune`, `docker image prune -a`, `docker volume prune` (kullanıcı isteğiyle dokunulmadı; container/volume'lara dokunulmuyor)
- `/etc/docker/daemon.json` (uygulandı): `log-driver: json-file`, `log-opts: max-size 10m, max-file 3`, `live-restore: true`
- `sudo systemctl restart docker` sonrası `docker info` -> `Live Restore Enabled: true`; durmuş 2 container yerinde kaldı, `systemctl --failed` boş.

---

## 8. Yedekleme

### restic
Şifreli, dedup'lu, artımlı yedek.
- `sudo apt install restic`
- Ortam: `RESTIC_REPOSITORY=~/backups/restic-test`, `RESTIC_PASSWORD_COMMAND="secret-tool lookup service restic-backup"`
- `restic init` -> repo oluşturur
- `restic backup <yol> --exclude='node_modules' --exclude='.venv' --exclude='__pycache__' --exclude='.cache'`
- `restic snapshots`, `restic check` ("no errors were found")
- `restic restore latest --target /tmp/restore-test`
- `restic forget --keep-daily 7 --keep-weekly 4 --keep-monthly 6 --prune` (ileride timer ile)
- Test: 1313 dosya, 701 MiB yedeklendi; `restic check` -> "no errors were found"; `restic restore latest --target /tmp/restore-test` -> `diff -r` farkı yok; test repo `rm -rf ~/backups/restic-test` ile silindi.
- Parola keyring'de: `service restic-backup`.
- Sonraki adım: gerçek hedef (harici disk/NAS) + `restic.timer`/systemd unit'i; şu an zamanlanmış yedek yok.

---

## 9. Git ve GitHub

### git
- `git config --global --list`
- `git config --global --unset credential.helper` -> `store` kaldırıldı
- `git config --global gpg.format ssh`, `user.signingkey ~/.ssh/id_ed25519.pub`, `commit.gpgsign true`
- İmza doğrulama: `~/.config/git/allowed_signers` (644) içinde `m.osama.kanjo2007@gmail.com ssh-ed25519 <pub anahtar>`; `git config --global gpg.ssh.allowedSignersFile ~/.config/git/allowed_signers`
- `git log --show-signature -1` -> `Good "git" signature for m.osama.kanjo2007@gmail.com with ED25519 key SHA256:...`
- Test akışı: `git init -q`, dosya ekle, `git commit -q -m test`, `git log --show-signature -1`, test dizinini sil
- Not: `allowed_signers` olmadan git "needs to be configured" hatası verir ve imza doğrulanamaz (commit imzasız değildir).

### gh (GitHub CLI)
- `gh auth status` (hesap `usama-kanjo`, token keyring'de)
- `gh auth setup-git` -> github.com/gist için `gh auth git-credential` helper
- `gh ssh-key add ~/.ssh/id_ed25519.pub --type signing` (`admin:ssh_signing_key` scope'u ile); GitHub'da signing key eklendi, push eden imzalı commit'ler "Verified" görünür.

---

## 10. Dosya, metin ve kabuk

### Temel dosya araçları
`ls`, `stat`, `mkdir`, `cp`, `rm`, `chmod`, `head`, `tail`, `nvim`, `diff -r`, `file`.

### grep
- `grep -rIlF -- "$PW" ~/.local/share/klipper ~/.config ~/.cache/drkonqi` -> parola sızıntısı taraması
- `grep -E`, `grep -n` -> dosya/ayar arama

### zsh yapılandırması
- Dosyalar: `~/.config/zsh/.zshrc` (ZDOTDIR), `~/.config/zsh/.zshenv`, `~/.config/zsh/.histfile` (600)
- Geçmiş: `HISTFILE`, `HISTSIZE/SAVEHIST=100000`,
  `setopt INC_APPEND_HISTORY SHARE_HISTORY HIST_IGNORE_SPACE HIST_REDUCE_BLANKS HIST_IGNORE_DUPS`
- `exec zsh` -> kabuğu yeniden başlatır
- `type sf` -> fonksiyon/alias tanımını gösterir
- `time zsh -i -c exit` -> kabuk açılış süresi
- Eklentiler: P10k instant prompt, zoxide, fzf, fastfetch

### sf() (kendi fonksiyonumuz)
`secret-tool lookup service master-password | ~/.local/bin/xclip-secret 20`
-> parolayı 20 sn panoya koyar, Klipper geçmişine yazmaz, süre bitince pano boşalır.

### ntfy-mesaj (kendi fonksiyonumuz)
Uzun komutların sonucunu telefona bildirir (`update`, indirme vb.).

---

## 11. Sık kullanılan yollar

| Yol | Amaç |
|---|---|
| `~/.config/zsh/.zshrc` | zsh ayarları, `sf()`, `update()`, `yt()` |
| `~/.config/zsh/.zshenv` | boş (600); eskiden master_password |
| `~/.config/zsh/.histfile` | geçmiş (600) |
| `~/.local/bin/xclip-secret` | pano yardımcısı (C) |
| `~/.local/bin/xclip-secret.c` | kaynak |
| `~/.config/klipperrc` | Klipper ayarları |
| `~/.local/share/klipper/` | Klipper geçmişi (sqlite + data) |
| `~/.config/kdeconnect/.../config` | KDE Connect cihaz ayarları |
| `~/.gitconfig` | git kullanıcı/alias, SSH imza ayarları |
| `~/.config/git/allowed_signers` | SSH imza doğrulama anahtarı |
| `~/.ssh/config`, `~/.ssh/authorized_keys` | SSH |
| `/etc/ssh/sshd_config.d/99-hardening.conf` | SSH sunucu sertleştirme |
| `/etc/apt/sources.list` | APT kaynakları |
| `/etc/ufw/user.rules` | ufw kuralları |
| `/etc/fail2ban/jail.local` | fail2ban sshd jail'i |
| `/etc/sysctl.d/99-hardening.conf` | kernel sertleştirme |
| `/etc/default/zramswap` | zram yapılandırması |
| `/etc/docker/daemon.json` | Docker daemon ayarları (log rotasyonu, live-restore) |
| `/etc/systemd/journald.conf.d/99-limit.conf` | journal boyut sınırı |
| `/var/log/lynis.log`, `lynis-report.dat` | Lynis raporu |
