# VS Code ve CMake kullananlar için. Visual Studio'da SFML.slnx açılır.
#
# Her .cpp dosyası bağımsız bir programdır; her biri için ayrı bir hedef oluşur.
# COK_DOSYALI listesindeki klasörlerde bütün dosyalar tek programdır.
cmake_minimum_required(VERSION 3.21)
project(Sfml_Calismalari LANGUAGES CXX)

# Kutuphaneler/SFML, Visual C++ için derlenmiştir; başka derleyiciyle bağlanamaz.
if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "64 bit Visual C++ derleyicisini seçin (Visual Studio ... amd64).")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(/W4 /utf-8 /permissive-)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Audio CONFIG
    PATHS "${CMAKE_CURRENT_SOURCE_DIR}/Kutuphaneler/SFML" NO_DEFAULT_PATH)

set(COK_DOSYALI 02_Projeler/Sekil_Sinifi 02_Projeler/Tugla_Kirma)

file(GLOB_RECURSE KAYNAKLAR CONFIGURE_DEPENDS
    RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}"
    "01_Dersler/*.cpp" "02_Projeler/*.cpp")

function(program_ekle hedef klasor)
    add_executable("${hedef}" ${ARGN})
    set_target_properties("${hedef}" PROPERTIES FOLDER "${klasor}")
    target_link_libraries("${hedef}" PRIVATE SFML::Graphics SFML::Audio)
    # SFML DLL'leri programın yanına kopyalanır.
    add_custom_command(TARGET "${hedef}" POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            $<TARGET_RUNTIME_DLLS:${hedef}> $<TARGET_FILE_DIR:${hedef}>
        COMMAND_EXPAND_LISTS)
endfunction()

foreach(klasor IN LISTS COK_DOSYALI)
    set(dosyalar ${KAYNAKLAR})
    list(FILTER dosyalar INCLUDE REGEX "^${klasor}/")
    list(FILTER KAYNAKLAR EXCLUDE REGEX "^${klasor}/")
    string(REPLACE "/" "-" hedef "${klasor}")
    program_ekle("${hedef}" "${klasor}" ${dosyalar})
endforeach()

foreach(kaynak IN LISTS KAYNAKLAR)
    string(REGEX REPLACE "\\.cpp$" "" hedef "${kaynak}")
    string(REPLACE "/" "-" hedef "${hedef}")
    get_filename_component(klasor "${kaynak}" DIRECTORY)
    program_ekle("${hedef}" "${klasor}" "${kaynak}")
endforeach()
