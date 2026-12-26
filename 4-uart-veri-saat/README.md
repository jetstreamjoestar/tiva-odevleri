# 4. Ödev: Bilgisayardan UART ile veri ve saat gönderme

[Önceki: Saat](../3-timer-saat/README.md) | [Ana sayfa](../README.md) | [Sonraki: ADC](../5-adc-sicaklik/README.md)

SharpDevelop'ta yazılan C# formu, Tiva'ya seri porttan iki şey gönderir: bilgisayarın saati ve kullanıcının yazdığı metin. Saat LCD'nin üst satırına, metin alt satırına yazılır. Saat gönderildikten sonra Tiva kendi timer'ıyla saymaya devam eder.

## Bağlantı

![UART devresi](baglanti.svg)

LCD bağlantısı [2. ödevle](../2-lcd-isim-numara/README.md#bağlantı) aynıdır. UART0, kartın USB kablosundan bilgisayara sanal COM port olarak gelir. Ayrı bir seri kablo gerekmez.

## Gerçek devre

<img src="devre.jpg" alt="Formdan gönderilen saat ve metin LCD'de" width="400">

Formdan gönderilen metin LCD'nin alt satırında. Saat 14:04:59'da gönderildi, Tiva oradan saymaya devam ediyor.

## Haberleşme kuralı

Bağlantı ayarı 9600 baud, 8 veri biti, eşlik yok, 1 stop bitidir. Tiva gelen verinin ne olduğunu ilk karakterden anlar:

| Gönderilen | Anlamı | Nasıl biter |
|---|---|---|
| `#14:25:30` | Saat | 8 karakter dolunca |
| `*Ahmet\n` | Metin, en çok 16 karakter | `\n` gelince |

```mermaid
%%{init: {"sequence": {"mirrorActors": false}}}%%
sequenceDiagram
    participant PC as Bilgisayar
    participant T as Tiva
    participant L as LCD
    PC->>T: Saat (14:25:30)
    T->>L: 1. satıra saati yaz
    PC->>T: Metin (Ahmet)
    T->>L: 2. satıra metni yaz
```

## Tiva kodu: [`tiva/main.c`](tiva/main.c)

Her karakter geldiğinde UART kesmesi çalışır. `mod` değişkeni ne beklendiğini tutar:

| `mod` | Durum |
|---|---|
| 0 | `#` veya `*` bekleniyor |
| 1 | Saatin 8 karakteri toplanıyor |
| 2 | Metin toplanıyor |

Karakterler sayıya `'0'` çıkarılarak çevrilir. Saat 24'ten, dakika ve saniye 60'tan küçük değilse gelen değer kullanılmaz.

```c
uint8_t s = (gelen[0] - '0') * 10 + (gelen[1] - '0');   // "14" -> 14
```

## C# formu: [`MainForm.cs`](sharpdevelop/odevv/MainForm.cs)

| Kontrol | Görevi |
|---|---|
| Port numarası kutusu | COM portu, örneğin `COM6` |
| Port Ac / Port Kapa | Bağlantıyı açar ve kapatır |
| Gonder | Kutudaki metni `*` ile gönderir |
| saat guncelle | Bilgisayarın saatini `#` ile gönderir |

## Deneme

1. Kartı bağlayın ve Aygıt Yöneticisi'nden "Stellaris Virtual Serial Port" satırının COM numarasına bakın.
2. Formda numarayı `COM6` biçiminde yazıp **Port Ac**'a basın.
3. **saat guncelle**'ye basın, LCD'deki saat bilgisayarınkiyle aynı olur.
4. Bir metin yazıp **Gonder**'e basın, metin alt satırda görünür.
