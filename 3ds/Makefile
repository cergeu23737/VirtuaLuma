# VirtuaLuma 3DS homebrew application
# Requires devkitPro, devkitARM, and libctru.
# This builds development artifacts (ELF/3DSX); CIA packaging is a separate step.

.SUFFIXES:

ifeq ($(strip $(DEVKITPRO)),)
$(error "DEVKITPRO is not set. Install devkitPro and export DEVKITPRO.")
endif

include $(DEVKITPRO)/libctru/share/3ds_rules

TARGET := virtualuma
BUILD := build
SOURCES := source
INCLUDES :=

APP_TITLE := VirtuaLuma
APP_DESCRIPTION := Virtual 3DS diagnostics
APP_AUTHOR := VirtuaLuma Project

CFLAGS := -O2 -Wall -Wextra
CXXFLAGS := $(CFLAGS)
