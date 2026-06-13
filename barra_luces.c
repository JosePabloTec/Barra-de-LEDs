/*
 * File:   barra_luces.c
 * Author: Jose Pablo Manriquez Amavizca
 *
 * Created on June 2, 2026, 11:56 AM
 */



// PIC18F4550 Configuration Bit Settings

// 'C' source line config statements

// CONFIG1L
#pragma config PLLDIV = 1       // PLL Prescaler Selection bits (No prescale (4 MHz oscillator input drives PLL directly))
#pragma config CPUDIV = OSC1_PLL2// System Clock Postscaler Selection bits ([Primary Oscillator Src: /1][96 MHz PLL Src: /2])
#pragma config USBDIV = 1       // USB Clock Selection bit (used in Full-Speed USB mode only; UCFG:FSEN = 1) (USB clock source comes directly from the primary oscillator block with no postscale)

// CONFIG1H
#pragma config FOSC = HS        // Oscillator Selection bits (HS oscillator (HS))
#pragma config FCMEN = OFF      // Fail-Safe Clock Monitor Enable bit (Fail-Safe Clock Monitor disabled)
#pragma config IESO = OFF       // Internal/External Oscillator Switchover bit (Oscillator Switchover mode disabled)

// CONFIG2L
#pragma config PWRT = OFF       // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOR = OFF        // Brown-out Reset Enable bits (Brown-out Reset disabled in hardware and software)
#pragma config BORV = 3         // Brown-out Reset Voltage bits (Minimum setting 2.05V)
#pragma config VREGEN = OFF     // USB Voltage Regulator Enable bit (USB voltage regulator disabled)

// CONFIG2H
#pragma config WDT = OFF        // Watchdog Timer Enable bit (WDT disabled (control is placed on the SWDTEN bit))
#pragma config WDTPS = 32768    // Watchdog Timer Postscale Select bits (1:32768)

// CONFIG3H
#pragma config CCP2MX = ON      // CCP2 MUX bit (CCP2 input/output is multiplexed with RC1)
#pragma config PBADEN = OFF      // PORTB A/D Enable bit (PORTB<4:0> pins are configured as analog input channels on Reset)
#pragma config LPT1OSC = OFF    // Low-Power Timer 1 Oscillator Enable bit (Timer1 configured for higher power operation)
#pragma config MCLRE = ON       // MCLR Pin Enable bit (MCLR pin enabled; RE3 input pin disabled)

// CONFIG4L
#pragma config STVREN = ON      // Stack Full/Underflow Reset Enable bit (Stack full/underflow will cause Reset)
#pragma config LVP = OFF         // Single-Supply ICSP Enable bit (Single-Supply ICSP enabled)
#pragma config ICPRT = OFF      // Dedicated In-Circuit Debug/Programming Port (ICPORT) Enable bit (ICPORT disabled)
#pragma config XINST = OFF      // Extended Instruction Set Enable bit (Instruction set extension and Indexed Addressing mode disabled (Legacy mode))

// CONFIG5L
#pragma config CP0 = OFF        // Code Protection bit (Block 0 (000800-001FFFh) is not code-protected)
#pragma config CP1 = OFF        // Code Protection bit (Block 1 (002000-003FFFh) is not code-protected)
#pragma config CP2 = OFF        // Code Protection bit (Block 2 (004000-005FFFh) is not code-protected)
#pragma config CP3 = OFF        // Code Protection bit (Block 3 (006000-007FFFh) is not code-protected)

// CONFIG5H
#pragma config CPB = OFF        // Boot Block Code Protection bit (Boot block (000000-0007FFh) is not code-protected)
#pragma config CPD = OFF        // Data EEPROM Code Protection bit (Data EEPROM is not code-protected)

// CONFIG6L
#pragma config WRT0 = OFF       // Write Protection bit (Block 0 (000800-001FFFh) is not write-protected)
#pragma config WRT1 = OFF       // Write Protection bit (Block 1 (002000-003FFFh) is not write-protected)
#pragma config WRT2 = OFF       // Write Protection bit (Block 2 (004000-005FFFh) is not write-protected)
#pragma config WRT3 = OFF       // Write Protection bit (Block 3 (006000-007FFFh) is not write-protected)

// CONFIG6H
#pragma config WRTC = OFF       // Configuration Register Write Protection bit (Configuration registers (300000-3000FFh) are not write-protected)
#pragma config WRTB = OFF       // Boot Block Write Protection bit (Boot block (000000-0007FFh) is not write-protected)
#pragma config WRTD = OFF       // Data EEPROM Write Protection bit (Data EEPROM is not write-protected)

// CONFIG7L
#pragma config EBTR0 = OFF      // Table Read Protection bit (Block 0 (000800-001FFFh) is not protected from table reads executed in other blocks)
#pragma config EBTR1 = OFF      // Table Read Protection bit (Block 1 (002000-003FFFh) is not protected from table reads executed in other blocks)
#pragma config EBTR2 = OFF      // Table Read Protection bit (Block 2 (004000-005FFFh) is not protected from table reads executed in other blocks)
#pragma config EBTR3 = OFF      // Table Read Protection bit (Block 3 (006000-007FFFh) is not protected from table reads executed in other blocks)

// CONFIG7H
#pragma config EBTRB = OFF      // Boot Block Table Read Protection bit (Boot block (000000-0007FFh) is not protected from table reads executed in other blocks)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.

#include <xc.h>
#include <stdbool.h>             // esta librería nos permite trabajar con variables booleanas
// fuente: https://www-tutorialspoint-com.translate.goog/c_standard_library/c_library_stdbool_h.htm
#define _XTAL_FREQ 16000000      //cristal de 16 MHz
#define delay_inicio 800  // se tarda un segundo por barra en iniciar
#define delay_blink  500  // parpadea cada medio segundo en espera de instrucción
#define duracion_buzzer 300 // dura 300 ms el sonido
#define separacion_buzzer 500  // el espacio entre sonidos
#define delay_sec1 500         
#define delay_sec2 100
#define delay_sec3 200
#define delay_sec4 200


#define AS   RB0 // Salida, barra de hasta arriba
#define BS   RB1 // Salida
#define CS   RB2 // Salida
#define DS   RB3 // Salida
#define ES   RB4 // Salida
#define FS   RB5 // Salida  
#define GS   RB6 // Salida
#define HS   RB7 // Salida
#define IS   RD0 // Salida
#define JS   RD1 // Salida, barra de hasta abajo
#define buzzer_travieso RD2 //Salida, nates RD2


#define input_A RD3  // Entrada, del DIP
#define input_B RD4  // Entrada, del DIP
#define input_C RD5  // Entrada, del DIP
#define input_D RD6  // Entrada, del DIP
#define boton RD7    // Entrada, del push


void Init_Ports(){

    TRISB = 0; // Todos los pines del PORTB son salidas
    TRISD = 0b11110000; // La mitad de los pines son entradas, la mitad son salidas 
}





unsigned char leer(void){
    return (input_A << 3) |(input_B << 2) |(input_C << 1) |(input_D << 0);
    // fuente: https://www.geeksforgeeks.org/cpp/left-shift-right-shift-operators-c-cpp/
}






bool leer_boton(void){
    return (boton == 1);
}

bool delay_astuto(int t, unsigned char estado){
    int i;

    for(i = 0; i < t/10; i++){
        unsigned char estado_actual = (boton << 4) |(input_A << 3) |(input_B << 2) |(input_C << 1) |(input_D << 0);

        if(estado != estado_actual){
            return true;
        }

        __delay_ms(10);
    }

    return false;
}

bool delay_2(int t){
    int i;

    for(i = 0; i < t/10; i++){
 
        if(leer_boton()){
            return true;
        }

        __delay_ms(10);
    }

    return false;
}
void sonido(){
    buzzer_travieso = 1;
    __delay_ms(duracion_buzzer);
    buzzer_travieso = 0;
    __delay_ms(separacion_buzzer);
}


void inicio() {
    JS = 1;
    __delay_ms(delay_inicio);
    IS = 1;
    __delay_ms(delay_inicio);
    HS = 1;
    __delay_ms(delay_inicio);
    GS = 1;
    __delay_ms(delay_inicio);
    FS = 1;
    __delay_ms(delay_inicio);
    ES = 1;
    __delay_ms(delay_inicio);
    DS = 1;
    __delay_ms(delay_inicio);
    CS = 1;
    __delay_ms(delay_inicio);
    BS = 1;
    __delay_ms(delay_inicio);
    AS = 1;
    __delay_ms(delay_inicio);
    sonido();
    sonido();
    sonido();
}


void apago_total(){
    PORTB = 0; // low en todos los puertos de B
    PORTD = 0; // low en todos los puertos de D
    if(delay_2(delay_blink)){
        return;
    }
}

void encendido_total(){
    PORTB = 0b11111111; // high en todos los puertos de B, le pasamos el binario
    PORTD = 0b00000011; // high en los puertos de D que tienen led, le pasamos el binario
    if(delay_2(delay_blink)){
        return;
    }
}

void secuencia1(void)
{
    // Gusanito
    apago_total();
    AS = 1;
    if(delay_astuto(delay_sec1,8)){
        return;
    }
    BS = 1;
    if(delay_astuto(delay_sec1,8)){
        return;
    }
    CS = 1;
    if(delay_astuto(delay_sec1,8)){
        return;
    }
    AS = 0;
    if(delay_astuto(delay_sec1,8)){
        return;
    }
    DS = 1;
    if(delay_astuto(delay_sec1,8)){
        return;
    }
    BS = 0;
    if(delay_astuto(delay_sec1,8)){
        return;
    }
    ES = 1;
    if(delay_astuto(delay_sec1,8)){
        return;
    }
    CS = 0;
    if(delay_astuto(delay_sec1,8)){
        return;
    }
    FS = 1;
    if(delay_astuto(delay_sec1,8)){
        return;
    }
    DS = 0;
    if(delay_astuto(delay_sec1,8)){
        return;
    }
    GS = 1;
    if(delay_astuto(delay_sec1,8)){
        return;
    }
    ES = 0;
    if(delay_astuto(delay_sec1,8)){
        return;
    }
    HS = 1;
    if(delay_astuto(delay_sec1,8)){
        return;
    }
    FS = 0;
    if(delay_astuto(delay_sec1,8)){
        return;
    }
    IS = 1;
    if(delay_astuto(delay_sec1,8)){
        return;
    }
    GS = 0;
    if(delay_astuto(delay_sec1,8)){
        return;
    }
    JS = 1;
    if(delay_astuto(delay_sec1,8)){
        return;
    }
    HS = 0;
    if(delay_astuto(delay_sec1,8)){
        return;
    }
    IS = 0;
    if(delay_astuto(delay_sec1,8)){
        return;
    }
    JS = 0;
}


void secuencia2(){
    // arriba_abajo
    apago_total();
    ES = 1;
    FS = 1;
    if(delay_astuto(delay_sec2,12)){
        return;
    }
    DS = 1;
    ES = 0;
    FS = 0;
    GS = 1;
    if(delay_astuto(delay_sec2,12)){
        return;
    }
    CS = 1;
    DS = 0;
    GS = 0;
    HS = 1;
    if(delay_astuto(delay_sec2,12)){
        return;
    }
    BS = 1;
    CS = 0;
    HS = 0;
    IS = 1;
    if(delay_astuto(delay_sec2,12)){
        return;
    }
    AS = 1;
    BS = 0;
    IS = 0;
    JS = 1;
    if(delay_astuto(delay_sec2,12)){
        return;
    }
    BS = 1;
    AS = 0;
    JS = 0;
    IS = 1;
    if(delay_astuto(delay_sec2,12)){
        return;
    }
    CS = 1;
    BS = 0;
    IS = 0;
    HS = 1;
    if(delay_astuto(delay_sec2,12)){
        return;
    }
    DS = 1;
    CS = 0;
    HS = 0;
    GS = 1;
    if(delay_astuto(delay_sec2,12)){
        return;
    }
    ES = 1;
    DS = 0;
    GS = 0;
    FS = 1;
    if(delay_astuto(delay_sec2,12)){
        return;
    }
}

void secuencia3(){
    apago_total();
    
    // Primera gota
    
    AS = 1;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    BS = 1;
    AS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    CS = 1;
    BS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    DS = 1;
    CS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    ES = 1;
    DS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    FS = 1;
    ES = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    GS = 1;
    FS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    HS = 1;
    GS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    IS = 1;
    HS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    JS = 1;
    IS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    
    
    //Segunda gota
    
    AS = 1;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    BS = 1;
    AS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    CS = 1;
    BS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    DS = 1;
    CS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    ES = 1;
    DS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    FS = 1;
    ES = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    GS = 1;
    FS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    HS = 1;
    GS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    IS = 1;
    HS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    
    
    //Tercera gota
    
    AS = 1;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    BS = 1;
    AS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    CS = 1;
    BS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    DS = 1;
    CS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    ES = 1;
    DS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    FS = 1;
    ES = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    GS = 1;
    FS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    HS = 1;
    GS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    
    
    //Cuarta gota
    
    AS = 1;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    BS = 1;
    AS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    CS = 1;
    BS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    DS = 1;
    CS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    ES = 1;
    DS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    FS = 1;
    ES = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    GS = 1;
    FS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    
    
    //Quinta gota
    
    AS = 1;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    BS = 1;
    AS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    CS = 1;
    BS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    DS = 1;
    CS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    ES = 1;
    DS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    FS = 1;
    ES = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    
    
    //Sexta gota
    
    AS = 1;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    BS = 1;
    AS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    CS = 1;
    BS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    DS = 1;
    CS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    ES = 1;
    DS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    
    
    //Septima gota
    
    AS = 1;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    BS = 1;
    AS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    CS = 1;
    BS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    DS = 1;
    CS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    
    
    //Octava gota
    
    AS = 1;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    BS = 1;
    AS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    CS = 1;
    BS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    
    
    //Novena gota
    
    AS = 1;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    BS = 1;
    AS = 0;
    if(delay_astuto(delay_sec3,14)){
        return;
    }
    
    
    //Decima gota
    
    AS = 1;
    if(delay_astuto(delay_sec3*2,14)){
        return;
    }
}


void secuencia4(){
    // lanzamiento
    apago_total();
    JS = 1;
    if(delay_astuto(delay_sec4*0.2,15)){
        return;
    }
    JS = 0;
    IS = 1;
    if(delay_astuto(delay_sec4*0.4,15)){
        return;
    }
    IS = 0;
    HS = 1;
    if(delay_astuto(delay_sec4*0.6,15)){
        return;
    }
    HS = 0;
    GS = 1;
    if(delay_astuto(delay_sec4*0.8,15)){
        return;
    }
    GS = 0;
    FS = 1;
    if(delay_astuto(delay_sec4*0.8,15)){
        return;
    }
    FS = 0;
    ES = 1;
    if(delay_astuto(delay_sec4*1,15)){
        return;
    }
    ES = 0;
    DS = 1;
    if(delay_astuto(delay_sec4*1.3,15)){
        return;
    }
    DS = 0;
    CS = 1;
    if(delay_astuto(delay_sec4*1.7,15)){
        return;
    }
    BS = 1;
    CS = 0;
    if(delay_astuto(delay_sec4*2,15)){
        return;
    }
    BS = 0;
    CS = 1;
    if(delay_astuto(delay_sec4*1.7,15)){
        return;
    }
    CS = 0;
    DS = 1;
    if(delay_astuto(delay_sec4*1.3,15)){
        return;
    }
    DS = 0;
    ES = 1;
    if(delay_astuto(delay_sec4*1,15)){
        return;
    }
    ES = 0;
    FS = 1;
    if(delay_astuto(delay_sec4*0.8,15)){
        return;
    }
    FS = 0;
    GS = 1;
    if(delay_astuto(delay_sec4*0.6,15)){
        return;
    }
    GS = 0;
    HS = 1;
    if(delay_astuto(delay_sec4*0.4,15)){
        return;
    }
    HS = 0;
    IS = 1;
    if(delay_astuto(delay_sec4*0.2,15)){
        return;
    }
    IS = 0;
    JS = 1;
    if(delay_astuto(delay_sec4*0.2,15)){
        return;
    }
    JS = 0;
}




void main(void){
    unsigned char seq;
    Init_Ports(); 
    apago_total();
    inicio();
    
    while(1){
        apago_total();
        encendido_total();
        if(leer_boton()){
            __delay_ms(500);
            while(1){
                if(leer_boton()){
                   __delay_ms(500);
                   break;
                }
                seq = leer();
                if(seq == 8){
                    secuencia1();
                }
                else if(seq == 12){
                    secuencia2();
                }
                else if(seq == 14){
                    secuencia3();
                }
                else if(seq == 15){
                    secuencia4();
                }
        
                else{
                    buzzer_travieso = 1;
                   
                    __delay_ms(1000);
                    buzzer_travieso = 0;
                    apago_total();
                    inicio();
                    break;
                    
                }
                
               }
            }
        }
 }

