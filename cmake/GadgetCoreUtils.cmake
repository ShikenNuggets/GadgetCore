include_guard()

function(GadgetCore_SetExceptionFlag outExceptionFlagVar)
	if (CMAKE_CXX_COMPILER_ID MATCHES "MSVC" OR CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
		set(${outExceptionFlagVar} "/EHsc" PARENT_SCOPE)
	elseif (CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
		set(${outExceptionFlagVar} "-fexceptions" PARENT_SCOPE)
	else()
		set(${outExceptionFlagVar} "" PARENT_SCOPE)
	endif()
endfunction()

function(GadgetCore_EnableClangTidy exceptionFlag headerFilter)
	# TODO - See if we get clang-tidy to work reliably with Android Studio
	if (NOT ANDROID)
		find_program(CLANG_TIDY_EXE NAMES clang-tidy)

		if (CLANG_TIDY_EXE)
			set(clangTidyCmd
				"${CLANG_TIDY_EXE}"
				"--header-filter=${headerFilter}"
			)
			if (exceptionFlag)
				list(APPEND clangTidyCmd "-extra-arg=${exceptionFlag}")
			endif()

			set(CMAKE_CXX_CLANG_TIDY ${clangTidyCmd} PARENT_SCOPE)
			message(STATUS "clang-tidy checks enabled (${CLANG_TIDY_EXE})")
		else()
			message(STATUS "clang-tidy not found, will not run checks")
		endif()
	endif()
endfunction()

function(GadgetCore_NoDiscardAsError target)
	target_compile_options(${target} PRIVATE
		$<$<CXX_COMPILER_ID:MSVC>:/we4834>
		$<$<OR:$<CXX_COMPILER_ID:GNU>,$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:AppleClang>>:-Werror=unused-result>
	)
endfunction()

function(GadgetCore_EnableWarnings target)
	target_compile_options(${target} PRIVATE
		$<$<CXX_COMPILER_ID:MSVC>:/W3>
		$<$<OR:$<CXX_COMPILER_ID:GNU>,$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:AppleClang>>:-Wall -Wextra -Wpedantic>
		$<$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:AppleClang>>:-Wno-missing-designated-field-initializers>
	)
endfunction()

function(GadgetCore_EnableIPO)
	get_property(_ipoChecked GLOBAL PROPERTY _GADGETCORE_IPO_CHECKED)
	if (NOT _ipoChecked)
		include(CheckIPOSupported)
		check_ipo_supported(RESULT _ipoSupported OUTPUT _ipoError LANGUAGES CXX)
		set_property(GLOBAL PROPERTY _GADGETCORE_IPO_CHECKED TRUE)
		set_property(GLOBAL PROPERTY _GADGETCORE_IPO_SUPPORTED "${_ipoSupported}")

		if (_ipoSupported)
			message(STATUS "IPO/LTO enabled for release configurations")
		else()
			message(STATUS "IPO/LTO is not supported for CXX: ${_ipoError}")
		endif()
	endif()

	get_property(_ipoSupported GLOBAL PROPERTY _GADGETCORE_IPO_SUPPORTED)
	if (NOT _ipoSupported)
		return()
	endif()

	foreach(_target IN LISTS ARGN)
		if (TARGET ${_target})
			set_target_properties(${_target} PROPERTIES
				INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE
				INTERPROCEDURAL_OPTIMIZATION_RELWITHDEBINFO TRUE
				INTERPROCEDURAL_OPTIMIZATION_MINSIZEREL TRUE
			)
		endif()
	endforeach()
endfunction()

function(GadgetCore_SuppressWarnings)
	foreach(_target IN LISTS ARGN)
		if (NOT TARGET ${_target})
			continue()
		endif()

		get_target_property(_aliased ${_target} ALIASED_TARGET)
		if (_aliased)
			set(_target ${_aliased})
		endif()

		get_target_property(_type ${_target} TYPE)
		if (_type STREQUAL "INTERFACE_LIBRARY")
			continue()
		endif()

		target_compile_options(${_target} PRIVATE
			$<$<OR:$<C_COMPILER_ID:GNU>,$<C_COMPILER_ID:Clang>,$<C_COMPILER_ID:AppleClang>,$<CXX_COMPILER_ID:GNU>,$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:AppleClang>>:-w>
		)
	endforeach()
endfunction()

function(GadgetCore_CompileShaders TARGET_NAME)
	set(options "")
	set(oneValueArgs SRC_DIR OUT_DIR)
	set(multiValueArgs FLAGS)
	cmake_parse_arguments(PARSE_ARGV 1 ARG "${options}" "${oneValueArgs}" "${multiValueArgs}")

	if(NOT ARG_SRC_DIR OR NOT ARG_OUT_DIR)
		message(FATAL_ERROR "GadgetCore_CompileShaders requires both SRC_DIR and OUT_DIR to be specified.")
	endif()

	find_package(Vulkan QUIET)
	if(NOT Vulkan_GLSLC_EXECUTABLE)
		message(WARNING "glslc compiler not found! Check your Vulkan SDK installation if you require SPIR-V compilation.") # Not a fatal error since we support many platforms/use-cases that won't need this
		return()
	endif()

	file(GLOB_RECURSE SHADERS CONFIGURE_DEPENDS "${ARG_SRC_DIR}/*.glsl")
	if(NOT SHADERS)
		message(WARNING "No .glsl files found in ${ARG_SRC_DIR}")
		return()
	endif()

	file(MAKE_DIRECTORY ${ARG_OUT_DIR})
	set(SPV_OUTPUTS "")

	foreach(SHADER IN LISTS SHADERS)
		file(RELATIVE_PATH REL_PATH "${ARG_SRC_DIR}" "${SHADER}")

		get_filename_component(REL_DIR "${REL_PATH}" DIRECTORY)
        get_filename_component(SHADER_NAME "${REL_PATH}" NAME_WLE)

		set(TARGET_OUT_DIR "${ARG_OUT_DIR}/${REL_DIR}")
        file(MAKE_DIRECTORY "${TARGET_OUT_DIR}")

		set(SPV_FILE "${TARGET_OUT_DIR}/${SHADER_NAME}.spv")
		
		add_custom_command(
			OUTPUT ${SPV_FILE}
			COMMAND ${Vulkan_GLSLC_EXECUTABLE} ${ARG_FLAGS} ${SHADER} -o ${SPV_FILE}
			DEPENDS ${SHADER}
			COMMENT "Compiling ${REL_PATH}..."
		)
		
		list(APPEND SPV_OUTPUTS ${SPV_FILE})
	endforeach()

	set(SHADER_TARGET "${TARGET_NAME}_Shaders")
	add_custom_target(${SHADER_TARGET} DEPENDS ${SPV_OUTPUTS})
	add_dependencies(${TARGET_NAME} ${SHADER_TARGET})
endfunction()
