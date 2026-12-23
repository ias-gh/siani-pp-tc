CXXFLAGS ?= -O3 -Wall -Wextra -Wpedantic

ifeq ($(OS),Windows_NT)
SHELL := cmd.exe
.SHELLFLAGS := /C
EXE := .exe
run = .\$(1)$(EXE)
MOVE := move /Y
DELETE := del /Q
else
run = ./$(1)
MOVE := mv -f
DELETE := rm -f
ifneq ($(wildcard .tools/maxima/bin/maxima),)
export MAXIMA_PREFIX := $(CURDIR)/.tools/maxima
MAXIMA ?= .tools/maxima/bin/maxima -l sbcl
endif
endif
MAXIMA ?= maxima

.PHONY: all interactivo clean FORCE
.DELETE_ON_ERROR:
modo := --defaults
interactivo: modo :=
all interactivo: render$(EXE)
	@$(call run,render) - < .resolution

# Se pregunta antes de comprobar si hace falta regenerar la cabecera.
.polynomial: FORCE configurar$(EXE)
	@$(call run,configurar) $(modo)

configurar$(EXE): configurar.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 $< $(LDFLAGS) $(LDLIBS) -o $@

formula.hpp: .polynomial gen_formula.mac generar.mac
	$(MAXIMA) --very-quiet < generar.mac
	$(MOVE) $@.tmp $@

render$(EXE): main.cpp formula.hpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 $< $(LDFLAGS) $(LDLIBS) -o $@

generados := .polynomial .resolution formula.hpp formula.hpp.tmp configurar$(EXE) render$(EXE) fractal.ppm
clean:
	$(if $(wildcard $(generados)),$(DELETE) $(wildcard $(generados)))
