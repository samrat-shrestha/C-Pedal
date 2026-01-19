// effect.h
#ifndef EFFECT_H
#define EFFECT_H

#include "lfo.h" // We need lfo_state defined before we use it

// --- 1. The Missing Piece: Struct Definition ---
struct effect {
	const char *name;
	void (*describe)(float[4]);
	void (*init)(float[4]);
	float (*step)(float);
};

// --- 2. Shared Global State ---

#define SAMPLE_ARRAY_SIZE 65536
float sample_array[SAMPLE_ARRAY_SIZE];
int sample_array_index;

static float effect_feedback;
static float effect_delay, target_effect_delay;
static float effect_depth;
static struct lfo_state effect_lfo;

#define effect_set_lfo(f)	set_lfo_freq(&effect_lfo, f)
#define effect_set_lfo_ms(ms)	set_lfo_ms(&effect_lfo, ms)
#define effect_set_depth(d)	effect_depth = (d)
#define effect_set_feedback(fb)	effect_feedback = (fb)

#define SAMPLES_PER_MSEC (SAMPLES_PER_SEC * 0.001)

static inline void effect_set_delay(float ms)
{
	float samples = ms * SAMPLES_PER_MSEC;

	if (samples > 0 && samples < SAMPLE_ARRAY_SIZE)
		target_effect_delay = samples;
}

#endif