#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"

#define led GPIO_PIN_1      // kırmızı led (pf1)
#define sw1 GPIO_PIN_4      // süreyi artıran buton
#define sw2 GPIO_PIN_0      // süreyi azaltan buton

#define adim 100            // her basışta değişen süre (ms)
#define minms 100           // en kısa süre
#define maxms 2000          // en uzun süre

volatile uint32_t surems = 500;     // led yanma/sönme süresi

// ms cinsinden bekleme
void bekle(uint32_t ms){

    SysCtlDelay((SysCtlClockGet()/3000) *ms);
}

// butonları kontrol eder, süreyi değiştirir
void butonkont(){

    // sw1: süreyi artır
    if(GPIOPinRead(GPIO_PORTF_BASE, sw1) == 0){

        bekle(20);      // ark (bounce) için bekle

        if(GPIOPinRead(GPIO_PORTF_BASE, sw1) == 0){     // basış gerçekse

            if(surems<maxms)
            {
                surems = surems + adim;
            }

            while(GPIOPinRead(GPIO_PORTF_BASE, sw1) == 0){}     // buton bırakılana kadar bekle

        }
    }

    // sw2: süreyi azalt
    if(GPIOPinRead(GPIO_PORTF_BASE, sw2) == 0){

        bekle(20);      // ark (bounce) için bekle

        if(GPIOPinRead(GPIO_PORTF_BASE, sw2) == 0){     // basış gerçekse

                   if(surems>minms)
                   {
                       surems = surems - adim;
                   }
                   while(GPIOPinRead(GPIO_PORTF_BASE, sw2) == 0){}     // buton bırakılana kadar bekle

               }

    }
}

// beklerken butonları da kontrol eder
void bekledinle(uint32_t ms){

    uint32_t gecen;

    for(gecen = 0; gecen < ms; gecen += 10){
        bekle(10);          // 10 ms bekle
        butonkont();        // butonlara bak
    }
}

int main(){

    // saat ayarı (pll, 40 mhz)
    SysCtlClockSet(SYSCTL_SYSDIV_5|SYSCTL_USE_PLL|SYSCTL_XTAL_16MHZ|SYSCTL_OSC_MAIN);

    // port f saatini aç ve hazır olmasını bekle
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)){

    }

    // pf0 kilidini aç
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = 0x4C4F434B;      // kilit anahtarı
    HWREG(GPIO_PORTF_BASE + GPIO_O_CR) |= sw2;              // pf0 değişikliğine izin ver
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = 0;               // tekrar kilitle

    // pin yönleri
    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, led);    // led çıkış
    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, sw1);     // sw1 giriş
    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, sw2);     // sw2 giriş

    // butonlar için dahili pull-up (basılınca 0 okunur)
    GPIOPadConfigSet(GPIO_PORTF_BASE, sw1 | sw2,GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);

    while(1){
        GPIOPinWrite(GPIO_PORTF_BASE, led, led);    // led yan
        bekledinle(surems);                         // süre kadar bekle
        GPIOPinWrite(GPIO_PORTF_BASE, led, 0);      // led sön
        bekledinle(surems);                         // süre kadar bekle
    }

}
