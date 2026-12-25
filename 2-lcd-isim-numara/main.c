#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include <string.h>

#define LCD_PORT GPIO_PORTB_BASE
#define LCD_RS GPIO_PIN_0       // komut/veri seçimi
#define LCD_E GPIO_PIN_1        // enable darbesi
#define LCD_DATA (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)   // d4-d7

// ms cinsinden bekleme
void bekle(uint32_t ms){

    SysCtlDelay((SysCtlClockGet() / 3000) * ms);
}

// 4 bit gönderir (üst yarı)
void yarim(uint32_t veri){

    GPIOPinWrite(LCD_PORT, LCD_DATA, veri & 0xF0);      // sadece üst 4 bit
    GPIOPinWrite(LCD_PORT, LCD_E, LCD_E);               // e = 1
    bekle(2);
    GPIOPinWrite(LCD_PORT, LCD_E, 0);                   // e = 0, lcd veriyi okur
    bekle(2);
}

// komut gönderir (rs = 0)
void komut(uint8_t komut){

    GPIOPinWrite(LCD_PORT, LCD_RS, 0);
    yarim(komut);           // üst 4 bit
    yarim(komut <<4);       // alt 4 bit
    bekle(2);
}

// lcd başlatma
void LCD_BASLAT(void){

    GPIOPinWrite(LCD_PORT, LCD_RS | LCD_E, 0);

    bekle(50);              // açılışta bekle
    yarim(0x30);            // üç kez 0x30
    bekle(5);
    yarim(0x30);
    bekle(5);
    yarim(0x30);
    bekle(5);

    yarim(0x20);            // 4 bit moda geç
    bekle(5);

    komut(0x28);            // 4 bit, 2 satır
    komut(0x0C);            // ekran açık, imleç kapalı
    komut(0x06);            // imleç sağa ilerler
    komut(0x01);            // ekranı temizle
    bekle(5);
}

// tek karakter yazar (rs = 1)
void karakter(char c){

    GPIOPinWrite(LCD_PORT, LCD_RS, LCD_RS);
    yarim(c);               // üst 4 bit
    yarim(c << 4);          // alt 4 bit
    bekle(2);
}

// imleci satır/sütuna götürür (satır 1-2, sütun 0'dan başlar)
void git(uint8_t satir, uint8_t sutun){

    if(satir == 1) komut(0x80 + sutun);

    else komut(0xC0 + sutun);
}

// metni harf harf yazar
void yazi(const char *s){

    while (*s) karakter(*s++);
}

// ekranı temizler
void temizle(void){

    komut(0x01);
    bekle(2);
}

int main(){

    // saat ayarı (pll, 40 mhz)
    SysCtlClockSet(SYSCTL_SYSDIV_5|SYSCTL_USE_PLL|SYSCTL_XTAL_16MHZ|SYSCTL_OSC_MAIN);

    // port b saatini aç
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)){}

    // lcd pinleri çıkış
    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_DATA|LCD_E|LCD_RS);

    LCD_BASLAT();

    const char *isim="jetstreamjoestar";
    const char *no="0123456789";

    git(1,8);

    // imleci 3 kez yakıp söndür
    komut(0x0E);            // imleç açık
    bekle(500);
    komut(0x0C);            // imleç kapalı
    bekle(500);
    komut(0x0E);
    bekle(500);
    komut(0x0C);
    bekle(500);
    komut(0x0E);
    bekle(500);
    komut(0x0C);
    bekle(500);

    // isim ve numarayı ortalayarak yaz
    git(1, (16 - strlen(isim)) / 2); yazi(isim);
    git(2, (16 - strlen(no)) / 2); yazi(no);

   bekle(3000);             // 3 sn göster

   temizle();

   git(2,17);               // ekranın sağında, görünmeyen alan
   yazi("Mikroislemciler Dersi");

   int i;

   // ekranı sola kaydır (16 sütun + yazı uzunluğu kadar)
   for(i=0; i< 16+21; i++){

       komut(0x18);         // 1 adım sola kaydır
       bekle(250);          // adımlar arası bekleme

   }


}
