#include "stdio.h"
#include "driverlib.h"
#include "adc14.h"
#include "math.h"

static double _convert_to_distance(uint16_t adc_reading);
static void _wait_until_adc14_ready();

static double _convert_to_distance(uint16_t adc_reading)
{
    double voltage = adc_reading * (3.3 / 1023.0);
    double distance = 27.726 * pow(voltage, -1.2045);

    return distance;
}

static void _wait_until_adc14_ready()
{
    if (ADC14_isBusy())
    {
        while (ADC14_isBusy())
        {
            // printf(".");
        }
    }
}

void initialize_gp2y0a21yk0f()
{
    printf("Configuring gp2y0a21yk0f distance sensor\n");
    printf("Configuring analog to digital converter\n");

    // Configure pin as ADC input pin
    MAP_GPIO_setAsPeripheralModuleFunctionInputPin(
        GPIO_PORT_P6,
        GPIO_PIN1,
        GPIO_TERTIARY_MODULE_FUNCTION);
    MAP_ADC14_enableModule();

    ADC14_setResolution(ADC_10BIT);
    // slower clockrate increases accuracy as the adc has more time to collect samples
    ADC14_initModule(ADC_CLOCKSOURCE_SMCLK, ADC_PREDIVIDER_32, ADC_DIVIDER_8, 0);

    // memory destination is register which will hold results
    // repeat mode is whether adc will continuously be performing conversion on its own,
    // or whether we will trigger each conversion manually.
    ADC14_configureSingleSampleMode(ADC_MEM0, 0);

    // REf select: selects voltage range. Default on LaunchPad is 0-2.5V (ADC_VREFPOS_AVCC_VREFNEG_VSS)
    // Channel select: which ADC channel to send results to
    ADC14_configureConversionMemory(
        ADC_MEM0,
        ADC_VREFPOS_AVCC_VREFNEG_VSS,
        ADC_INPUT_A14,
        ADC_NONDIFFERENTIAL_INPUTS);

    // We want to ask the ADC for conversion
    ADC14_enableSampleTimer(ADC_MANUAL_ITERATION);

    // Enable conversion by setting the ENC bit
    ADC14_enableConversion();
}

double read_distance()
{
    ADC14_toggleConversionTrigger();

    _wait_until_adc14_ready();

    uint16_t adc_reading = (uint16_t)ADC14_getResult(ADC_MEM0);
    double distance_reading = _convert_to_distance(adc_reading);

    return distance_reading;
}
