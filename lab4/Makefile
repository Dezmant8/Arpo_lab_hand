# The two projects use the compiler paths from Eco.Lab4_20261202.
ECO_TOOLCHAIN ?= $(abspath ../.eco/lab4)
ECO_FRAMEWORK ?= $(abspath ../.eco/lab4/Eco.Framework)
ECO_LAB4_TEMPLATE ?= $(abspath ../.eco/lab4/Template)
export ECO_TOOLCHAIN ECO_FRAMEWORK ECO_LAB4_TEMPLATE

ASSEMBLY = AssemblyFiles/EcoOS/aarch64_gcc_13_2_1
UART = Eco.Uart1Lab/$(ASSEMBLY)
OS = MySimpleEcoOS/$(ASSEMBLY)
HOST_CC ?= cc

.PHONY: all test run clean
all:
	$(MAKE) -C $(UART)
	$(MAKE) -C $(OS) Pi3-64

test: all
	mkdir -p build
	$(HOST_CC) -std=c89 -pedantic-errors -Wall -Wextra -Werror -DECO_OS \
	  -isystem "$(ECO_FRAMEWORK)/Eco.Core1/SharedFiles" -IEco.Uart1Lab/HeaderFiles \
	  tests/registers.c Eco.Uart1Lab/SourceFiles/Pl011.c -o build/registers
	./build/registers
	python3 tests/serial_echo.py $(OS)/kernel8.img

run: all
	cd $(OS) && bash "$(ECO_LAB4_TEMPLATE)/MySimpleEcoOS/$(ASSEMBLY)/run.sh"

clean:
	$(MAKE) -C $(UART) clean
	$(MAKE) -C $(OS) clean
