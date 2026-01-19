CC = gcc
CFLAGS = -Wall -O2
# Build the main tool
convert: convert.c flanger.h whammy.h util.h lfo.h gensin.h
	$(CC) $(CFLAGS) -o convert convert.c -lm
# Generate the sine table header automatically
gensin.h: gensin
	./gensin > gensin.h
gensin: gensin.c
	$(CC) $(CFLAGS) -o gensin gensin.c -lm
# Helper to play audio (optional)
play: output.raw
	ffplay -f s32le -ar 48000 -ac 1 output.raw
clean:
	rm -f convert gensin gensin.h *.raw *.o