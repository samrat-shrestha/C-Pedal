#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <fcntl.h>
#define SAMPLES_PER_SEC 48000.0
// Include our helpers
#include "util.h"
#include "lfo.h"
#include "effect.h"
#include "process.h"
// Include effects
#include "flanger.h"
#include "whammy.h"
#include "biquad.h"
#include "distortion.h"
// The Effect Registry
struct effect effects[] = {
    { "flanger", flanger_describe, flanger_init, flanger_step },
    { "whammy",  whammy_describe,  whammy_init,  whammy_step  },
    { "distortion", distortion_describe, distortion_init, distortion_step }, 
};
#define UPDATE(x) x += 0.001 * (target_##x - x)
int main(int argc, char **argv) {
    if (argc < 4) {
        fprintf(stderr, "Usage: ./convert [effect] [input.raw] [output.raw] [knob1] [knob2]...\n");
        return 1;
    }
    // 1. Pick the effect
    int num_effects = sizeof(effects) / sizeof(effects[0]);
    char *name = argv[1];
    struct effect *eff = NULL;
    for (int i = 0; i < num_effects; i++) {
        if (strcmp(name, effects[i].name) == 0) eff = &effects[i];
    }
    if (!eff) { fprintf(stderr, "Unknown effect: %s\n", name); return 1; }
    // 2. Open Files
    int in_fd = open(argv[2], O_RDONLY);
    int out_fd = open(argv[3], O_CREAT | O_WRONLY | O_TRUNC, 0666);
    if (in_fd < 0 || out_fd < 0) { perror("File error"); return 1; }
    // 3. Parse Knobs (optional arguments)
    float knobs[4] = {0.5, 0.5, 0.5, 0.5};
    for (int i = 4; i < argc && i < 8; i++) {
        knobs[i-4] = strtof(argv[i], NULL);
    }
    // 4. Initialize Effect
    eff->init(knobs);
    eff->describe(knobs);
    
    // 5. Process Loop
    s32 in_buf[256], out_buf[256];
    while (1) {
        int n = read(in_fd, in_buf, sizeof(in_buf));
        if (n <= 0) break;
        int n_samples = n / 4;
        for (int i = 0; i < n_samples; i++) {
            // Smooth parameters (if any)
            UPDATE(effect_delay); 
            
            float val = process_input(in_buf[i]); // Int -> Float
            val = eff->step(val);                 // Math!
            out_buf[i] = process_output(val);     // Float -> Int
        }
        write(out_fd, out_buf, n);
    }
    return 0;
}