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

# This checks the shared frontend with host mocks; it does not require ELKS.
check-elks-ui:
	bash tests/elks_frontend.sh
check-retained:
	bash tests/retained_render.sh
check-band: | build
	$(CC) -std=c89 -Isrc -Iqnx tests/band.c -o build/band-test
	./build/band-test
check-assets:
	python3 tests/singing_assets.py
.PHONY: check-elks-ui check-retained check-band check-assets

# Guest compiler runs on the fileserver attached to SOCKET.
PYTHON ?= python3
icon1 icon2:
	$(PYTHON) qnx/prepare.py --target $@
	$(PYTHON) qnx/build.py --target $@ $(if $(SOCKET),--socket $(SOCKET))
.PHONY: icon1 icon2
