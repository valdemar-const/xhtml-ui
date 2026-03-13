add_subdirectory(${PROJECT_SOURCE_DIR}/projects/lib/xhtml-ui)

# Включаем CTest и включаем тесты, если они запрошены
include(CTest)
if(BUILD_TESTING)
  enable_testing()
  add_subdirectory(${PROJECT_SOURCE_DIR}/tests)
endif()