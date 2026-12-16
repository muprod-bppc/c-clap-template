# Compilation mode.
MODE ?= debug

# Build artifacts.
TARGET  := build/c-clap-template.clap
INSTDIR := $(HOME)/.clap

# Compiler options.
CC ?= gcc

# Flags.
CPPFLAGS := -I./src/ -I./clap/include
CFLAGS   := -std=gnu23 -pedantic -Wall -Wextra -fPIC
LDFLAGS  := -shared

# Mode specific flags.
ifeq ($(MODE),debug)
	CPPFLAGS += -DDEBUG
	CFLAGS   += -ggdb -O0
	LDFLAGS  +=
	MSG      := "Building in DEBUG mode..."
else
	CPPFLAGS += -DNDEBUG
	CFLAGS   += -O3 -march=native
	LDFLAGS  += -s
	MSG      := "Building in RELEASE mode..."
endif
