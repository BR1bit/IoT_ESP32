//Bruno Rodriguez 
#include <Arduino.h>
// Pin del DAC
int dacPin = 25;
// Frecuencia 50 Hz
float frequency = 50.0;
// Número de muestras para un ciclo completo de la onda
// Cuanto mayor sea este valor, más suave será la onda
const int numSamples = 255;
// Array para almacenar los valores de la onda senoidal (0-255)
uint8_t sinWave[numSamples];
// Frecuencia de muestreo (Sample Rate)
// Es la velocidad a la que actualizamos el DAC.
// sampleRate = frequency * numSamples
const float sampleRate = frequency * numSamples;
const int delayTime = (1.0 / sampleRate) * 1000000; // Microsegundos
void setup() {
  // Inicializamos el pin DAC
  pinMode(dacPin, OUTPUT);
  // Calculamos los valores de la onda senoidal y los guardamos en el array
  for (int i = 0; i < numSamples; i++) {
    // Calculamos el valor de la onda senoidal para la muestra actual
    //Esto genera una onda senoidal que oscila entre -1 y 1.
    sinWave[i] = (uint8_t)(127.5 * sin(2.0 * PI * i / numSamples) + 127.5);
  }
}
void loop() {
  // Recorremos el array y enviamos cada valor al DAC
  for (int i = 0; i < numSamples; i++) {
    // Escribimos el valor actual de la onda en el DAC
    dacWrite(dacPin, sinWave[i]);
    // Esperamos el tiempo necesario para mantener la frecuencia de muestreo
    delayMicroseconds(delayTime);
  }
}
