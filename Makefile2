#!/bin/bash

SHELL := /bin/bash

MAKE := make
RM := rm -rf
MKDIR :=  mkdir -p
CP := cp
CPP := g++



CPPFLAGS := -Wall -fPIC -I"./"  -g
CPPLIBS := -lm


ifeq ($(OS),Windows_NT)
	TARGET ?= win32
CPPFLAGS += -D WIN32
    ifeq ($(PROCESSOR_ARCHITECTURE),AMD64)
        CPPFLAGS += -D AMD64
    endif
    ifeq ($(PROCESSOR_ARCHITECTURE),x86)
        CPPFLAGS += -D IA32
    endif
else
    UNAME_S := $(shell uname -s)
    ifeq ($(UNAME_S),Linux)
	TARGET ?= linux32
        CPPFLAGS += -D LINUX
    endif
    ifeq ($(UNAME_S),Darwin)
        CPPFLAGS += -D OSX
    endif
    UNAME_P := $(shell uname -p)
    ifeq ($(UNAME_P),x86_64)
        CPPFLAGS += -D AMD64
    endif
    ifneq ($(filter %86,$(UNAME_P)),)
        CPPFLAGS += -D IA32
    endif
    ifneq ($(filter arm%,$(UNAME_P)),)
        CPPFLAGS += -D ARM
    endif
endif



VPATH := . port
vpath %.cpp .
vpath %.c .
vpath %.h . 





sources = Character.cpp Bitmap.cpp FontHandler.cpp GfxHandler.cpp Helper.cpp Sound.cpp Sprite.cpp port/VideoHW2.cpp Hiscore.cpp 

# error because there was a space between .o
objects = $(notdir $(subst .cpp,.o, $(sources)) )
#objects2 = $(nodir $(subst .cpp,.o, port/VideoHW2.cpp) ) 

TARGET := libarcade.so

all : $(TARGET)
	@echo ""

$(TARGET) : CPPFLAGS += -g
$(TARGET) : $(objects)
	$(MKDIR) build
	$(CPP) $(CPPFLAGS) -shared $^ -o $@ $(CPPLIBS)




%.o : %.cpp
	$(CPP) $(CPPFLAGS) -c $^ -o $@



install : 
	sudo install $(TARGET) /usr/lib/


clean : 
	$(RM) *.o

