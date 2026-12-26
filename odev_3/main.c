#include "stdint.h"
#include "stdbool.h"
#include "inc/hw_types.h"
#include "inc/hw_memmap.h"
#include "inc/hw_ints.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.c"
#include "driverlib/timer.h"
#include "driverlib/timer.c"
#include "driverlib/interrupt.h"

#define LCD_PORT    GPIO_PORTB_BASE
#define LCD_RS      GPIO_PIN_0
#define LCD_E       GPIO_PIN_1
#define LCD_DATA    (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

// Kesmede ve main'de birlikte kullanildigi icin volatile
volatile int sn = 0, dk = 0, sa = 0;

void timerkesmesifonk(void)
{
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);

    sn++;
    if (sn == 60) {
        sn = 0;
        dk++;
        if (dk == 60) {
            dk = 0;
            sa++;
            if (sa == 24) {
                sa = 0;
            }
        }
    }
}

void bekle_ms(uint32_t ms) { SysCtlDelay((SysCtlClockGet() / 3000) * ms); }

void LCD_Yarim(uint8_t veri) // ust 4 biti PB4-PB7'ye yazar, E darbesi verir
{
    GPIOPinWrite(LCD_PORT, LCD_DATA, veri & 0xF0);
    GPIOPinWrite(LCD_PORT, LCD_E, LCD_E);
    SysCtlDelay(40);
    GPIOPinWrite(LCD_PORT, LCD_E, 0);
    SysCtlDelay(40);
}

void LCD_Komut(uint8_t komut) // RS = 0
{
    GPIOPinWrite(LCD_PORT, LCD_RS, 0);
    LCD_Yarim(komut);
    LCD_Yarim(komut << 4);
    bekle_ms(2);
}

void LCD_Karakter(char c) // RS = 1
{
    GPIOPinWrite(LCD_PORT, LCD_RS, LCD_RS);
    LCD_Yarim(c);
    LCD_Yarim(c << 4);
    bekle_ms(2);
}

void LCD_Yazi(const char *s) { while (*s) LCD_Karakter(*s++); }

void LCD_Git(uint8_t satir, uint8_t sutun)
{
    if (satir == 1) LCD_Komut(0x80 + sutun);
    else            LCD_Komut(0xC0 + sutun);
}

void LCD_Baslat(void)
{
    bekle_ms(20);
    GPIOPinWrite(LCD_PORT, LCD_RS, 0);

    LCD_Yarim(0x30); bekle_ms(5);
    LCD_Yarim(0x30); bekle_ms(5);
    LCD_Yarim(0x30); bekle_ms(5);
    LCD_Yarim(0x20); bekle_ms(5);   // 4 bit moda gec

    LCD_Komut(0x28);   // 4 bit, 2 satir, 5x8
    LCD_Komut(0x0C);   // ekran acik, imlec kapali
    LCD_Komut(0x06);   // saga dogru yaz
    LCD_Komut(0x01);   // ekrani temizle
}

void LCD_Temizle(void) { LCD_Komut(0x01); }

int main(void)
{
    int s, d, h;                    // ekrana yazmak icin kopyalar
    int b4, b0;                     // butonlarin su anki durumu (1: birakik, 0: basili)
    int onceki4 = 1, onceki0 = 1;   // butonlarin bir onceki turdaki durumu

    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN); // 40 MHz

    // ---- LCD (PORTB) ----
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    SysCtlDelay(10);                                   // port hazir olsun
    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA);

    // ---- Butonlar (PORTF) ----
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    SysCtlDelay(10);                                   // port hazir olsun (kilit icin onemli)
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = 0x4C4F434B; // PF0 kilidini ac
    HWREG(GPIO_PORTF_BASE + GPIO_O_CR)  |= 0x01;
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = 0;

    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, GPIO_PIN_0 | GPIO_PIN_4);
    GPIOPadConfigSet(GPIO_PORTF_BASE, GPIO_PIN_0 | GPIO_PIN_4, GPIO_STRENGTH_4MA, GPIO_PIN_TYPE_STD_WPU);

    // ---- LCD'yi timer'dan ONCE baslat ----
    LCD_Baslat();

    // ---- Timer0: 1 saniye ----
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    SysCtlDelay(10);
    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, 40000000 / 25 - 1);        // 1 saniye
    TimerIntRegister(TIMER0_BASE, TIMER_A, timerkesmesifonk);
    IntEnable(INT_TIMER0A);
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    IntMasterEnable();
    TimerEnable(TIMER0_BASE, TIMER_A);

    while (1)
    {
        // Saati kesme araya girmeden kopyala
        IntMasterDisable();
        h = sa; d = dk; s = sn;
        IntMasterEnable();

        LCD_Git(1, 0);
        LCD_Karakter('0' + h / 10);
        LCD_Karakter('0' + h % 10);
        LCD_Karakter(':');
        LCD_Karakter('0' + d / 10);
        LCD_Karakter('0' + d % 10);
        LCD_Karakter(':');
        LCD_Karakter('0' + s / 10);
        LCD_Karakter('0' + s % 10);

        // Butonlari oku (1: birakik, 0: basili)
        b4 = (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) != 0);
        b0 = (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_0) != 0);

        // PF4 (SW1): birakildigi an +15 dakika
        if (onceki4 == 0 && b4 == 1) {
            IntMasterDisable();
            dk += 15;
            if (dk >= 60) {
                dk -= 60;
                sa = (sa + 1) % 24;
            }
            IntMasterEnable();
        }
        onceki4 = b4;

        // PF0 (SW2): birakildigi an -15 dakika
        if (onceki0 == 0 && b0 == 1) {
            IntMasterDisable();
            dk -= 15;
            if (dk < 0) {
                dk += 60;
                sa = (sa + 23) % 24;
            }
            IntMasterEnable();
        }
        onceki0 = b0;
    }
}
