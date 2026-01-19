static inline void whammy_describe(float pot[4]) {
    fprintf(stderr, "Whammy: Rate=%g Hz, Depth=%g ms\n", 
            pot[0]*10, pot[1]*10);
}
static inline void whammy_init(float pot[4]) {
    effect_set_lfo(pot[0]*10);  // Rate 0-10Hz
    effect_set_depth(pot[1]);   // Depth 0-100%
}
static inline float whammy_step(float in) {
    // 1. Write current input to tape
    sample_array_write(in);
    // 2. Calculate delay
    // Base delay of 20ms to allow swinging back and forth safely
    float center_delay = 20.0 * 48.0; // 20ms in samples
    
    // Swing +/- 5ms based on LFO
    float swing = (lfo_step(&effect_lfo, lfo_sinewave) * effect_depth) * (5.0 * 48.0);
    
    float read_pos = center_delay + swing;
    // 3. Read from tape (at the pitch-shifted position)
    float out = sample_array_read(read_pos);
    // 4. Return ONLY the shifted signal (No dry signal!)
    return out;
}