CC      ?= gcc
CFLAGS  ?= -std=c11 -O2 -Wall -Wextra -Werror
SAN     := -fsanitize=address,undefined -fno-omit-frame-pointer
LDLIBS  := -lm
BIN     := imgfilter
OUT     := build/check

.PHONY: all clean check

all: $(BIN)

$(BIN): main.c filters.h read_write_header.h structure.h
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

# Runs every filter on every sample under AddressSanitizer/UBSan,
# checks that filter 0 round-trips the padded sample byte for byte,
# and checks that an unsupported (8-bit) BMP is rejected with an error.
check: main.c filters.h read_write_header.h structure.h
	@mkdir -p $(OUT)
	$(CC) $(CFLAGS) -g $(SAN) $< -o $(OUT)/$(BIN)-asan $(LDLIBS)
	@set -e; for f in samples/*.bmp samples/*.BMP; do \
	  for i in 0 1 2 3 4 5 6; do \
	    cp "$$f" $(OUT)/in.bmp; \
	    printf '%s\n%s\n' $(OUT)/in.bmp $$i | $(OUT)/$(BIN)-asan > /dev/null; \
	  done; \
	  echo "ok  $$f"; \
	done
	@cp samples/gradient_61x37.bmp $(OUT)/in.bmp
	@printf '%s\n0\n' $(OUT)/in.bmp | $(OUT)/$(BIN)-asan > /dev/null
	@cmp samples/gradient_61x37.bmp $(OUT)/in_orig.bmp && echo "ok  round-trip"
	@if printf 'samples/unsupported/gray8.bmp\n1\n' | $(OUT)/$(BIN)-asan > /dev/null 2>&1; then \
	  echo "FAIL 8-bit BMP was accepted"; exit 1; else echo "ok  8-bit BMP rejected"; fi

clean:
	rm -rf $(BIN) build
