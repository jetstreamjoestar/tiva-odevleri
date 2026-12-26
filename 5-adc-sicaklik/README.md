# 5. Ödev: ADC ile sıcaklık ölçme

[Önceki: UART](../4-uart-veri-saat/README.md) | [Ana sayfa](../README.md)

LM35 sıcaklık sensörünün gerilimi saniyede bir ADC ile okunur. Sıcaklık hem LCD'nin üst satırına yazılır hem de UART ile bilgisayardaki C# formuna gönderilir. 4. ödevdeki saat ve metin gönderme de çalışmaya devam eder.

## Bağlantı

![ADC devresi](baglanti.svg)

| LM35 bacağı | Bağlandığı yer |
|---|---|
| 1 +Vs | +5V (VBUS) |
| 2 Vout | PE3 (AIN0) |
| 3 GND | GND |

Bacak sırası, sensörün düz yüzü size bakarken soldan sağadır. **+Vs ile GND ters bağlanırsa sensör ısınır ve bozulabilir.**

LCD bağlantısı [2. ödevle](../2-lcd-isim-numara/README.md#bağlantı) aynıdır.

**LM35'in GND'si ayrı kabloyla doğrudan karta gitmelidir.** Arka ışıkla aynı GND kablosunu paylaşınca sıcaklık yaklaşık 40 °C okundu, arka ışık kapatılınca 26 °C'ye indi. Arka ışığın akımı ortak kabloda küçük bir gerilim oluşturur, LM35 de her 10 mV'u 1 °C gösterir.

## Gerçek devre

<img src="devre.jpg" alt="Aynı sıcaklık LCD'de ve C# formunda" width="400">

LCD ve form aynı anda 27.9 °C gösteriyor.

## Ölçüm nasıl yapılıyor

```mermaid
flowchart LR
    T["Timer0, 1 saniyede bir"] --> A["ADC'yi başlat"]
    A --> K["ADC kesmesi: 4 ölçümün ortalaması"]
    K --> H["Ana döngü: mV ve sıcaklık hesabı"]
    H --> L["LCD'ye yaz"]
    H --> U["UART ile bilgisayara gönder"]
```

ADC 12 bittir, yani 0 - 3,3 V arasını 0 - 4095 sayısına çevirir. LM35 her derece için 10 mV verir.

| Adım | Formül | Örnek |
|---|---|---|
| Gerilim | `mv = ort * 3300 / 4096` | 315 → 253 mV |
| Tam kısım | `mv / 10` | 25 |
| Ondalık | `mv % 10` | 3 |

Sonuç 25,3 °C olur. ADC'nin bir adımı yaklaşık 0,8 mV'tur, bu da yaklaşık 0,08 °C'ye karşılık gelir.

## Tiva kodu: [`tiva/main.c`](tiva/main.c)

- **4 ölçüm:** ADC0'ın 1 numaralı sıralayıcısı (sequencer) her tetiklemede PE3'ü 4 kez okur. Ortalama almak gürültüyü azaltır.
- **Kesme:** Dört ölçüm bitince ADC kesmesi çalışır, ortalamayı alır ve `sicaklikgeldi` bayrağını kaldırır. LCD ve UART işini ana döngü yapar.
- **Gönderme:** Sıcaklık bilgisayara `25.3\n` biçiminde gider.

## C# formu: [`MainForm.cs`](sharpdevelop/odevv/MainForm.cs)

4. ödevdeki forma sıcaklık göstergesi eklendi.

```csharp
gelenveri = serialPort1.ReadLine();                // satır sonuna kadar oku: "25.3"
this.BeginInvoke(new EventHandler(sicaklikyaz));   // ekrana yazmayı forma bırak
```

- **`ReadLine`** satır sonunu beklediği için sayı yarım okunmaz.
- **`BeginInvoke`** gerekir, çünkü seri port olayı ayrı bir iş parçacığında çalışır ve formdaki yazıyı doğrudan değiştiremez.
