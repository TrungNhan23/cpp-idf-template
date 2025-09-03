file(GLOB SRC_FILES *.cpp)

idf_component_register(
  SRCS ${SRC_FILES}
  INCLUDE_DIRS "include"     
  REQUIRES  freertos esp_timer
)
target_compile_features(${COMPONENT_LIB} PUBLIC cxx_std_17)