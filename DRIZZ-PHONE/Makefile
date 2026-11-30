#---------------------------------------------------------------------------------
.SUFFIXES:

ifeq ($(strip $(DEVKITARM)),)
$(error "Please set DEVKITARM in your environment. export DEVKITARM=<path to>devkitARM")
endif

TARGET := drizz-phone
BUILD := build
SOURCES := source
DATA :=
INCLUDES :=
GRAPHICS :=
APP_TITLE := DRIZZ PHONE
APP_DESCRIPTION := Phone-style homebrew shell for New Nintendo 2DS XL
APP_AUTHOR := XAVRX

include $(DEVKITARM)/3ds_rules
