# Покрытие автоматическими тестами

Покрытие измерено 13 декабря 2026 года средствами LLVM для исходного кода
основных классов. Код тестов, GoogleTest и сторонние зависимости из отчёта исключены.

## Результат

| Показатель | Покрытие |
|---|---:|
| Участки кода (regions) | 93,59% |
| Функции | 98,61% |
| Строки | 93,59% |
| Ветвления | 83,82% |

Все 62 автоматических теста успешно пройдены.

## Повторное измерение на macOS

Сначала нужно создать отдельную сборку с включённым покрытием:

```bash
cmake -S . -B build-coverage -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON
cmake --build build-coverage --parallel
```

Затем запустить тесты и сформировать отчёт:

```bash
LLVM_PROFILE_FILE=build-coverage/coverage.profraw ./build-coverage/tests/glukhar_tests
xcrun llvm-profdata merge -sparse build-coverage/coverage.profraw -o build-coverage/coverage.profdata
xcrun llvm-cov report ./build-coverage/tests/glukhar_tests -instr-profile=build-coverage/coverage.profdata -ignore-filename-regex='(_deps|tests)'
```

Папка `build-coverage` и создаваемые файлы покрытия не добавляются в Git.
