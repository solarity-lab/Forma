CC      	 := gcc
SRC     	 := $(wildcard *.c)
OBJ     	 := $(SRC:.c=.o)
ASM     	 := $(SRC:.c=.s)

OUT     	 := forma
DEBUG   	 := dforma
OPT     	 := oforma
ASAN    	 := sdforma
LIB     	 := libForma.a
ASM_OUT 	 := forma.s

CFLAGS_DEBUG := -g -O0 -Wall -Wextra -DDEBUG
CFLAGS_REL   := -g
CFLAGS_OPT   := -O3 -flto -march=native -fomit-frame-pointer -DNDEBUG
CFLAGS_ASM   := -S -fverbose-asm -O2

ifeq ($(OS),Windows_NT)
    EXT 	:= .exe
    RM  	:= del /Q
    RMDIR   := rmdir /S /Q
    EXPORT  :=
    AR 		:= ar
    CAT     := type
    NULL    := nul
    # ASAN trên Windows cần clang hoặc MSVC
    # MinGW không hỗ trợ tốt, dùng debug build thay thế
    CFLAGS_ASAN  := -g -O0 -Wall -Wextra -DDEBUG -fno-omit-frame-pointer
    ASAN_WARNING := @echo WARNING: ASAN not fully supported on MinGW, building debug version instead...
else
    EXT 	:=
    RM  	:= rm -f
    RMDIR   := rm -rf
    EXPORT  := -rdynamic
    AR 		:= ar
    CAT     := cat
    NULL    := /dev/null
    CFLAGS_ASAN  := -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer
    ASAN_WARNING :=
endif

# Filter out the combined assembly file from cleanup
ASM_TEMP := $(filter-out $(ASM_OUT),$(ASM))

# All targets that don't create files
.PHONY: all bin debug optimize asan lib asm clean help

# Default target
all: bin debug optimize lib

bin:  	  $(OUT)$(EXT)

debug: 	  $(DEBUG)$(EXT)

optimize: $(OPT)$(EXT)

asan:     $(ASAN)$(EXT)

lib:      $(LIB)

asm:      $(ASM_OUT)

# Build rules
$(OUT)$(EXT): $(SRC)
	@echo Building RELEASE...
	$(CC) $(CFLAGS_REL) $(EXPORT) $^ -o $@

$(DEBUG)$(EXT): $(SRC)
	@echo Building DEBUG...
	$(CC) $(CFLAGS_DEBUG) $(EXPORT) $^ -o $@

$(OPT)$(EXT): $(SRC)
	@echo Building OPTIMIZED...
	$(CC) $(CFLAGS_OPT) $(EXPORT) $^ -o $@

$(ASAN)$(EXT): $(SRC)
	$(ASAN_WARNING)
	@echo Building ASAN...
	$(CC) $(CFLAGS_ASAN) $(EXPORT) $^ -o $@

$(LIB): $(OBJ)
	@echo Building STATIC LIB...
	$(AR) rcs $@ $^

$(ASM_OUT): $(ASM)
	@echo Combining ASSEMBLY files...
	$(CAT) $^ > $@
	@echo Cleaning temporary assembly files...
ifeq ($(OS),Windows_NT)
	@for %%f in ($(ASM_TEMP)) do @if exist %%f $(RM) %%f 2>$(NULL)
else
	@$(RM) $(ASM_TEMP) 2>$(NULL) || true
endif

# Pattern rules
%.s: %.c
	@echo Compiling $< to assembly...
	$(CC) $(CFLAGS_ASM) $< -o $@

%.o: %.c
	$(CC) -c $< -o $@

# Clean target
clean:
ifeq ($(OS),Windows_NT)
	@echo Cleaning on Windows...
	@if exist *.o $(RM) *.o 2>$(NULL) || echo.
	@if exist *.s $(RM) *.s 2>$(NULL) || echo.
	@if exist $(OUT)$(EXT) $(RM) $(OUT)$(EXT) 2>$(NULL) || echo.
	@if exist $(DEBUG)$(EXT) $(RM) $(DEBUG)$(EXT) 2>$(NULL) || echo.
	@if exist $(OPT)$(EXT) $(RM) $(OPT)$(EXT) 2>$(NULL) || echo.
	@if exist $(ASAN)$(EXT) $(RM) $(ASAN)$(EXT) 2>$(NULL) || echo.
	@if exist $(LIB) $(RM) $(LIB) 2>$(NULL) || echo.
else
	@echo Cleaning on Linux...
	@$(RM) *.o *.s 2>$(NULL) || true
	@$(RM) $(OUT) $(DEBUG) $(OPT) $(ASAN) $(LIB) 2>$(NULL) || true
endif
	@echo Clean complete!

# Help target
help:
	@echo Available targets:
	@echo   all       - Build release, debug, optimized, and library
	@echo   bin       - Build release version
	@echo   debug     - Build debug version
	@echo   optimize  - Build optimized version
	@echo   asan      - Build with AddressSanitizer (Linux) or debug (Windows)
	@echo   lib       - Build static library
	@echo   asm       - Generate combined assembly file
	@echo   clean     - Remove all build artifacts
	@echo   help      - Show this help message