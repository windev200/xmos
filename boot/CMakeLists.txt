project("xmldr")

set(CMAKE_C_COMPILER clang-cl)
set(CMAKE_CXX_COMPILER clang-cl)
set(CMAKE_AR llvm-ar)
set(CMAKE_RANLIB llvm-ranlib)
set(CMAKE_SYSTEM_PROCESSOR "AMD64")

set(CMAKE_C_COMPILER_WORKS 1)
set(CMAKE_CXX_COMPILER_WORKS 1)

if(MSVC)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /ENTRY:EfiEntry")
    add_compile_options("/GS-")
    string(REGEX REPLACE "/RTC(su|[1su])" "" CMAKE_C_FLAGS "${CMAKE_C_FLAGS}")
    string(REGEX REPLACE "/RTC(su|[1su])" "" CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG}")

    # work around bug in Visual Studio
    if (${MSVC_CXX_ARCHITECTURE_ID} STREQUAL "X86")
        set(CMAKE_SYSTEM_PROCESSOR "X86")
    endif()
else()
    add_compile_options(-fno-stack-check -fno-stack-protector -mno-stack-arg-probe)
endif()

set(SRC boot.c)
set(CMAKE_EXPORT_COMPILE_COMMANDS true)
add_executable(xmldr ${SRC})

include_directories(include)

set_target_properties(xmldr PROPERTIES SUFFIX ".efi")

target_compile_options(xmldr PRIVATE
     $<$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:AppleClang>,$<CXX_COMPILER_ID:GNU>>:
          -Wall -Wextra -Werror-implicit-function-declaration -Wno-address-of-packed-member -Wno-packed-not-aligned -Werror=pointer-arith>
     $<$<CXX_COMPILER_ID:MSVC>:
          /W4>)

if(${CMAKE_C_COMPILER_ID} STREQUAL "GNU" OR ${CMAKE_C_COMPILER_ID} STREQUAL "Clang")
target_compile_options(xmldr PRIVATE "-ffreestanding")
target_compile_options(xmldr PRIVATE "-fno-stack-protector")
target_compile_options(xmldr PRIVATE "-fno-stack-check")
target_compile_options(xmldr PRIVATE "-mno-stack-arg-probe")

target_link_options(xmldr PRIVATE "-nostdlib")
target_link_options(xmldr PRIVATE "-shared")
target_link_options(xmldr PRIVATE "-nodefaultlibs")

if(${CMAKE_C_COMPILER_ID} STREQUAL "Clang")
    target_link_options(xmldr PRIVATE "-Wl,--subsystem,efi_application")
else()
    target_link_options(xmldr PRIVATE "-Wl,--subsystem,10")
endif()


target_link_options(xmldr PRIVATE "-eEfiEntry")

elseif(MSVC)
target_link_options(xmldr PRIVATE "/SUBSYSTEM:EFI_APPLICATION")
endif()