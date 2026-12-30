#include <Audio.h>

// Audio objects
AudioInputI2S mic;
AudioSynthWaveformSine sine1;
AudioOutputI2S i2s1;
AudioOutputUSB usbAudio;

AudioAnalyzePeak peakLeft;
AudioAnalyzePeak peakRight;

// Send sine wave to DAC
AudioConnection patch1(sine1, 0, i2s1, 0);
AudioConnection patch2(sine1, 0, i2s1, 1);

// Send microphone data to computer
AudioConnection patch3(mic, 0, usbAudio, 0);
AudioConnection patch4(mic, 1, usbAudio, 1);

// Monitor microphone amplitude
AudioConnection patch5(mic, 0, peakLeft, 0);
AudioConnection patch6(mic, 1, peakRight, 0);

// Frequency sweep parameters
float startFreq = 100.0;
float endFreq = 1000.0;
float stepFreq = 10.0;
float amplitude = 0.5;

float currentFreq = startFreq;

const unsigned long stepDelay = 100;
const unsigned long printDelay = 20;

unsigned long lastStep = 0;
unsigned long lastPrint = 0;

void setup() {
    AudioMemory(32);

    Serial.begin(115200);

    sine1.frequency(currentFreq);
    sine1.amplitude(amplitude);
}

void loop() {

    unsigned long now = millis();

    // Change speaker frequency
    if (now - lastStep >= stepDelay) {
        lastStep = now;

        currentFreq += stepFreq;

        if (currentFreq > endFreq) {
            currentFreq = startFreq;
        }

        sine1.frequency(500);
    }

    // Display microphone amplitudes
    if (now - lastPrint >= printDelay) {

        if (peakLeft.available() && peakRight.available()) {
            lastPrint = now;

            Serial.print("Left:");
            Serial.print(peakLeft.read(), 6);

            Serial.print("\tRight:");
            Serial.println(peakRight.read(), 6);
        }
    }
}
