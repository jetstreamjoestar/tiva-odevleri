# 3. Ödev: Timer kesmesi ile saat

[Önceki: LCD](../2-lcd-isim-numara/README.md) | [Ana sayfa](../README.md) | [Sonraki: UART](../4-uart-veri-saat/README.md)

Timer0 her saniye bir kesme üretir. Saat bu kesmede ilerler ve LCD'nin üst satırında `SS:DD:SS` biçiminde görünür. Kart açıldığında saat 00:00:00'dan başlar, SW1'e basınca sıfırlanır.

## Bağlantı

![Saat devresi](baglanti.svg)

LCD bağlantısı [2. ödevle](../2-lcd-isim-numara/README.md#bağlantı) aynıdır. Mavi LED ve SW1 kartın üzerindedir.

## Gerçek devre

<img src="devre.jpg" alt="LCD'de çalışan saat ve yanan mavi LED" width="400">

Saat 45. saniyedeyken çekildi. Karttaki mavi LED de yanıyor.

## Kod nasıl çalışıyor: [`main.c`](main.c)

```mermaid
flowchart LR
    T["Timer0 kesmesi, 1 saniyede bir"] --> S["Saniye, dakika ve saati ilerlet"]
    S --> B["guncelle = true"]
    P["SW1 kesmesi"] --> Z["Saati sıfırla"]
    Z --> B
    B --> D["Ana döngü LCD'ye yazar"]
```

**1 saniyelik kesme:** Timer sistem saatiyle sayar. 40 MHz'de 40.000.000 çevrim tam 1 saniyedir. Sayım 0'ı da içerdiği için 1 çıkarılır.

```c
TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1);
```

**Saatin ilerlemesi:** Saniye 60 olunca dakika, dakika 60 olunca saat artar. Saat 24 olunca 0'a döner.

**LCD'ye neden kesmede yazılmıyor:** LCD'ye yazmak milisaniyeler sürer ve kesmenin kısa olması gerekir. Kesme sadece `guncelle` bayrağını kaldırır, yazma işini ana döngü yapar.

**SW1:** PF4'ün düşen kenarında kesme oluşur ve saat sıfırlanır.

**Mavi LED:** Her saniye durum değiştirir, timer'ın çalıştığını gösterir.
