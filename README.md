# Yıldız tozundan buket 🌹

Yıldız tozundan oluşan, 37 gülü tek tek açan 15 saniyelik dikey video (1080×1920, 30 fps, sesli).
Görüntü de müzik de tamamen kodla üretilir; hazır görsel, model ya da ses dosyası kullanılmaz.

![Buket](onizleme.jpg)

**Canlı izle:** https://zendybeatz.github.io/Loveme/

## Kurulum

Python 3.9+, bir C derleyicisi (gcc veya clang) ve ffmpeg gerekir.

```bash
# Ubuntu / Debian
sudo apt install gcc ffmpeg
# macOS
xcode-select --install && brew install ffmpeg

pip install -r requirements.txt
```

## Çalıştırma

```bash
python buket.py
```

`buket.mp4` oluşur. İki çekirdekli bir makinede yaklaşık 5 dakika sürer.

| Komut | Ne yapar |
|---|---|
| `python buket.py --mesaj "iyi ki varsın"` | Son satırdaki yazıyı değiştirir |
| `python buket.py --kare 420` | Video yerine tek kare çizer, hızlı önizleme |
| `python buket.py --cikti hediye.mp4` | Çıktı adını değiştirir |
| `python buket.py --is 4` | Paralel işlem sayısını seçer |

## Dosyalar

- `buket.c`: 3B sahne. Güller, kâğıt, kurdele, ışık, gölge, parçacıklar
- `buket.py`: kod penceresi, videonun birleştirilmesi, komut satırı
- `muzik.py`: müziğin sentezi
- `docs/`: GitHub Pages'te yayınlanan izleme sayfası
- `fonts/`: JetBrains Mono (SIL Open Font License, `fonts/OFL.txt`)

Videoda yazılan kod temsilîdir; asıl çizimi `buket.c` yapar.
