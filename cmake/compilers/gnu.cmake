# GNU style (GCC/Clang) compiler specific settings

if(NOT CMAKE_C_COMPILER_FRONTEND_VARIANT MATCHES "GNU")
    return()
endif()

include(utils/arch)

enable_language(ASM)

set(ASM_SOURCES
    ${SOURCE_DIR}/asm/ftola.c
    ${SOURCE_DIR}/asm/snapvector.c
)

add_compile_options(-Wall -Wimplicit -Wshadow
    -Wstrict-prototypes -Wformat=2  -Wformat-security
    -Wstrict-aliasing=2 -Wmissing-format-attribute
    -Wdisabled-optimization -Werror-implicit-function-declaration -Wno-unused-variable)

add_compile_options(-Wno-format-zero-length -Wno-format-nonliteral)

# There are lots of instances of union based aliasing in the code
# that rely on the compiler not optimising them away, so disable it
add_compile_options(-fno-strict-aliasing)

# This is necessary to hide all symbols unless explicitly exported
# via the Q_EXPORT macro
add_compile_options(-fvisibility=hidden)

if(NOT CMAKE_CROSSCOMPILING)
	add_compile_options(-march=native)
	if(ARCH MATCHES "AMD64|x86_64|x64")
		add_compile_options(-mfpmath=sse)
	endif()
endif()

add_compile_options(-Os -ftree-vectorize -ffunction-sections -fdata-sections)

if(CMAKE_C_COMPILER_ID MATCHES "GNU")
	add_compile_options(-fexpensive-optimizations -fopenmp-simd)
else()
	add_compile_options(-fopenmp -Wno-gnu-alignof-expression)
endif()

add_link_options(-Wl,--gc-sections -Wl,--print-gc-sections -Wl,-s)
