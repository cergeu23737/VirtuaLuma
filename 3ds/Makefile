# VirtuaLuma 3DS homebrew application
# Requires devkitPro with devkitARM and libctru installed.

.SUFFIXES:

ifeq ($(strip $(DEVKITPRO)),)
$(error "Please set DEVKITPRO in your environment. See https://devkitpro.org/")
endif

include $(DEVKITPRO)/devkitARM/3ds_rules

TARGET := virtualuma
BUILD := build
SOURCES := source
DATA :=
INCLUDES :=
GRAPHICS :=
GFXBUILD := $(BUILD)

APP_TITLE := VirtuaLuma
APP_DESCRIPTION := Virtual 3DS diagnostics
APP_AUTHOR := VirtuaLuma Project

ARCH := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
CFLAGS := -g -Wall -Wextra -O2 -mword-relocations -ffunction-sections $(ARCH)
CFLAGS += $(INCLUDE) -D__3DS__
CXXFLAGS := $(CFLAGS) -fno-rtti -fno-exceptions -std=gnu++11
ASFLAGS := -g $(ARCH)

LDFLAGS = -specs=3dsx.specs -g $(ARCH)
LIBS := -lctru -lm
LIBDIRS := $(CTRULIB)

include $(DEVKITPRO)/devkitARM/3ds_rules
