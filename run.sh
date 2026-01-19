#!/bin/bash

# Check if user provided at least a file and an effect
if [ "$#" -lt 2 ]; then
    echo "Usage: ./run.sh [audio_file] [effect_name] [knobs...]"
    echo "Example: ./run.sh nutshell.m4a flanger 0.2 0.8 0.4 0.0"
    exit 1
fi

INPUT_FILE="$1"
EFFECT="$2"
shift 2        # Remove first 2 arguments so $@ contains just the knobs
KNOBS="$@"

echo "--- 1. Converting Input ---"
ffmpeg -y -v warning -i "$INPUT_FILE" -f s32le -ar 48000 -ac 1 input.raw

echo "--- 2. Applying Effect ($EFFECT) ---"
if [ ! -f ./convert ]; then
    echo "Error: 'convert' tool not found. Run 'make convert' first."
    exit 1
fi
./convert "$EFFECT" input.raw output.raw $KNOBS

echo "--- 3. Playing Output ---"
ffplay -f s32le -ar 48000 -ch_layout mono -autoexit output.raw