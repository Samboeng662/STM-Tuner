/*
 * Audio.h
 *
 *  Created on: May 15, 2026
 *      Author: tmsse
 */

#ifndef INC_AUDIO_H_
#define INC_AUDIO_H_

#include <stdint.h>
#include <math.h>

#define FFT_SIZE 1024

void convertAudio(uint16_t *input, int32_t *output, uint32_t sampleCount);

void toMono(int32_t *input, float *output, uint32_t sampleCount);

void fftMagCalc(float *input, float *output, uint32_t size);

void initHann(uint32_t size);

void applyHann(float *input, uint32_t size);

float findFrequency(float *input, uint32_t size);

void printNote(float freq);

#endif /* INC_AUDIO_H_ */
