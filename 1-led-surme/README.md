# 1. Ödev: Butonlarla LED sürme

[Ana sayfa](../README.md) | [Sonraki: LCD](../2-lcd-isim-numara/README.md)

Kartın üzerindeki kırmızı LED yanıp söner. SW1 yanma ve sönme süresini artırır, SW2 azaltır. LED ve butonlar kartın üzerinde olduğu için harici devre gerekmez.

## Bağlantı

![Kart üzerindeki LED ve butonlar](baglanti.svg)

| Buton | Etkisi | Sınır |
|---|---|---|
| SW1 (PF4) | Süreyi 100 ms artırır, LED yavaşlar | En çok 2000 ms |
| SW2 (PF0) | Süreyi 100 ms azaltır, LED hızlanır | En az 100 ms |

Başlangıç süresi 500 ms'dir.

## Gerçek devre

<img src="devre.jpg" alt="Kırmızı LED yanarken Tiva C LaunchPad" width="500">

Kırmızı LED yanarken çekildi. Karta bağlı kablolar sonraki ödevlerdeki devreye ait, bu ödevde kullanılmıyor.

## Kod nasıl çalışıyor: [`main.c`](main.c)

```c
while(1){
    GPIOPinWrite(GPIO_PORTF_BASE, led, led);    // led yan
    bekledinle(surems);                         // beklerken butonlara bak
    GPIOPinWrite(GPIO_PORTF_BASE, led, 0);      // led sön
    bekledinle(surems);
}
```

- **Pull-up:** Butonlar GND'ye bağlıdır, dahili pull-up açılır. Basılınca pin 0 okunur.
- **PF0 kilidi:** PF0 aynı zamanda NMI pinidir ve kilitli gelir. Giriş olarak kullanmak için `GPIO_O_LOCK` yazmacıyla kilidi açılır.
- **Buton sıçraması:** Basış görülünce 20 ms beklenip pin tekrar okunur. Hâlâ 0 ise basış geçerli sayılır.
- **Tek basış, tek adım:** Kod buton bırakılana kadar bekler, böylece basılı tutmak süreyi art arda değiştirmez.
- **Bekleme sırasında buton:** Bekleme 10 ms'lik parçalara bölünür ve her parçada butonlara bakılır, böylece basışlar kaçmaz.
