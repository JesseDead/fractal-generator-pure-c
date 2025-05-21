# Fractal Generator in Pure C

Генератор фракталов (множество Жюлиа) на чистом C.

## Особенности
- Генерация PPM изображений
- Настройка качества рендеринга
- Автоматическая конвертация в JPEG

## Требования
- Компилятор C (gcc/clang)
- Библиотека libvips (для конвертации изображений)

## Установка
```bash
git clone https://github.com/jessedead/fractal-generator-pure-c.git
cd fractal-generator-pure-c
gcc main.c -o fractal -lm