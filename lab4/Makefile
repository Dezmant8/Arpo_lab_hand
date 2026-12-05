# The two projects use the compiler paths from Eco.Lab4_20261202.
ECO_TOOLCHAIN ?= $(abspath ../.eco/lab4)
ECO_FRAMEWORK ?= $(abspath ../.eco/lab4/Eco.Framework)
ECO_LAB4_TEMPLATE ?= $(abspath ../.eco/lab4/Template)
export ECO_TOOLCHAIN ECO_FRAMEWORK ECO_LAB4_TEMPLATE

ASSEMBLY = AssemblyFiles/EcoOS/aarch64_gcc_13_2_1
UART = Eco.Uart1Lab/$(ASSEMBLY)
OS_PROJECT = MySimpleEcoOS/$(ASSEMBLY)
ifeq ($(OS),Windows_NT)
HOST_CC ?= gcc
PYTHON ?= python
REGISTER_TEST = build\registers.exe
else
HOST_CC ?= cc
PYTHON ?= python3
REGISTER_TEST = build/registers
endif

HOST_CFLAGS = -std=c89 -pedantic-errors -Wall -Wextra -Werror -DECO_OS \
  -isystem "$(ECO_FRAMEWORK)/Eco.Core1/SharedFiles" -IEco.Uart1Lab/HeaderFiles

.PHONY: all test run clean
all:
	$(MAKE) -C $(UART)
	$(MAKE) -C $(OS_PROJECT) Pi3-64

test: all
ifeq ($(OS),Windows_NT)
	@if not exist build mkdir build
else
	mkdir -p build
endif
	$(HOST_CC) $(HOST_CFLAGS) tests/registers.c Eco.Uart1Lab/SourceFiles/Pl011.c -o "$(REGISTER_TEST)"
	"$(REGISTER_TEST)"
	$(PYTHON) tests/serial_echo.py $(OS_PROJECT)/kernel8.img

run: all
ifeq ($(OS),Windows_NT)
	cmd /d /c "$(subst /,\,$(OS_PROJECT)/run.bat)"
else
	bash "$(OS_PROJECT)/run.sh"
endif

clean:
	$(MAKE) -C $(UART) clean
	$(MAKE) -C $(OS_PROJECT) clean
