#!/bin/bash

SHELL := /bin/bash
BASE = $(call my-dir)
MAKE := make
RM := rm -rf
MKDIR :=  mkdir -p
CP := cp
ARMCPP := arm-linux-gnueabihf-g++
WINCPP := x86_64-w64-mingw32-g++
CLANGCPP := clang++
ARMCC := arm-linux-gnueabihf-gcc
WINCC := x86_64-w64-mingw32-gcc
CLANGCC := clang
CPP := g++
CC := gcc
AR := ar




CFLAGS := -Wall -fPIC
CPPLIBS := -lm -lEngineEx -lX11 -lGL 


BUILD_DIR := build/
OUTPUT_DIR := arcadeClient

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






VPATH := ./../.
vpath %.cpp .
vpath %.c .
vpath %.h . 

sources = arcadeClient.c
#sources += ./../Bitmap.cpp
#sources += ./../FontHandler.cpp
#sources += ./../GfxHandler.cpp
#sources += ./../Helper.cpp
#sources += ./../Sound.cpp
#sources += ./../Sprite.cpp


objects = $(notdir $(subst .cpp,.o,$(sources)) )
objects = $(notdir $(subst .c,.o,$(sources)) )


.PHONY : linux32
.PHONY : linux64
.PHONY : android
.PHONY : win32 
.PHONY : win64
.PHONY : arm





all : CFLAGS += -g
all : $(TARGET)
	$(MKDIR) build
	@echo -en "finished compiling.\n"
	@du -h $(OUTPUT_DIR)



#linux32 : CFLAGS += -m32
linux32 : $(objects)
	$(MKDIR) build
	$(CC) $(CFLAGS) $^ -o $(OUTPUT_DIR) $(CPPLIBS)


linux64 : CFLAGS += -m64
linux64 : $(objects)
	$(MKDIR) build
	$(CC) $(CFLAGS) $^ -o $(OUTPUT_DIR) $(CPPLIBS)



win32 : CC := $(WINCC)
win32 : CFLAGS += -m32
win32 : $(objects)
	$(MKDIR) build
	$(CC) $(CFLAGS) $^ -o $(OUTPUT_DIR) $(CPPLIBS)


win64 : CC := $(WINCC)
win64 : CFLAGS += -m64
win64 : $(objects)
	$(MKDIR) build
	$(CC) $(CFLAGS) $^ -o $(OUTPUT_DIR) $(CPPLIBS)



arm : CC := $(ARMCC)
arm : $(objects)
	$(CC) $(CFLAGS) $^ -o $(OUTPUT_DIR) $(CPPLIBS) 


android : 
	$(MAKE) -C jni/



%.o : %.cpp
	$(CPP) $(CPPFLAGS) -c $^ -o $@

%.o : %.c
	$(CC) $(CPPFLAGS) -c $^ -o $@



install : 
	sudo $(CP) $(OUTPUT_DIR) /usr/bin/
	sudo $(CP) arcadeclient.1 /usr/share/man/man1/
	sudo gzip /usr/share/man/man1/arcadeclient.1


uninstall : 



clean :
	$(RM) *.o
