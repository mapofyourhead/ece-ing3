#include <Arduino.h>

const int pinPot = A0;
const int pinScope = 7;


// Code E10
/*
void setup() {
    pinMode(pinPot, INPUT);
    pinMode(pinScope, OUTPUT);
    digitalWrite(pinScope, LOW);
    Serial.begin(9600);
}

void loop() {
    uint32_t debut = micros();
    digitalWrite(pinScope, HIGH);
    int valeur = analogRead(pinPot);
    digitalWrite(pinScope, LOW);
    uint32_t duree = micros() - debut;

    Serial.print("Conversion: ");
    Serial.print(duree);
    Serial.print(" us; Valeur: ");
    Serial.println(valeur);

    delay(500);
}
*/

/* E13 - Oscilloscope timing with direct ADC register access.
Use this setup() and loop() in place of the active E2 sketch.
Keep the potentiometer on A0 and probe D7 relative to Nano GND.
D7 is PD7 on the ATmega328P. Measure the HIGH pulse width.


void setup() {
    pinMode(pinScope, OUTPUT);
    digitalWrite(7, LOW);

    ADMUX = _BV(REFS0);  // AVcc reference, ADC0 (A0)
    ADCSRB = 0;
    DIDR0 |= _BV(ADC0D);
    ADCSRA = _BV(ADEN) | _BV(ADPS2) | _BV(ADPS1) | _BV(ADPS0);

    // Complete the longer first conversion before taking measurements.
    ADCSRA |= _BV(ADSC);
    while (ADCSRA & _BV(ADSC)) {}
}

void loop() {
    PORTD |= _BV(PD7);
    ADCSRA |= _BV(ADSC);
    while (ADCSRA & _BV(ADSC)) {}
    PORTD &= ~_BV(PD7);

    delay(5);
}
*/

// E14 - Change this value and upload again for each oscilloscope measurement.
constexpr uint16_t adcDivisor = 2;  // 2, 4, 8, 16, 32, 64 or 128

static_assert(adcDivisor >= 2 && adcDivisor <= 128 &&
              (adcDivisor & (adcDivisor - 1)) == 0,
              "ADC divisor must be one of 2, 4, 8, 16, 32, 64, 128");

// ADPS[2:0] encodes log2(adcDivisor). Use 001 for divide-by-2.
constexpr uint8_t adcPrescalerBits =
    adcDivisor == 2 ? 1 :
    adcDivisor == 4 ? 2 :
    adcDivisor == 8 ? 3 :
    adcDivisor == 16 ? 4 :
    adcDivisor == 32 ? 5 :
    adcDivisor == 64 ? 6 : 7;

void setup() {
    pinMode(pinScope, OUTPUT);
    digitalWrite(7, LOW);

    ADMUX = _BV(REFS0);  // AVcc reference, ADC0 (A0)
    ADCSRB = 0;
    DIDR0 |= _BV(ADC0D);
    ADCSRA = _BV(ADEN) | adcPrescalerBits;

    // Complete the longer first conversion before taking measurements.
    ADCSRA |= _BV(ADSC);
    while (ADCSRA & _BV(ADSC)) {}
}

void loop() {
    PORTD |= _BV(PD7);
    ADCSRA |= _BV(ADSC);
    while (ADCSRA & _BV(ADSC)) {}
    PORTD &= ~_BV(PD7);

    delay(5);
}

/*
E16 - Oscilloscope timing with the ADC conversion-complete interrupt.
Use this setup(), loop(), and ISR in place of the active E2 sketch.
Keep the same A0 and D7 wiring. The pulse includes ISR entry latency.
#include <avr/interrupt.h>

ISR(ADC_vect) {
    PORTD &= ~_BV(PD7);
}

void setup() {
    pinMode(7, OUTPUT);
    digitalWrite(7, LOW);

    ADMUX = _BV(REFS0);  // AVcc reference, ADC0 (A0)
    ADCSRB = 0;
    DIDR0 |= _BV(ADC0D);
    ADCSRA = _BV(ADEN) | _BV(ADPS2) | _BV(ADPS1) | _BV(ADPS0);

    // Warm up the ADC, then clear the pending flag before enabling its ISR.
    ADCSRA |= _BV(ADSC);
    while (ADCSRA & _BV(ADSC)) {}
    ADCSRA |= _BV(ADIF) | _BV(ADIE);
}

void loop() {
    PORTD |= _BV(PD7);
    ADCSRA |= _BV(ADSC);

    delay(5);
}
*/
