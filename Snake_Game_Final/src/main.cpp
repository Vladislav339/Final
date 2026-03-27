#include <QApplication>
#include "snake.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    Snake game;
    game.setWindowTitle("Snake Game (any angle)");
    game.show();
    return app.exec();
}