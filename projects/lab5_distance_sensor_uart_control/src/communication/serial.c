#include "serial.h"
#include "uart.h"
#include "string.h"
#include "stdio.h"

// https://learning.edx.org/course/course-v1:GTx+mechatronics+3T2019/block-v1:GTx+mechatronics+3T2019+type@sequential+block@7d7657819d16468e917a924db3dfdabe/block-v1:GTx+mechatronics+3T2019+type@vertical+block@1e5e13b8979c4924bcee28de62def5a7

static eUSCI_UART_Config _uart_config;


// If transmit interrupt flag is 0, there is still data in the shift register
bool can_transmit_frame() {
    // return transmit interrupt flag (TXIFG) is 1
    //return ((UCA0IFG & 0x02) == 1);
    return true;
}

char read_uart_frame() {
    // Read receive buffer register
    // Reading _automatically_ resets the transmit interrupt flag, triggering the collection of the next byte
    char frame = UART_receiveData(EUSCI_A0_BASE);
    return frame;
}

void transmit_frame(uint_fast8_t frame) {
    if(!can_transmit_frame()) {
        printf("Retrying");
        while(!can_transmit_frame()) {
            printf(".");
        }
        printf("\n");
    }

    UART_transmitData(EUSCI_A0_BASE, frame);
}

void transmit_string(char string[10]) {
    int i;
    for(i = 0; i < strlen(string); i++) {
        char character = *(string + i);
        transmit_frame(character);
    }
}

void transmit_float_as_string(float value) {
    char stringData[10];

    int numChars = sprintf(stringData, "%.2f", value);
    if(numChars > 0) {
        transmit_string(stringData);
    }
}


static void _configure_uart() {
    printf("Configuring UART communication.");

    _uart_config.selectClockSource = EUSCI_A_UART_CLOCKSOURCE_SMCLK;

    // Set register values for baud rate selection 2MHz with Baud rate 9600bps
    // https://software-dl.ti.com/msp430/msp430_public_sw/mcu/msp430/MSP430BaudRateConverter/index.html
    _uart_config.clockPrescalar = 13;
    _uart_config.firstModReg    = 0;
    _uart_config.secondModReg   = 69;

    _uart_config.parity = EUSCI_A_UART_NO_PARITY;
    _uart_config.msborLsbFirst = EUSCI_A_UART_LSB_FIRST;
    _uart_config.numberofStopBits = EUSCI_A_UART_ONE_STOP_BIT;
    _uart_config.uartMode = EUSCI_A_UART_MODE;
    _uart_config.overSampling = EUSCI_A_UART_OVERSAMPLING_BAUDRATE_GENERATION;
}


/*
 * 1. Set functionality of UART transmit and receive pins in PxSEL registers
 *
 *               EUSCI_A0   EUSCI_A1     EUSCI_A2    EUSCI_A3
 *    RX Pin     P1.2       P2.2         P3.2        P9.6
 *    TX Pin     P1.3       P2.3         P3.3        P9.7
 *
 * 2. Create and set UART configuration struct
 * 3. Write UART configuration using driverlib
 * 4. Enable UART
 * 5. Enable UART interrupts
 */
 void initialize_uart() {
    printf("Initialize UART serial communications.");

    // Enable TX/RX pins
    GPIO_setAsPeripheralModuleFunctionInputPin(
        GPIO_PORT_P1,
        GPIO_PIN2 | GPIO_PIN3,
        GPIO_PRIMARY_MODULE_FUNCTION
    );

    _configure_uart();

    // enable UART
    UART_initModule(EUSCI_A0_BASE, &_uart_config);
    UART_enableModule(EUSCI_A0_BASE);

    // bitwise or to configure multiple interrupts
    UART_enableInterrupt(EUSCI_A0_BASE, EUSCI_A_UART_RECEIVE_INTERRUPT);
    Interrupt_enableInterrupt(INT_EUSCIA0);
    Interrupt_enableMaster();
}

