idf_component_register(
  SRCS "main.cpp"
  INCLUDE_DIRS "."
  REQUIRES freertos esp_system
  PRIV_REQUIRES lib
)
# Dùng C++17 (có thể đổi 14/20 tuỳ thích)
target_compile_features(${COMPONENT_TARGET} PUBLIC cxx_std_17)
