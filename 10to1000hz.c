#include <Audio.h>

AudioSynthWaveformSine sine1;
AudioOutputI2S i2s1;

AudioConnection patch1(sine1, 0, i2s1, 0);
AudioConnection patch2(sine1, 0, i2s1, 1);

// Sweep parameters
float startFreq = 100.0;
float endFreq = 1000.0;
float stepFreq = 10.0;
float amplitude = 0.5;

int stepDelay = 100;  // Milliseconds

void setup() {
    AudioMemory(12);

    sine1.frequency(startFreq);
    sine1.amplitude(amplitude);
}

void loop() {

    for (float f = startFreq; f <= endFreq; f += stepFreq) {

        sine1.frequency(f);

        delay(stepDelay);
    }
}
