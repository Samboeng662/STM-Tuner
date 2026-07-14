/*
 * Audio.c
 *
 *  Created on: May 15, 2026
 *      Author: tmsse
 */

#include "Audio.h"
#include "main.h"
#include "lcd.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Hann Window Init
float hannWindow[FFT_SIZE];

//Note names
const char *notes[] = {
    "C","C#","D","D#","E","F",
    "F#","G","G#","A","A#","B"
};


//All this does is convert the audio to the correct fromat for processing.
//It basically converts two int16 samples to one int32 sample and shifts
//Output is signed
void convertAudio(uint16_t *input, int32_t *output, uint32_t sampleCount){

	for(int i = 0; i < sampleCount; i++){

		int32_t sample = ((int32_t)input[2*i] << 16) | input[2*i + 1];

		sample >>= 8;

		output[i] = sample;
	}
}

//Only keep every other sample. This is necessary because the HAL for I2S is always stereo
//We also normalize here from -1 to 1 for easy processing
void toMono(int32_t *input, float *output, uint32_t sampleCount){

	int monoCount = 0;

	for(int i = 0; i < sampleCount; i++){
		if(input[i] != 0){
			output[monoCount] = (float)input[i]/ 8388608.0f;;
			monoCount++;
		}
	}
}

//Calculate the magnitude of FFT output
void fftMagCalc(float *input, float *output, uint32_t size){
	output[0] = fabsf(input[0]);

	for(int i = 1; i < size/2; i++){

		float real = input[2*i] * input[2*i];

		float imag = input[2*i + 1] * input[2*i + 1];

		output[i] = real + imag;
	}
}

//Initialize the Hann window
void initHann(uint32_t size){
	for(int i = 0; i < size; i++){
		hannWindow[i] = 0.5f * (1 - cos((2*3.141592f*i)/(size-1)));
	}
}

//Apply the Hann window
void applyHann(float *input, uint32_t size){
	for(int i = 0; i < size; i++){
		input[i] *= hannWindow[i];
	}
}

//Function for estimating tone frequency using the fft magnitude
float findFrequency(float *input, uint32_t size){
	int peakBin = 0;

	//Loop finds the peak bin
	for(int i = 2; i < size; i++){
		if(input[i] > input[peakBin] && input[i] > 1.0f){
			peakBin = i;
		}
	}

	//Quadratic interpolation to estimate frequency based on neighboring bins
	//This helps with resolution
	if(peakBin != 0 ){
		float kHat = (float) peakBin +
			     (0.5f) * ((input[peakBin - 1] - input[peakBin+1]) / (input[peakBin - 1] - 2*input[peakBin] + input[peakBin + 1]));

		//Using bin, calculate actual frequency
		float frequency = kHat * ((float)16000.0f / (float)FFT_SIZE);

		return frequency;

	} else {
		return 0.0f;
	}
}

//Find the midi number of said note. Using this we can find both note and octave
void printNote(float freq){
	int midiNum = (int)roundf(69.0f + 12.0f * log2f(freq / 440.0f));

	//Convert that midi number to a name format
    const char *name = notes[midiNum % 12];

    //Find the octave too
    int octave = (midiNum / 12) - 1;

    //Concatenate to one string
    if(midiNum <= 127 && midiNum > 0) {

    //Concatenate to one string
    char output[16];
    snprintf(output, sizeof(output), "%s%d", name, octave);

    //Clear Display
    //ADD SOME LOGIC TO MAKE THIS ONLY HAPPEN IF NOTE UPDATES IF NEEDED
    send_bytes(0b00000001);
    HAL_Delay(2);

    LCD_RS(1);
    HAL_Delay(2);

    //Write note and octave to the lcd screen
    for(int i = 0 ; output[i] != '\0'; i++){
    	send_bytes((uint8_t)output[i]);
    }

    LCD_RS(0);
    HAL_Delay(2);

    }
}
