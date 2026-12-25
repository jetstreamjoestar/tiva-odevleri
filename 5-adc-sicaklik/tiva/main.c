#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_ints.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/timer.h"
#include "driverlib/interrupt.h"
#include "driverlib/pin_map.h"
#include "driverlib/uart.h"
#include "driverlib/adc.h"

#define LCD_PORT GPIO_PORTB_BASE
#define LCD_RS GPIO_PIN_0       // komut/veri seçimi
#define LCD_E GPIO_PIN_1        // enable darbesi
#define LCD_DATA (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)   // d4-d7

volatile uint8_t sn = 0, dk = 0, sa = 0;
volatile bool guncelle = true;      // lcd'yi yenileme bayrağı

volatile uint8_t mod = 0;    // 0: # bekliyorum, 1: saatin harflerini topluyorum
volatile uint8_t sira = 0;   // gelen harf dizide kaçıncı yere konacak
char gelen[8];               // harflerin biriktiği 8 kutu

char isim[17] = "                ";   // tırnak içinde 16 boşluk
volatile bool isimgeldi = false;      // isim tamamlandı bayrağı

uint32_t dizi[4];                     // adc'nin 4 olcumu
volatile uint32_t ort = 0;            // 4 olcumun ortalamasi
volatile bool sicaklikgeldi = false;  // yeni olcum hazir bayragi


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
void komut(uint8_t k){

    GPIOPinWrite(LCD_PORT, LCD_RS, 0);
    yarim(k);               // üst 4 bit
    yarim(k << 4);          // alt 4 bit
    bekle(2);
}

// veri (karakter) gönderir (rs = 1)
void veri(uint8_t v){

    GPIOPinWrite(LCD_PORT, LCD_RS, LCD_RS);
    yarim(v);               // üst 4 bit
    yarim(v << 4);          // alt 4 bit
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

// imleci satır/sütuna götürür (satır 1-2, sütun 0'dan başlar)
void git(uint8_t satir, uint8_t sutun){

    if(satir == 1) komut(0x80 + sutun);

    else komut(0xC0 + sutun);
}

// ekranı temizler
void temizle(void){

    komut(0x01);
    bekle(2);
}

// yazı yazar
void yaz(const char *s){

    while(*s) veri(*s++);
}

// 0-99 arası sayıyı iki hane olarak yazar (örn. 5 -> "05")
void iki_hane(uint8_t n){

    veri('0' + n / 10);
    veri('0' + n % 10);
}


// timer0a kesmesi: her saniye çalışır
void timerkesmesifonk(void){

    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);

    // mavi led her saniye yanıp söner (kesme içinde bekleme yok)
    GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_2, ~GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_2));

    sn++;

    if(sn == 60){
        dk++; sn = 0;
        if(dk == 60){
            sa++; dk = 0;
            if(sa == 24){
                sa = 0;
            }
        }
    }

    guncelle = true;

    ADCProcessorTrigger(ADC0_BASE, 1);  // her saniye lm35'i olc
}

// pf4 (sw1) kesmesi: butona basınca saati sıfırlar
void portfkesmesi(void){

    GPIOIntClear(GPIO_PORTF_BASE, GPIO_PIN_4);

    sn = 0; dk = 0; sa = 0;
    guncelle = true;
}

// uart0 kesmesi: bilgisayardan veri gelince çalışır
void uartkesmesi(void){

    UARTIntClear(UART0_BASE, UART_INT_RX | UART_INT_RT);   // bayrakları temizle

    while(UARTCharsAvail(UART0_BASE)){                     // bekleyen harf oldukça

        char c = UARTCharGet(UART0_BASE);

        if(c == '#'){
            mod = 1;
            sira = 0;
        }
        else if(c == '*'){                          // isim gelecek, hazırlan
            uint8_t i;
            for(i = 0; i < 16; i++) isim[i] = ' ';  // eski ismi sil
            mod = 2;
            sira = 0;
        }
        else if(mod == 2){                          // ismin harfleri geliyor
            if(c == '\n'){                          // isim bitti
                isimgeldi = true;
                mod = 0;
            }
            else if(sira < 16){                     // lcd satırı 16 harf
                isim[sira] = c;
                sira++;
            }
        }
        else if(mod == 1){
            gelen[sira] = c;
            sira++;

            if(sira == 8){
                uint8_t s = (gelen[0] - '0') * 10 + (gelen[1] - '0');
                uint8_t d = (gelen[3] - '0') * 10 + (gelen[4] - '0');
                uint8_t n = (gelen[6] - '0') * 10 + (gelen[7] - '0');

                if(s < 24 && d < 60 && n < 60){     // geçerli bir saat mi?
                    sa = s; dk = d; sn = n;
                    guncelle = true;
                }                                   // geçerlilik if'i bitti
                mod = 0;
            }                                       // if(sira == 8) bitti
        }                                           // else if bitti
    }                                               // while bitti
}                                                   // fonksiyon bitti


// adc0 sequencer 1 kesmesi: 4 olcum bitince calisir
void adckesmesi(void){

    ADCIntClear(ADC0_BASE, 1);                  // bayragi temizle
    ADCSequenceDataGet(ADC0_BASE, 1, dizi);     // 4 sonucu al

    ort = (dizi[0]+dizi[1]+dizi[2]+dizi[3])/4;  // ortalama
    sicaklikgeldi = true;                       // while(1)'e haber ver
}


int main(void)
{
    // 40 mhz
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);  //port B
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);  //port F
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0); //timer0
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);  //uart
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);  //port A
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOE);  //port E
    SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);   //adc
    while(SysCtlPeripheralReady(SYSCTL_PERIPH_ADC0)==0){}
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)){}
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOE)){}
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)){}
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0)){}
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_UART0)){}
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA)){}


    //adc ayar


       ADCSequenceConfigure(ADC0_BASE, 1, ADC_TRIGGER_PROCESSOR, 0);
       ADCSequenceStepConfigure(ADC0_BASE, 1, 0, ADC_CTL_CH0);
       ADCSequenceStepConfigure(ADC0_BASE, 1, 1, ADC_CTL_CH0);
       ADCSequenceStepConfigure(ADC0_BASE, 1, 2, ADC_CTL_CH0);
       ADCSequenceStepConfigure(ADC0_BASE, 1, 3, ADC_CTL_CH0|ADC_CTL_IE|ADC_CTL_END);

       ADCSequenceEnable(ADC0_BASE, 1);


       GPIOPinTypeADC(GPIO_PORTE_BASE, GPIO_PIN_3);

       ADCIntRegister(ADC0_BASE, 1, adckesmesi);   // olcum bitince bu fonksiyona git
       ADCIntEnable(ADC0_BASE, 1);

       uint32_t mv;


    // lcd pinleri
    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA);

    // portf: led çıkış, buton giriş
    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3);
    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, GPIO_PIN_4);
    GPIOPadConfigSet(GPIO_PORTF_BASE, GPIO_PIN_4, GPIO_STRENGTH_4MA, GPIO_PIN_TYPE_STD_WPU);

    LCD_BASLAT();
    git(1, 0);


    // uart ayarlamaları
    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);

    UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), 9600,
                            UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE);

    UARTEnable(UART0_BASE);
    UARTIntRegister(UART0_BASE, uartkesmesi);           // kesme gelince bu fonksiyona git
    UARTIntEnable(UART0_BASE, UART_INT_RX | UART_INT_RT);


    // timer0a: 1 saniyelik periyodik kesme
    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1);
    TimerIntRegister(TIMER0_BASE, TIMER_A, timerkesmesifonk);
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);

    // pf4 düşen kenar kesmesi
    GPIOIntTypeSet(GPIO_PORTF_BASE, GPIO_PIN_4, GPIO_FALLING_EDGE);
    GPIOIntRegister(GPIO_PORTF_BASE, portfkesmesi);
    GPIOIntClear(GPIO_PORTF_BASE, GPIO_PIN_4);
    GPIOIntEnable(GPIO_PORTF_BASE, GPIO_INT_PIN_4);

    IntMasterEnable();
    TimerEnable(TIMER0_BASE, TIMER_A);

    while(1){

        if(isimgeldi){
            isimgeldi = false;
            git(2, 0);          // 2. satırın başı
            yaz(isim);
        }

        if(guncelle){
            guncelle = false;

            uint8_t s = sa, d = dk, n = sn;     // tutarlı okuma için kopya

            git(1, 0);                          // 1. satırın başı
            iki_hane(s); veri(':');
            iki_hane(d); veri(':');
            iki_hane(n);
        }

        if(sicaklikgeldi){
            sicaklikgeldi = false;

            mv = ort * 3300 / 4096;             // 0-4095 -> 0-3300 mV

            // lm35: 10 mV = 1 derece, yani 253 mV = 25.3 C
            git(1, 10);                         // 1. satir, 10. sutun
            iki_hane(mv / 10);                  // tam kisim: 25
            veri('.');
            veri('0' + mv % 10);                // ondalik: 3
            veri(0xDF);                         // derece isareti
            veri('C');

            // sicakligi bilgisayara gonder: "25.3" ve satir sonu
            UARTCharPut(UART0_BASE, '0' + (mv / 10) / 10);   // onlar basamagi: 2
            UARTCharPut(UART0_BASE, '0' + (mv / 10) % 10);   // birler basamagi: 5
            UARTCharPut(UART0_BASE, '.');
            UARTCharPut(UART0_BASE, '0' + mv % 10);          // ondalik: 3
            UARTCharPut(UART0_BASE, '\n');                   // "bitti" isareti
        }
    }
}
