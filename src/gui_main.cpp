#include <QApplication>
#include "BattleMainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    BattleSim::BattleMainWindow window;
    window.show();
    return app.exec();
}
