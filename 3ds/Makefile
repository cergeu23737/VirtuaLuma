# VirtuaLuma 3DS homebrew application
# Requires devkitPro, devkitARM, and libctru.
# This builds the ELF and 3DSX development artifacts.
# CIA packaging is a separate step documented in docs/CIA_APPLICATION_PLAN.md.

.SUFFIXES:

ifeq ($(strip $(DEVKITPRO)),)
$(error "DEVKITPRO is not set. Install devkitPro and export DEVKITPRO.")
endif

include $(DEVKITPRO)/3ds_rules

TARGET := virtualuma
BUILD := build
SOURCES := source
INCLUDES :=

APP_TITLE := VirtuaLuma
APP_DESCRIPTION := Virtual 3DS diagnostics
APP_AUTHOR := VirtuaLuma Project
APP_UNIQUE_ID := 0xV1A01

CFLAGS := -O2 -Wall -Wextra
CXXFLAGS := $(CFLAGS)

