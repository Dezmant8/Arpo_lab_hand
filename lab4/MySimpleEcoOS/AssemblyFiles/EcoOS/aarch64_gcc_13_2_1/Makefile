ifeq ($(OS), Windows_NT)
	#WINDOWS USE THESE DEFINITIONS
	RM = -del /Q /F
	MKDIR = mkdir
	SLASH = \\
	SWALLOW_OUTPUT = >nul 2>nul
	TOOLCHAIN = $(ECO_TOOLCHAIN)$(SLASH)eco-aarch64-none-elf-gcc-13.2.0-windows-x86_64$(SLASH)bin$(SLASH)
	TOOL = aarch64-none-elf-
else
	UNAME_S := $(shell uname -s)
	UNAME_M := $(shell uname -m)
	ifeq ($(UNAME_S),Darwin)
		# MACOS USE THESE DEFINITIONS
		RM = -rm -f
		MKDIR = mkdir -p
		SLASH = /
		SWALLOW_OUTPUT = >/dev/null 2>&1
		TOOL = aarch64-none-elf-
		ifeq ($(UNAME_M),arm64)
			TOOLCHAIN = $(ECO_TOOLCHAIN)$(SLASH)eco-aarch64-none-elf-gcc-13.2.0-macos-arm64$(SLASH)bin$(SLASH)
		else
			TOOLCHAIN = $(ECO_TOOLCHAIN)$(SLASH)eco-aarch64-none-elf-gcc-13.2.0-macos-x86_64$(SLASH)bin$(SLASH)
		endif
	else
		# LINUX / WSL USE THESE DEFINITIONS
		RM = -rm -f
		MKDIR = mkdir -p
		SLASH = /
		SWALLOW_OUTPUT = >/dev/null 2>&1
		TOOLCHAIN = $(ECO_TOOLCHAIN)$(SLASH)eco-aarch64-none-elf-gcc-13.2.0-linux-x86_64$(SLASH)bin$(SLASH)
		TOOL = aarch64-none-elf-
	endif
endif

TARGET ?= 1
DEBUG ?= 0

ifeq ($(TARGET), 1)
OUT_TARGET = EcoOS
ifeq ($(DEBUG), 1)
CONFIG_TARGET = StaticDebug
CCFLAGS_TARGET = -Wall -g -DECO_LIB
LDFLAGS_TARGET =
ARCH_TARGET = arm64-v8a
else
CONFIG_TARGET = StaticRelease
CCFLAGS_TARGET = -DECO_LIB
LDFLAGS_TARGET =
ARCH_TARGET = arm64-v8a
endif
else
OUT_TARGET = EcoOS
ifeq ($(DEBUG), 1)
CONFIG_TARGET = DynamicDebug
CCFLAGS_TARGET = -Wall -g -DECO_DLL
LDFLAGS_TARGET =
ARCH_TARGET = arm64-v8a
else
CONFIG_TARGET = DynamicRelease
CCFLAGS_TARGET = -DECO_DLL
LDFLAGS_TARGET =
ARCH_TARGET = arm64-v8a
endif
endif

INC = -I../../../../tests \
-I ..$(SLASH)..$(SLASH)..$(SLASH)HeaderFiles \
-I ..$(SLASH)..$(SLASH)..$(SLASH)SharedFiles \
-I ..$(SLASH)..$(SLASH)..$(SLASH)..$(SLASH)Eco.Uart1Lab$(SLASH)SharedFiles \
-I $(ECO_FRAMEWORK)$(SLASH)Eco.IPCC.Mailbox1$(SLASH)SharedFiles \
-I $(ECO_FRAMEWORK)$(SLASH)Eco.VFB1$(SLASH)SharedFiles \
-I $(ECO_FRAMEWORK)$(SLASH)Eco.Core1$(SLASH)SharedFiles \
-I $(ECO_FRAMEWORK)$(SLASH)Eco.InterfaceBus1$(SLASH)SharedFiles \
-I $(ECO_FRAMEWORK)$(SLASH)Eco.MemoryManager1$(SLASH)SharedFiles

LIB = \
-L ..$(SLASH)..$(SLASH)..$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)$(ARCH_TARGET)$(SLASH)$(CONFIG_TARGET) \
-L ..$(SLASH)..$(SLASH)..$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)arm64-v8a$(SLASH)StaticRelease \
-L ..$(SLASH)..$(SLASH)..$(SLASH)..$(SLASH)Eco.Uart1Lab$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)arm64-v8a$(SLASH)StaticRelease \
-L $(ECO_FRAMEWORK)$(SLASH)Eco.IPCC.Mailbox1$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)$(ARCH_TARGET)$(SLASH)StaticRelease \
-L $(ECO_FRAMEWORK)$(SLASH)Eco.VFB1$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)$(ARCH_TARGET)$(SLASH)StaticRelease \
-L $(ECO_FRAMEWORK)$(SLASH)Eco.InterfaceBus1$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)$(ARCH_TARGET)$(SLASH)StaticRelease \
-L $(ECO_FRAMEWORK)$(SLASH)Eco.MemoryManager1$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)$(ARCH_TARGET)$(SLASH)StaticRelease


# source files.
SRC = \
..$(SLASH)..$(SLASH)..$(SLASH)SourceFiles$(SLASH)MySimpleEcoOS.c ../../../../tests/UartCases.c


Pi3-64: CFLAGS = $(CCFLAGS_TARGET) -std=c89 -Wall -Wextra -mstrict-align -Wno-missing-braces -march=armv8-a+simd -mtune=cortex-a53  -fno-tree-loop-vectorize -fno-tree-slp-vectorize -fno-builtin -nostdlib -nostartfiles -DECO_OS -DECO_AARCH64 -DECO_BCM283X -DUGUID_UTILITY $(INC)
Pi3-64: IMGFILE = kernel8.img
LINKERFILE = $(ECO_LAB4_TEMPLATE)/MySimpleEcoOS/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1/startup.ld
PISTART = $(ECO_LAB4_TEMPLATE)/MySimpleEcoOS/SourceFiles/entry.S

LDFLAGS = -g -ggdb -nostartfiles -ffreestanding -fno-asynchronous-unwind-tables -fomit-frame-pointer

LIBFLAGS=-static $(LIB) -lABEAF60061DB4BD99069992F52B8C41D -l939B1DCDB6404F7D9C072291AF252188 -lF10BC39A4F2143CF8A1E104650A2C302 -l00000000000000000000000042757331 -l0000000000000000000000004D656D31

LINKERFLAGS= -g -ggdb -fno-builtin
ASMFLAGS=-nostartfiles -ffreestanding -fno-asynchronous-unwind-tables -fomit-frame-pointer -Wa,-a>list.txt"

# compiler
GNU = $(TOOLCHAIN)
CC = $(TOOL)gcc
AR = $(TOOL)gcc-ar
NM = $(TOOL)nm
OBJCOPY = $(TOOL)objcopy
OBJDUMP = $(TOOL)objdump

# The name of the assembler listing file to generate.
LIST = kernel.list

# The name of the map file to generate.
MAP = kernel.map

UART_LIB = ../../../../Eco.Uart1Lab/BuildFiles/EcoOS/arm64-v8a/StaticRelease/libABEAF60061DB4BD99069992F52B8C41D.a

.PHONY: Pi3-64 all clean
Pi3-64: kernel8.img
all: Pi3-64

kernel8.img: kernel.elf
	$(GNU)$(OBJCOPY) -O binary $< $@
	$(GNU)$(NM) -n $< > $(MAP)

HEADERS = $(wildcard ../../../../Eco.Uart1Lab/SharedFiles/*.h ../../../../tests/*.h)

kernel.elf: $(SRC) $(HEADERS) $(PISTART) $(LINKERFILE) $(UART_LIB) Makefile
	$(GNU)$(CC) $(CFLAGS) $(LDFLAGS) $(LINKERFLAGS) -Wl,-T,"$(LINKERFILE)" -o $@ $(SRC) "$(PISTART)" $(LIBFLAGS)

clean:
	$(RM) kernel.elf kernel8.img $(MAP)
