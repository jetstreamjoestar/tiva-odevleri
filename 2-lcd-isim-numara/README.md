# 2. Ödev: LCD'ye isim ve okul numarası yazma

[Önceki: LED](../1-led-surme/README.md) | [Ana sayfa](../README.md) | [Sonraki: Saat](../3-timer-saat/README.md)

16x2 LCD'nin üst satırına isim, alt satırına okul numarası ortalanarak yazılır. 3 saniye sonra ekran temizlenir ve bir yazı sağdan sola kayar.

## Bağlantı

![LCD bağlantı şeması](baglanti.svg)

| LCD pini | Bağlandığı yer | Görevi |
|---|---|---|
| 1 VSS | GND | Toprak |
| 2 VDD | +5V (VBUS) | Besleme |
| 3 V0 | Potun orta ucu | Ekran kontrastı; potun diğer iki ucu +5V ve GND'ye bağlıdır |
| 4 RS | PB0 | 0: komut, 1: karakter |
| 5 RW | GND | LCD'ye sadece yazılır |
| 6 E | PB1 | LCD veriyi bu pinin düşen kenarında okur |
| 7-10 D0-D3 | Boş | 4 bit modda kullanılmaz |
| 11-14 D4-D7 | PB4-PB7 | Veri |
| 15 A | Direnç (R) üzerinden +5V | Arka ışık |
| 16 K | GND | Arka ışık |

## Gerçek devre

<img src="devre.jpg" alt="LCD'de isim ve numara" width="500">

İsim ve numara ekrandayken çekildi. Sağdaki pot ekran kontrastını ayarlar.

## Kod nasıl çalışıyor: [`main.c`](main.c)

**Kontrast:** Potu çevirmek V0 gerilimini değiştirir. Ekran boş ya da tamamen dolu kare görünüyorsa önce pot ayarlanır.

**4 bit mod:** Her bayt iki parçada gönderilir, önce üst 4 bit, sonra alt 4 bit. Böylece 8 yerine 4 veri pini yeter.

```c
void komut(uint8_t komut){
    GPIOPinWrite(LCD_PORT, LCD_RS, 0);   // RS = 0: komut
    yarim(komut);                        // üst 4 bit
    yarim(komut << 4);                   // alt 4 bit
    bekle(2);
}
```

**Başlatma:** LCD'nin hangi modda açıldığı bilinmediği için üç kez `0x30` gönderilir, sonra `0x20` ile 4 bit moda geçilir.

| Komut | Anlamı |
|---|---|
| `0x28` | 4 bit, 2 satır |
| `0x0C` | Ekran açık, imleç kapalı |
| `0x06` | İmleç her karakterden sonra sağa gider |
| `0x01` | Ekranı temizle |
| `0x80 + sütun` | 1. satıra git |
| `0xC0 + sütun` | 2. satıra git |
| `0x18` | Ekranı bir adım sola kaydır |

**Ortalama:** Satır 16 karakter olduğu için yazı `(16 - uzunluk) / 2` sütunundan başlar.

**Programın sırası:** İmleç 3 kez yanıp söner, isim ve numara yazılır, 3 saniye beklenir, ekran temizlenir ve yazı 250 ms aralıklarla kayar.
