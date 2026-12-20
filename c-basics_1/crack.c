#include <stdio.h>

int main() {
    double x, y;        // координаты точки (числа с плавающей точкой)
    int scanned;        // для проверки успешности scanf
    
    // Пытаемся прочитать два числа с плавающей точкой
    // %lf - для чтения double
    scanned = scanf("%lf %lf", &x, &y);
    
    // Проверяем, что прочитали ровно два числа
    if (scanned != 2) {
        printf("n/a");
        return 0;
    }
    
    // Вычисляем квадрат расстояния от центра (0,0)
    // Не нужно вычислять корень, сравниваем сразу с квадратом радиуса
    double distance_squared = x * x + y * y;
    
    // Радиус в квадрате = 25
    // Проверяем, строго ли внутри круга
    if (distance_squared < 25.0) {
        printf("GOTCHA");
    } else {
        printf("MISS");
    }
    
    return 0;
}
