#include <p18f4580.h>

#define RS          PORTCbits.RC0
#define E           PORTCbits.RC1
#define x           10
#define GREEN_LED   PORTCbits.RC3
#define RED_LED     PORTCbits.RC4
#define RFID_LENGTH 5




void delay(int a);
void Lcd_cmd(char cm);
void Lcd_Data(char dt);
void LCD_STRING(const rom char *str);
void LCD_INIT();
void ISR(void);

// Global variables
volatile char read;
volatile unsigned char data_ready = 0;



void main()
{
    char received;

    // Configure ports
    TRISD = 0x00;

    TRISCbits.RC0 = 0;
    TRISCbits.RC1 = 0;
    TRISCbits.RC3 = 0;
    TRISCbits.RC4 = 0;

    TRISCbits.RC6 = 0;  // TX
    TRISCbits.RC7 = 1;  // RX

    GREEN_LED = 0;
    RED_LED = 0;

    // UART INIT
    TXSTA = 0x24;
    RCSTA = 0x90;
    SPBRG = 0x19;

    LCD_INIT();

    LCD_STRING("RFID SYSTEM");
    delay(100);

    // INTERRUPT INIT
    PIE1bits.RCIE = 1;
    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;

    while(1)
    {
        if(data_ready == 1)
        {
            // Temporarily disable interrupts
            INTCONbits.GIE = 0;

            received = read;
            data_ready = 0;

            INTCONbits.GIE = 1;

            // Process received data
            if(received == '1')
            {
                GREEN_LED = 1;
                RED_LED = 0;

                Lcd_cmd(0x01);
                Lcd_cmd(0x80);
                LCD_STRING("Name:- Arjun");

                Lcd_cmd(0xC0);
                LCD_STRING("Present");
            }
            else
            {
                GREEN_LED = 0;
                RED_LED = 1;

                Lcd_cmd(0x01);
                Lcd_cmd(0x80);
                LCD_STRING("Access Denied");
            }
        }
    }
}


void LCD_INIT()
{
    Lcd_cmd(0x0E);    // LCD ON, Cursor ON
    Lcd_cmd(0x01);    // Clear display
    Lcd_cmd(0x06);    // Increment cursor
    Lcd_cmd(0x38);    // 8-bit, 2-line, 5x7 matrix
    Lcd_cmd(0x80);    // First row, first column
}


void LCD_STRING(const rom char *str)
{
    while(*str != '\0')
    {
        Lcd_Data(*str);
        str++;
    }
}

void Lcd_cmd(char cm)
{
    PORTD = cm;       // Put command on data pins
    RS = 0;           // Command mode
    E = 1;            // Enable HIGH
    delay(x);
    E = 0;            // Enable LOW
    delay(x);
}

void Lcd_Data(char dt)
{
    PORTD = dt;       
    RS = 1;           
    E = 1;
    delay(x);
    E = 0;
    delay(x);
}

void delay(int a)
{
    int i, j;
    for(i = 0; i < a; i++)
    for(j = 0; j < 233; j++);
}

#pragma code ISR = 0x08
#pragma interrupt ISR

void ISR(void)
{
    if(PIR1bits.RCIF == 1)
    {
        read = RCREG;

        data_ready = 1;
    }
}