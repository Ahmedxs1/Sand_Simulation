CC = g++
EMCC = em++

SRC = src/main.cpp \
      src/grid.cpp \
      src/pen.cpp

TARGET = build/app

INCLUDE = -I./include \
          -I/home/ahmed/Code/C/Game/external/raylib/src

WEB_DIR = build/web
WEB_RAYLIB = /home/ahmed/Code/C/Game/external/raylib/build_web/raylib

.PHONY: all run web web-run clean-web


# ========================
# Linux
# ========================

LDFLAGS = -L/home/ahmed/Code/C/Game/external/raylib/build/raylib
LIBS = -lraylib -lm -lpthread -ldl -lrt -lX11

all: $(TARGET)

$(TARGET): $(SRC)
	@mkdir -p build
	$(CC) -o $(TARGET) $(SRC) $(INCLUDE) $(LDFLAGS) $(LIBS)

run: $(TARGET)
	./$(TARGET)


# ========================
# WebAssembly
# ========================

web: $(SRC) web/index.html
	@mkdir -p $(WEB_DIR)

	$(EMCC) $(SRC) \
		$(INCLUDE) \
		-L$(WEB_RAYLIB) \
		-lraylib \
		-s USE_GLFW=3 \
		-s ASYNCIFY \
		-s ALLOW_MEMORY_GROWTH=1 \
		-o $(WEB_DIR)/index.js

	@cp web/index.html $(WEB_DIR)/index.html

	@echo ""
	@echo "Web build complete!"
	@echo "Run with: make web-run"


web-run:
	python3 -m http.server 6767 -d $(WEB_DIR)


# ========================
# Clean
# ========================

clean-web:
	rm -rf $(WEB_DIR)