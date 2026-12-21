# --------------------------- #
# ----- GadgetCoreTests ----- #
# --------------------------- #
file (GLOB_RECURSE TEST_SRC_FILES CONFIGURE_DEPENDS
	"*.cpp"
	"*.h"
	"*.hpp"
)

add_executable (GadgetCoreTests ${TEST_SRC_FILES})
set_target_properties(GadgetCoreTests PROPERTIES
	CXX_EXTENSIONS NO
	CXX_SCAN_FOR_MODULES OFF
)
GadgetCore_EnableIPO(GadgetCoreTests)

target_include_directories(GadgetCoreTests PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}"
)

target_include_directories(GadgetCoreTests SYSTEM PRIVATE
	$<TARGET_PROPERTY:Catch2::Catch2WithMain,INTERFACE_INCLUDE_DIRECTORIES>
)

target_link_libraries(GadgetCoreTests
	PRIVATE
		GadgetCore
		Catch2::Catch2WithMain
)

list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)

if (NOT CMAKE_CROSSCOMPILING)
	include(CTest)
	include(Catch)
	catch_discover_tests(GadgetCoreTests)
else()
	add_test(NAME GadgetCoreTests COMMAND GadgetCoreTests)
endif()

# --------------------------------- #
# ----- GadgetCoreHeaderTests ----- #
# --------------------------------- #
option(GADGETCORE_BUILD_HEADER_TESTS "Build standalone compile tests for every public header" ON)

if (GADGETCORE_BUILD_HEADER_TESTS)
	file(GLOB_RECURSE HEADER_TEST_HEADERS CONFIGURE_DEPENDS
		"${PROJECT_SOURCE_DIR}/include/*.h"
		"${PROJECT_SOURCE_DIR}/include/*.hpp"
	)

	set(HEADER_TEST_SRCS "")
	foreach(HEADER IN LISTS HEADER_TEST_HEADERS)
		file(RELATIVE_PATH REL_HEADER "${PROJECT_SOURCE_DIR}/include" "${HEADER}")
		set(GEN_CPP "${CMAKE_CURRENT_BINARY_DIR}/header_tests/${REL_HEADER}.cpp")

		file(GENERATE OUTPUT "${GEN_CPP}" CONTENT "#include <${REL_HEADER}>\n")
		list(APPEND HEADER_TEST_SRCS "${GEN_CPP}")
	endforeach()

	add_library(GadgetCoreHeaderTests OBJECT ${HEADER_TEST_SRCS})
	set_target_properties(GadgetCoreHeaderTests PROPERTIES
		CXX_EXTENSIONS NO
		CXX_SCAN_FOR_MODULES OFF
		UNITY_BUILD OFF
		DISABLE_PRECOMPILE_HEADERS ON
		CXX_CLANG_TIDY ""
		MSVC_DEBUG_INFORMATION_FORMAT "Embedded"
	)

	target_link_libraries(GadgetCoreHeaderTests
		PRIVATE
			GadgetCore
	)
endif()
