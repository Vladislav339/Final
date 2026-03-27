#include "snake.h"
#include <QPainter>
#include <QKeyEvent>
#include <QTimer>
#include <QDebug>
#include <cmath>               // Для cos, sin, fmod, round
#include <stdlib.h>
#include <time.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif


// ---------- Конструктор ----------
Snake::Snake(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(400, 400);             // Размер окна 400x400 пикселей
    setFocusPolicy(Qt::StrongFocus);    // Чтобы клавиши видели команды
    srand(time(nullptr));               // Случайные числа

    loadImages();                       // Загружаем картинки

    timer = new QTimer(this);           // Создаём таймер
    connect(timer, &QTimer::timeout, this, &Snake::gameTick);

    initGame();                         // Запускаем игру
}

Snake::~Snake()
{
    // Таймер удалится автоматически (дочерний объект)
}

// ---------- Загрузка изображений (без изменений) ----------
void Snake::loadImages()
{
    if (!dotPixmap.load("resources/dot.png"))
        qDebug() << "Ошибка: не удалось загрузить resources/dot.png";
    if (!headPixmap.load("resources/head.png"))
        qDebug() << "Ошибка: не удалось загрузить resources/head.png";
    if (!applePixmap.load("resources/apple.png"))
        qDebug() << "Ошибка: не удалось загрузить resources/apple.png";
}

// ---------- Инициализация игры (модифицирована) ----------
void Snake::initGame()
{
    fieldWidth = width() / DOT_SIZE;    // 400/10 = 40 клеток
    fieldHeight = height() / DOT_SIZE;

    dots.clear();

    // Начальное положение змейки: 3 клетки, вытянутые по горизонтали вправо
    int startX = fieldWidth / 2;        // 20
    int startY = fieldHeight / 2;       // 20
    dots.append(QPoint(startX - 2, startY));
    dots.append(QPoint(startX - 1, startY));
    dots.append(QPoint(startX, startY));

    // НАЧАЛЬНОЕ НАПРАВЛЕНИЕ: вправо (угол 0°)
    directionAngle = 0.0;
    // Матрица поворота для угла 0° — единичная
    directionMatrix = Matrix2x2();       // уже единичная по умолчанию
    // Вектор направления: вправо (1, 0)
    dx = 1.0;
    dy = 0.0;

    locateApple();                      // Первое яблоко
    inGame = true;
    timer->start(150);                  // Скорость игры (мс/шаг)
}

// ---------- Размещение яблока (без изменений) ----------
void Snake::locateApple()
{
    int x, y;
    bool found = false;
    while (!found) {
        x = rand() % fieldWidth;
        y = rand() % fieldHeight;
        found = true;
        for (const QPoint &dot : dots) {
            if (dot.x() == x && dot.y() == y) {
                found = false;
                break;
            }
        }
    }
    apple.setX(x);
    apple.setY(y);
}

// ---------- Движение змейки (с матрицами) ----------
void Snake::move()
{
    // Получаем текущую позицию головы (последний элемент)
    QPoint head = dots.last();

    // Вычисляем новую позицию головы:
    // head_new = head + (dx, dy)  (вектор направления)
    // Поскольку dx, dy уже единичные, а шаг = 1 клетка
    double newX_double = head.x() + dx;
    double newY_double = head.y() + dy;

    // Округляем до ближайшего целого (т.к. клетки дискретны)
    int newX = static_cast<int>(std::round(newX_double));
    int newY = static_cast<int>(std::round(newY_double));

    QPoint newHead(newX, newY);

    // Добавляем новую голову
    dots.append(newHead);

    // Проверка, съедено ли яблоко
    if (newHead == apple) {
        locateApple();          // Создаём новое яблоко, хвост не удаляем → змея растёт
    } else {
        dots.removeFirst();     // Не съедено — удаляем хвост, длина не меняется
    }
}

// ---------- Проверка столкновений ----------
bool Snake::checkCollision()
{
    QPoint head = dots.last();

    // Столкновение со стеной
    if (head.x() < 0 || head.x() >= fieldWidth ||
        head.y() < 0 || head.y() >= fieldHeight) {
        return true;
    }

    // Столкновение с телом (кроме самой головы)
    for (int i = 0; i < dots.size() - 1; ++i) {
        if (dots[i] == head) {
            return true;
        }
    }

    return false;
}

// ---------- Слот таймера ----------
void Snake::gameTick()
{
    if (!inGame) return;

    move();                     // Двигаем змейку
    if (checkCollision()) {     // Проверяем столкновения
        inGame = false;
        timer->stop();
        update();               // Перерисовываем (покажем Game Over)
    } else {
        update();               // Перерисовываем поле
    }
}

// ---------- Обработка нажатий клавиш (изменение направления через матрицу поворота) ----------
void Snake::keyPressEvent(QKeyEvent *event)
{
    int key = event->key();

    // Угол поворота за одно нажатие (в градусах). Можно настроить.
    const double turnAngle = 45.0;   // поворот на 45°

    // В зависимости от нажатой клавиши меняем угол
    if (key == Qt::Key_Left) {
        directionAngle -= turnAngle;
    } else if (key == Qt::Key_Right) {
        directionAngle += turnAngle;
    } else if (key == Qt::Key_Up) {
        // Можно реализовать ускорение или особые действия, но по условию оставляем повороты.
        return;
    } else if (key == Qt::Key_Down) {
        return;
    } else {
        return; // другие клавиши игнорируем
    }

    // Нормализуем угол (0…360)
    directionAngle = fmod(directionAngle, 360.0);
    if (directionAngle < 0) directionAngle += 360.0;

    // Строим матрицу поворота на текущий угол (радианы)
    double rad = directionAngle * M_PI / 180.0;
    double cosA = std::cos(rad);
    double sinA = std::sin(rad);
    Matrix2x2 rot(cosA, -sinA, sinA, cosA);

    // Исходный единичный вектор направления (вправо) – (1, 0)
    // Применяем матрицу поворота, чтобы получить новый вектор направления
    double newDx, newDy;
    rot.apply(1.0, 0.0, newDx, newDy);

    // Обновляем вектор направления (dx, dy) – он уже единичный
    dx = newDx;
    dy = newDy;
}

// ---------- Рисование (без изменений, только Game Over и картинки) ----------
void Snake::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);

    if (!inGame) {
        QFont font("Arial", 20, QFont::Bold);
        painter.setFont(font);
        painter.setPen(Qt::red);
        painter.drawText(rect(), Qt::AlignCenter, "Game Over");
        return;
    }

    // Яблоко
    painter.drawPixmap(apple.x() * DOT_SIZE, apple.y() * DOT_SIZE, applePixmap);

    // Змея
    for (int i = 0; i < dots.size(); ++i) {
        int x = dots[i].x() * DOT_SIZE;
        int y = dots[i].y() * DOT_SIZE;
        if (i == dots.size() - 1) {
            painter.drawPixmap(x, y, headPixmap);
        } else {
            painter.drawPixmap(x, y, dotPixmap);
        }
    }
}