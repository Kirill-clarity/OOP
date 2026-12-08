# Лабораторна робота 1 — варіант 3

Предметна область: склад автозапчастин.

## Збірка
```bash
cmake -S . -B build
cmake --build build
```

Запуск:
- Windows: `build/Debug/auto_parts.exe` або `build/auto_parts.exe` залежно від генератора.
- Linux/macOS: `./build/auto_parts`

Клас `Part` містить назву, артикул, ціну та кількість деталі. Метод `totalValue()` обчислює загальну вартість деталей на складі.
