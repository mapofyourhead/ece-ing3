
#include <Arduino.h>

const int pwmPin = 5;
const int potPin = 1;
const int outputPin = 12;

const int S0 = 4;
const int S1 = 3;
const int S2 = 2;

const int frequency = 980;
const int resolution = 8;

void setup() {
    Serial.begin(115200);
    delay(2000);

    pinMode(potPin, INPUT);
    pinMode(outputPin, INPUT);

    pinMode(S0, OUTPUT);
    pinMode(S1, OUTPUT);
    pinMode(S2, OUTPUT);

    // SELECT = 0
    digitalWrite(S0, LOW);
    digitalWrite(S1, LOW);
    digitalWrite(S2, LOW);

    analogReadResolution(12);

    ledcAttach(pwmPin, frequency, resolution);
    ledcWrite(pwmPin, 128);

    Serial.println("=== TP13 - E6 ===");
    Serial.println("PWM frequency: 980 Hz");
    Serial.println("Measurement: GPIO5 -> GPIO12");
    Serial.println();
}

void loop() {
    // Average 32 ADC readings
    long sum = 0;

    for (int i = 0; i < 32; i++) {
        sum += analogRead(potPin);
        delay(2);
    }

    int potValue = sum / 32;
    int duty = map(potValue, 0, 4095, 0, 255);

    ledcWrite(pwmPin, duty);
    delay(50);

    // Measure actual PWM signal
    unsigned long tHigh = pulseIn(outputPin, HIGH, 50000);
    unsigned long tLow = pulseIn(outputPin, LOW, 50000);

    Serial.println("------------------------------");
    Serial.printf("ADC value       : %d\n", potValue);
    Serial.printf("Configured duty : %.2f %%\n",
                  100.0 * duty / 256.0);

    if (tHigh > 0 && tLow > 0) {
        float period = tHigh + tLow;

        Serial.printf("Measured freq.  : %.2f Hz\n",
                      1000000.0 / period);

        Serial.printf("Measured duty   : %.2f %%\n",
                      100.0 * tHigh / period);

        Serial.printf("HIGH duration   : %lu us\n", tHigh);
        Serial.printf("LOW duration    : %lu us\n", tLow);
    }
    else {
        Serial.println("No complete pulse detected");
    }

    delay(1000);
}
