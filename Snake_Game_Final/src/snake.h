#ifndef SNAKE_H               // Защита от повторного включения
#define SNAKE_H

#include <QWidget>            // Базовый класс для всех окон
#include <QList>              // Список координат
#include <QPoint>             // Точка (x, y)
#include <QPixmap>            // Картинки
#include <QTimer>             // Таймер игрового цикла

// Класс для матрицы 2x2 (аффинные преобразования)
class Matrix2x2
{
public:
    double m[2][2];           // Элементы матрицы

    // Конструктор по умолчанию — единичная матрица
    Matrix2x2() {
        m[0][0] = 1; m[0][1] = 0;
        m[1][0] = 0; m[1][1] = 1;
    }

    // Конструктор с заданием всех элементов
    Matrix2x2(double a00, double a01, double a10, double a11) {
        m[0][0] = a00; m[0][1] = a01;
        m[1][0] = a10; m[1][1] = a11;
    }

    // Умножение матрицы на вектор (x, y) – результат в (nx, ny)
    void apply(double x, double y, double &nx, double &ny) const {
        nx = m[0][0] * x + m[0][1] * y;
        ny = m[1][0] * x + m[1][1] * y;
    }

    // Умножение матриц (this * other)
    Matrix2x2 operator*(const Matrix2x2 &other) const {
        return Matrix2x2(
            m[0][0]*other.m[0][0] + m[0][1]*other.m[1][0],
            m[0][0]*other.m[0][1] + m[0][1]*other.m[1][1],
            m[1][0]*other.m[0][0] + m[1][1]*other.m[1][0],
            m[1][0]*other.m[0][1] + m[1][1]*other.m[1][1]
        );
    }
};

// Главный класс игры, наследник QWidget
class Snake : public QWidget
{
    Q_OBJECT                    // Макрос для работы сигналов/слотов

public:
    explicit Snake(QWidget *parent = nullptr);
    ~Snake();

protected:
    void keyPressEvent(QKeyEvent *event) override;   // Обработка клавиш
    void paintEvent(QPaintEvent *event) override;    // Рисование

private slots:
    void gameTick();           // Слот, вызываемый по таймеру

private:
    void loadImages();         // Загрузка картинок
    void initGame();           // Инициализация игры
    void locateApple();        // Размещение яблока
    void move();               // Движение змейки (с матрицами)
    bool checkCollision();     // Проверка столкновений

    // Параметры игрового поля
    static const int DOT_SIZE = 10;     // Размер клетки в пикселях
    static const int MAX_DOTS = 1000;   // Максимальная длина змейки

    QList<QPoint> dots;        // Координаты сегментов змеи (хвост → голова)
    QPoint apple;              // Координаты яблока

    QPixmap dotPixmap;         // Картинка тела
    QPixmap headPixmap;        // Картинка головы
    QPixmap applePixmap;       // Картинка яблока

    bool inGame;               // Игра активна?

    int fieldWidth;            // Ширина поля в клетках
    int fieldHeight;           // Высота поля в клетках

    QTimer *timer;             // Таймер игрового цикла

    // НОВЫЕ ПОЛЯ ДЛЯ ДВИЖЕНИЯ ПОД УГЛОМ
    double directionAngle;     // Текущий угол направления (в градусах)
    Matrix2x2 directionMatrix; // Матрица поворота (из угла)
    double dx, dy;             // Вектор направления (единичный)
};

#endif // SNAKE_H