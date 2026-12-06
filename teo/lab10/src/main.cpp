#include <QApplication>
#include "view/MainWindow.hpp"
int main(int argc,char** argv) {
    QApplication app(argc,argv);
    QApplication::setApplicationName("FoodConnect");
    food::MainWindow ventana;
    ventana.show();
    return app.exec();
}
