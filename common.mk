# Common definitions shared by every module Makefile.
#
# Usage, at the top of <module>/Makefile:
#   include ../common.mk
#
# Options (work from the top-level folder or from a module folder):
#   make ASAN=1        Build with AddressSanitizer. Output goes to separate
#                      asan/ subfolders of obj, bin and lib, so sanitized and
#                      regular builds never mix.
#   make DFLAGS=-DFOO  Pass extra preprocessor definitions.

ASAN ?= 0

INCDIR = ../inc
SRCDIR = .
OBJDIR = obj
BINDIR = bin
LIBDIR = ../lib

RM = rm -f
RMDIR = rm -rf
MKDIR = mkdir -p

CC = gcc
AR = ar
ARFLAGS = -rcsv
INC = -I $(INCDIR)
CFLAGS = -c -Wall -Wextra -g
DFLAGS =
LDFLAGS =

ifeq ($(ASAN),1)
OBJDIR = obj/asan
BINDIR = bin/asan
LIBDIR = ../lib/asan
CFLAGS += -O1 -fno-omit-frame-pointer -fsanitize=address
LDFLAGS += -fsanitize=address
endif

vpath %.o $(OBJDIR)

.DEFAULT_GOAL := all

$(OBJDIR):
	$(MKDIR) $(OBJDIR)

$(BINDIR):
	$(MKDIR) $(BINDIR)

$(LIBDIR):
	$(MKDIR) $(LIBDIR)
