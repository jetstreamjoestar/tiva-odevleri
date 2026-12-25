# Tiva C ile Mikroişlemci Ödevleri

TM4C123GH6PM (Tiva C LaunchPad) ile yapılan beş ödev. Her ödevin kendi sayfasında devrenin ne yaptığı, bağlantı şeması ve kodun açıklaması var.

**Hazırlayan:** jetstreamjoestar, 0123456789

| # | Ödev | Kullanılan birimler |
|---|---|---|
| 1 | [Butonlarla LED sürme](1-led-surme/README.md) | GPIO |
| 2 | [LCD'ye isim ve okul numarası yazma](2-lcd-isim-numara/README.md) | GPIO, 16x2 LCD |
| 3 | [Timer kesmesi ile saat](3-timer-saat/README.md) | Timer0, GPIO kesmesi, LCD |
| 4 | [Bilgisayardan UART ile veri ve saat gönderme](4-uart-veri-saat/README.md) | UART0 kesmesi, LCD, C# formu |
| 5 | [ADC ile sıcaklık ölçme](5-adc-sicaklik/README.md) | ADC0 kesmesi, LM35, UART0, LCD, C# formu |

Ödevler birbirinin üzerine kuruluyor: 3. ödevdeki saat 4. ödevde bilgisayardan ayarlanıyor, 5. ödevde yanına sıcaklık ekleniyor.

## Kullanılan pinler

| Pin | Görevi | Ödevler |
|---|---|---|
| PF1 | Kırmızı LED | 1 |
| PF2 | Mavi LED, saniyede bir durum değiştirir | 3, 4, 5 |
| PF4 (SW1) | 1. ödevde süreyi artırır, sonrakilerde saati sıfırlar | 1, 3, 4, 5 |
| PF0 (SW2) | Süreyi azaltır | 1 |
| PB0, PB1 | LCD RS ve E | 2, 3, 4, 5 |
| PB4 - PB7 | LCD D4 - D7 | 2, 3, 4, 5 |
| PA0, PA1 | UART0 RX ve TX, USB üzerinden bilgisayara | 4, 5 |
| PE3 (AIN0) | LM35 çıkışı | 5 |

## Nasıl çalıştırılır

**Tiva tarafı** (Code Composer Studio 12.8, TivaWare 2.2.0.295)

1. CCS'te `TM4C123GH6PM` için "Empty Project (with main.c)" oluşturun.
2. Oluşan `main.c` dosyasının içeriğini ödevin `main.c` dosyasıyla değiştirin.
3. Include yoluna TivaWare klasörünü ekleyin: `C:\ti\TivaWare_C_Series-2.2.0.295`
4. Linker kütüphanelerine `driverlib\ccs\Debug\driverlib.lib` dosyasını ekleyin.
5. Kartı bağlayıp **Debug** ile yükleyin.

**Bilgisayar tarafı** (4. ve 5. ödev): `sharpdevelop/odevv.sln` dosyasını SharpDevelop ile açıp çalıştırın.
