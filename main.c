#include <stdio.h>
#include <complex.h>
#include <stdlib.h>

/**
 * Генерирует фрактал и записывает его в PPM файл
 * @param image_size - размеры изображения [ширина, высота]
 * @param quality_factor - множитель качества (увеличивает разрешение)
 * @param output_file - указатель на файл для записи
 * @param scale_factor - масштабный коэффициент
 */
void generate_fractal(int image_size[2], int quality_factor, FILE* output_file, float scale_factor) {
    double complex z;  // Комплексная переменная для вычислений
    
    // Проходим по всем пикселям изображения
    for (int y_coord = 300*quality_factor; y_coord >= -300*quality_factor; y_coord--) {
        for (int x_coord = -300*quality_factor; x_coord <= 300*quality_factor; x_coord++) {
            // Инициализируем комплексное число для текущего пикселя
            z = (x_coord + y_coord*I)/(200.00*quality_factor*scale_factor);
            
            // Вычисляем итерации для фрактала Жюлиа
            for (int iteration = 0; iteration <= 20*quality_factor; iteration++) {
                z = z*z + (0.34 + (0.05*I));  // Константа для множества Жюлиа
            }
            
            // Определяем цвет пикселя на основе модуля комплексного числа
            int color_value = 1 + (int)(cabs(z)*10*quality_factor) % 255;
            
            // Записываем цвет в файл в формате PPM (RGB)
            if (color_value <= 85)
                fprintf(output_file, "%d 255 255 ", color_value);
            else if (color_value <= 170)
                fprintf(output_file, "%d %d %d ", color_value/4, color_value/4, color_value/4);
            else
                fprintf(output_file, "255 255 %d ", color_value);
        }
    }
}

int main(void) {
    // Основные параметры изображения
    int image_size[2] = {600, 600};  // Ширина и высота
    int quality_factor = 4;           // Множитель качества
    float scale_factor = 1.0;         // Масштаб
    
    // Открываем файл для записи фрактала
    FILE* output_file = fopen("Julia_set/fractal.ppm", "a");
    
    // Записываем заголовок PPM файла
    fprintf(output_file, "P3 %d %d 255\n",
            image_size[0]*quality_factor+1,
            image_size[1]*quality_factor+1);
    
    // Генерируем и записываем фрактал
    generate_fractal(image_size, quality_factor, output_file, scale_factor);
    
    // Закрываем файл
    fclose(output_file);
    
    // Конвертируем PPM в JPEG с помощью vips
    system("vips jpegsave 'Julia_set/fractal.ppm' "
           "'Julia_set/fractal0.jpg'");
    
    // Удаляем временный PPM файл
    system("rm 'Julia_set/fractal.ppm'");
    
    // Открываем полученное изображение
    system("open 'Julia_set/fractal0.jpg'");
    
    return 0;
}
