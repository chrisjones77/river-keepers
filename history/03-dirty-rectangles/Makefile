CC = cc
CFLAGS = -std=c89 -pedantic -Wall -Wextra -Werror -O2
CORE = src/game.c src/handoff.c src/trends.c src/scenario_pump.c src/scenario_freshet.c src/scenario_instrument.c
UI = src/screens.c src/icon_text.c
all: build/plant build/test_game build/preview
build:
	mkdir -p build
build/plant: $(CORE) $(UI) src/main.c src/game.h src/ui.h | build
	$(CC) $(CFLAGS) -Isrc $(CORE) $(UI) src/main.c -o $@
build/test_game: $(CORE) tests/test_game.c src/game.h | build
	$(CC) $(CFLAGS) -Isrc $(CORE) tests/test_game.c -o $@
build/preview: $(CORE) src/icon_graphics.c tests/preview.c src/ui.h | build
	$(CC) $(CFLAGS) -Isrc $(CORE) src/icon_graphics.c tests/preview.c -o $@
check: all
	./build/test_game
	sh tests/playthrough.sh
preview: build/preview
	./build/preview build
clean:
	rm -rf build
.PHONY: all check clean preview

elks:
	bash scripts/build-elks.sh

check-elks-ui:
	bash tests/elks_frontend.sh

.PHONY: elks check-elks-ui

check-retained:
	bash tests/retained_render.sh

.PHONY: check-retained
