cmake_minimum_required (VERSION 3.28)

project ("GadgetCore" LANGUAGES C CXX)

# --------------------------------------- #
# ------------ CMake Scripts ------------ #
# --------------------------------------- #

include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/GadgetCoreUtils.cmake")

# --------------------------------------- #
# ------------ Build Options ------------ #
# --------------------------------------- #
option(GADGETCORE_BUILD_TESTS "Build tests for the GadgetCore project" ${PROJECT_IS_TOP_LEVEL})
option(GADGETCORE_BUILD_DEMOS "Build demos for the GadgetCore project" ${PROJECT_IS_TOP_LEVEL})
option(GADGETCORE_ENABLE_LOGGING "Enable/disable internal logging in GadgetCore (this also disables the Gadget::Logger framework entirely)" ON)
option(GADGETCORE_USE_DOUBLE_MATH "Use doubles instead of floats for internal math structures" ON)
option(GADGETCORE_ENABLE_ASSERTS "Enables internal GadgetCore asserts (this also disables the GADGET_ASSERT macros entirely)" ON)
option(GADGETCORE_ENABLE_CLANG_TIDY "Enable clang-tidy static analysis during build" ${PROJECT_IS_TOP_LEVEL})

if (EMSCRIPTEN)
	# Emscripten disables C++ exceptions and pthreads by default
	add_compile_options(-fwasm-exceptions -pthread)
	add_link_options(-fwasm-exceptions -pthread -sALLOW_MEMORY_GROWTH=1)
endif()

# --------------------------------------- #
# ----- Fetch External Dependencies ----- #
# --------------------------------------- #
include(FetchContent)

set(_GADGETCORE_PREV_BUILD_SHARED_LIBS_DEFINED FALSE)
if (DEFINED BUILD_SHARED_LIBS)
	set(_GADGETCORE_PREV_BUILD_SHARED_LIBS_DEFINED TRUE)
	set(_GADGETCORE_PREV_BUILD_SHARED_LIBS "${BUILD_SHARED_LIBS}")
endif()
set(BUILD_SHARED_LIBS OFF)
if (GADGETCORE_BUILD_TESTS)
	FetchContent_Declare(
		catch2
		GIT_REPOSITORY https://github.com/catchorg/Catch2.git
		GIT_TAG v3.16.1
		SYSTEM
		EXCLUDE_FROM_ALL
		GIT_SHALLOW TRUE
	)
	set(CATCH_INSTALL_DOCS OFF)
	set(CATCH_INSTALL_EXTRAS OFF)
	FetchContent_MakeAvailable(catch2)
	if (TARGET Catch2)
		# Match GadgetCore's C++ standard so C++17+ StringMaker specializations (e.g. std::string_view)
		# are compiled into Catch2 on MSVC/ClangCL, which otherwise default to C++14.
		target_compile_features(Catch2 PUBLIC cxx_std_23)
	endif()
endif()

FetchContent_Declare(
	SDL3
	GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
	GIT_TAG release-3.4.22
	SYSTEM
	EXCLUDE_FROM_ALL
	GIT_SHALLOW TRUE
)
set(SDL_TEST_LIBRARY OFF)
FetchContent_MakeAvailable(SDL3)
GadgetCore_SuppressWarnings(SDL3::SDL3 SDL_uclibc)

FetchContent_Declare(
	SDL3_Image
	GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
	GIT_TAG release-3.4.8
	SYSTEM
	EXCLUDE_FROM_ALL
	GIT_SHALLOW TRUE
)
set(SDLIMAGE_AVIF OFF) # This is on by default and gives us some nonsense unrecoverable error
set(SDLIMAGE_STB OFF)
set(SDLIMAGE_GIF OFF)
set(SDLIMAGE_LBM OFF)
set(SDLIMAGE_PCX OFF)
set(SDLIMAGE_PNM OFF)
set(SDLIMAGE_QOI OFF)
set(SDLIMAGE_TIF OFF)
set(SDLIMAGE_WEBP OFF)
set(SDLIMAGE_XCF OFF)
set(SDLIMAGE_XPM OFF)
set(SDLIMAGE_XV OFF)
set(SDLIMAGE_PNG OFF) # Disable PNG to avoid zlib conflicts with Assimp
FetchContent_MakeAvailable(SDL3_Image)
GadgetCore_SuppressWarnings(SDL3_image::SDL3_image)

FetchContent_Declare(
	Assimp
	GIT_REPOSITORY https://github.com/assimp/assimp.git
	GIT_TAG v6.0.6
	SYSTEM
	EXCLUDE_FROM_ALL
	GIT_SHALLOW TRUE
)
set(ASSIMP_WARNINGS_AS_ERRORS OFF)
set(ASSIMP_BUILD_TESTS OFF)
set(ASSIMP_NO_EXPORT ON)

set(ASSIMP_BUILD_ALL_IMPORTERS_BY_DEFAULT OFF)
set(ASSIMP_BUILD_3DS_IMPORTER ON)
set(ASSIMP_BUILD_ASSBIN_IMPORTER ON)
set(ASSIMP_BUILD_GLTF_IMPORTER ON)
set(ASSIMP_BUILD_COLLADA_IMPORTER ON)
set(ASSIMP_BUILD_OBJ_IMPORTER ON)
set(ASSIMP_BUILD_PLY_IMPORTER ON)
set(ASSIMP_BUILD_BLEND_IMPORTER ON)
set(ASSIMP_BUILD_FBX_IMPORTER ON)
set(ASSIMP_BUILD_RAW_IMPORTER ON)
set(ASSIMP_BUILD_STL_IMPORTER ON)
set(ASSIMP_BUILD_USD_IMPORTER OFF) # I would like to support this but build fails on Linux

if (EMSCRIPTEN)
	set(ASSIMP_BUILD_ZLIB ON)
endif()

FetchContent_MakeAvailable(Assimp)
if (ANDROID AND TARGET assimp)
	target_compile_definitions(assimp PRIVATE USE_FILE32API) # Forces minizip to use standard fopen instead of missing fopen64
endif()
if (EMSCRIPTEN AND TARGET assimp)
	# Work around missing <iosfwd>/<ostream> include in Assimp v6.0.6's vendored poly2tri with newer libc++
	target_compile_options(assimp PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:SHELL:-include iosfwd>")
endif()
GadgetCore_SuppressWarnings(assimp zlibstatic)

FetchContent_Declare(
	json
	GIT_REPOSITORY https://github.com/nlohmann/json.git
	GIT_TAG v3.12.0
	SYSTEM
	EXCLUDE_FROM_ALL
	GIT_SHALLOW TRUE
)
set(JSON_BuildTests OFF)
FetchContent_MakeAvailable(json)

if (_GADGETCORE_PREV_BUILD_SHARED_LIBS_DEFINED)
	set(BUILD_SHARED_LIBS "${_GADGETCORE_PREV_BUILD_SHARED_LIBS}")
else()
	unset(BUILD_SHARED_LIBS)
endif()
unset(_GADGETCORE_PREV_BUILD_SHARED_LIBS_DEFINED)
unset(_GADGETCORE_PREV_BUILD_SHARED_LIBS)

# --------------------------------------- #
# ------------ Setup Tooling ------------ #
# --------------------------------------- #

if (GADGETCORE_ENABLE_CLANG_TIDY)
	GadgetCore_SetExceptionFlag(EXCEPTION_FLAG)
	GadgetCore_EnableClangTidy("${EXCEPTION_FLAG}" ".*[/\\\\]include[/\\\\]GCore[/\\\\]")
endif()

# --------------------------------------- #
# ------------ Setup Target ------------- #
# --------------------------------------- #
file (GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS
	"src/*.cpp"
	"src/*.h"
	"src/*.hpp"
)

file (GLOB_RECURSE INC_FILES CONFIGURE_DEPENDS
	"include/*.h"
	"include/*.hpp"
)

add_library(GadgetCore STATIC ${SRC_FILES} ${INC_FILES})

set_target_properties(GadgetCore PROPERTIES
	CXX_EXTENSIONS NO
	CXX_SCAN_FOR_MODULES OFF
)
GadgetCore_EnableIPO(GadgetCore)

target_compile_features(GadgetCore PUBLIC cxx_std_23)

target_include_directories(GadgetCore
	PUBLIC
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
		$<INSTALL_INTERFACE:include>
	PRIVATE
		${CMAKE_CURRENT_SOURCE_DIR}/include/GCore
)
target_include_directories(GadgetCore SYSTEM PRIVATE ${assimp_SOURCE_DIR}/src)

target_link_libraries(GadgetCore
	PUBLIC
		SDL3::SDL3
		nlohmann_json::nlohmann_json
	PRIVATE
		SDL3_image::SDL3_image
		assimp::assimp
)

# Treat discarding a [[nodiscard]] as an error
GadgetCore_NoDiscardAsError(GadgetCore)

# Enable standard compiler warnings
GadgetCore_EnableWarnings(GadgetCore)

# Enable standard-conforming preprocessor on MSVC for C++20 __VA_OPT__
target_compile_options(GadgetCore PUBLIC
	$<$<CXX_COMPILER_ID:MSVC>:/Zc:preprocessor>
)

# --------------------------------------- #
# ----- Build Type Specific Config ------ #
# --------------------------------------- #
target_compile_definitions(GadgetCore PUBLIC
	$<$<CONFIG:Debug>:GADGET_BUILD_DEBUG>
	$<$<CONFIG:Release,RelWithDebInfo,MinSizeRel>:GADGET_BUILD_RELEASE>
)

if (NOT GADGETCORE_ENABLE_LOGGING)
	target_compile_definitions(GadgetCore PUBLIC GADGET_BUILD_NO_LOGGING)
endif()

if (GADGETCORE_USE_DOUBLE_MATH)
	target_compile_definitions(GadgetCore PUBLIC GADGET_BUILD_USE_DOUBLE_MATH)
endif()

if (NOT GADGETCORE_ENABLE_ASSERTS)
	target_compile_definitions(GadgetCore PUBLIC GADGET_BUILD_NO_ASSERT)
endif()

# --------------------------------------- #
# ------ Platform Specific Config ------- #
# --------------------------------------- #

if (CMAKE_SYSTEM_NAME STREQUAL "Windows")
	target_compile_definitions(GadgetCore
		PUBLIC
			GADGET_PLATFORM_TYPE_PC
			GADGET_PLATFORM_WINDOWS
	)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
	target_compile_definitions(GadgetCore
		PUBLIC
			GADGET_PLATFORM_TYPE_PC
			GADGET_PLATFORM_MACOS
	)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
	target_compile_definitions(GadgetCore
		PUBLIC
			GADGET_PLATFORM_TYPE_PC
			GADGET_PLATFORM_LINUX
	)
elseif(ANDROID)
	target_compile_definitions(GadgetCore
		PUBLIC
			GADGET_PLATFORM_TYPE_MOBILE
			GADGET_PLATFORM_ANDROID
	)
elseif(EMSCRIPTEN)
	target_compile_definitions(GadgetCore
		PUBLIC
			GADGET_PLATFORM_TYPE_WEB
			GADGET_PLATFORM_WEB
	)
endif()

target_compile_definitions(GadgetCore
	PUBLIC
		GADGET_PLATFORM_SUPPORTS_RANDOM_DEVICE
)

message(STATUS "--- System Info ---")
message(STATUS "Target OS:   ${CMAKE_SYSTEM_NAME}")
message(STATUS "Target Arch: ${CMAKE_SYSTEM_PROCESSOR}")
message(STATUS "Host OS:     ${CMAKE_HOST_SYSTEM_NAME}")
message(STATUS "C Compiler:  ${CMAKE_C_COMPILER}")
message(STATUS "CXX Compiler: ${CMAKE_CXX_COMPILER}")

# --------------------------- #
# ---------- Tests ---------- #
# --------------------------- #
if (GADGETCORE_BUILD_TESTS)
	add_subdirectory(tests)
endif()

# --------------------------- #
# ---------- Demos ---------- #
# --------------------------- #
if (GADGETCORE_BUILD_DEMOS)
	add_subdirectory(demos)
endif()
