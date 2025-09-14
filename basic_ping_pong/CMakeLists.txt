include(ExternalProject)

ExternalProject_Add(
  basic_ping_pong_linux
  SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR}/linux
  BINARY_DIR ${CMAKE_BINARY_DIR}/basic_ping_pong/linux
  CMAKE_ARGS ${CL_ARGS}
  INSTALL_COMMAND ""
)
ExternalProject_Add(
  basic_ping_pong_windows
  SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR}/windows
  BINARY_DIR ${CMAKE_BINARY_DIR}/basic_ping_pong/windows
  CMAKE_ARGS --toolchain ${WINDOWS_TOOLCHAIN_PATH} ${CL_ARGS}
  INSTALL_COMMAND ""
)