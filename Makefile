include config.mk

SRC := $(wildcard src/*.c)
OBJ := $(SRC:src/%.c=build/%.o)
DEP := $(OBJ:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJ) | build
	@echo $(MSG)
	$(CC) $^ -o $@ $(LDFLAGS)

install: $(TARGET)
	@mkdir -p $(INSTDIR)
	cp $(TARGET) "$(INSTDIR)/"

uninstall:
	@rm -f "$(INSTDIR)/$(notdir $(TARGET))"

build/%.o: src/%.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

build:
	@mkdir -p build

clean:
	@rm -rf build

-include $(DEP)

.PHONY: all install uninstall clean
