# Metadata/packaging only. The actual game must already be cross-linked for libnx.
# Desktop configurations never include this module.
if(NOT CMAKE_SYSTEM_PROCESSOR MATCHES "^(aarch64|arm64|ARM64)$")
  message(FATAL_ERROR "NRO requires the real devkitA64/libnx Switch toolchain; a desktop ELF cannot become a Switch game. Configure the Switch port/toolchain first.")
endif()
find_program(TJ_NACPTOOL NAMES nacptool HINTS "$ENV{DEVKITPRO}/tools/bin" REQUIRED)
find_program(TJ_ELF2NRO NAMES elf2nro HINTS "$ENV{DEVKITPRO}/tools/bin" REQUIRED)
set(TJ_NRO_TITLE "Tube Jumpers: Expanded")
set(TJ_NRO_VERSION "1.0.0")
# No unverified publisher is invented. Owner may supply their publisher separately.
set(TJ_NRO_AUTHOR "")
set(TJ_NRO_ICON "${PROJECT_SOURCE_DIR}/platform/switch/icon.jpg")
set(TJ_NRO_NACP "${CMAKE_CURRENT_BINARY_DIR}/TubeJumpers.nacp")
set(TJ_NRO_ROMFS "${CMAKE_CURRENT_BINARY_DIR}/switch-romfs")
add_custom_command(OUTPUT "${TJ_NRO_NACP}"
  COMMAND "${TJ_NACPTOOL}" --create "${TJ_NRO_TITLE}" "${TJ_NRO_AUTHOR}" "${TJ_NRO_VERSION}" "${TJ_NRO_NACP}"
  DEPENDS "${PROJECT_SOURCE_DIR}/platform/switch/metadata.json" "${CMAKE_CURRENT_LIST_FILE}"
  VERBATIM)
add_custom_target(tubejumpers_nro
  COMMAND "${CMAKE_COMMAND}" -E remove_directory "${TJ_NRO_ROMFS}"
  COMMAND "${CMAKE_COMMAND}" -E make_directory "${TJ_NRO_ROMFS}"
  COMMAND "${CMAKE_COMMAND}" -E copy_directory "${PROJECT_SOURCE_DIR}/assets" "${TJ_NRO_ROMFS}/assets"
  COMMAND "${CMAKE_COMMAND}" -E copy_directory "${PROJECT_SOURCE_DIR}/data" "${TJ_NRO_ROMFS}/data"
  COMMAND "${CMAKE_COMMAND}" -E copy_directory "${PROJECT_SOURCE_DIR}/licenses" "${TJ_NRO_ROMFS}/licenses"
  COMMAND "${TJ_ELF2NRO}" "$<TARGET_FILE:tubejumpers>" "${CMAKE_CURRENT_BINARY_DIR}/TubeJumpers.nro"
          "--icon=${TJ_NRO_ICON}" "--nacp=${TJ_NRO_NACP}" "--romfsdir=${TJ_NRO_ROMFS}"
  DEPENDS tubejumpers "${TJ_NRO_NACP}" "${TJ_NRO_ICON}" "${PROJECT_SOURCE_DIR}/assets/branding/Tube_Jumpers_Expanded_LOGO.png"
  BYPRODUCTS "${CMAKE_CURRENT_BINARY_DIR}/TubeJumpers.nro"
  VERBATIM)
