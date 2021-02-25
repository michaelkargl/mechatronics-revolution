#include "timer.h"
#include "driverlib.h"
#include "timer_a.h"
#include "stdio.h"

static Timer_A_UpModeConfig _timer_upmode_config;
static Timer_A_ContinuousModeConfig _timer_continuous_config;



void initialize_adc_interrupt_timer() {
    printf("Initializing interrupt timer for ADC");

    // Configuring in Up mode with upper limit
    CS_setDCOFrequency(2E+6); // 2MHz

   // Tie SMCLK to DCO
   CS_initClockSignal(CS_SMCLK, CS_DCOCLK_SELECT, CS_CLOCK_DIVIDER_64);

    // Configure to interrupt every second
    _timer_upmode_config.clockSource = TIMER_A_CLOCKSOURCE_SMCLK;
    _timer_upmode_config.clockSourceDivider = TIMER_A_CLOCKSOURCE_DIVIDER_1;
    _timer_upmode_config.timerPeriod = 31250;                                          // Placed in TAxCCR0
    _timer_upmode_config.timerInterruptEnable_TAIE = TIMER_A_TAIE_INTERRUPT_DISABLE;   // Disable rollover intterupt
    _timer_upmode_config.captureCompareInterruptEnable_CCR0_CCIE = TIMER_A_CCIE_CCR0_INTERRUPT_ENABLE;
    _timer_upmode_config.timerClear = TIMER_A_DO_CLEAR;

    Timer_A_configureUpMode(TIMER_A1_BASE, &_timer_upmode_config);
    Interrupt_enableInterrupt(INT_TA1_0);
    Timer_A_startCounter(TIMER_A1_BASE, TIMER_A_UP_MODE);
    Interrupt_enableMaster(); // Enable all interrupts
}
