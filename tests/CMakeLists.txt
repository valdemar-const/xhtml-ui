cmake_minimum_required(VERSION 3.30)

# Тесты для xhtml-ui библиотеки
# Этот файл включается только если BUILD_TESTING=ON

# Пример теста - smoke test для API
add_executable(example_test example_test.cpp)

# Подключаем библиотеку xhtml-ui
target_link_libraries(example_test PRIVATE xhtml-ui)

# Добавляем include путь для тестов (на случай, если библиотека ещё не настроена)
target_link_libraries(example_test PRIVATE
    xhtml-ui
)

# Регистрируем тест для CTest
add_test(NAME example_test COMMAND example_test)