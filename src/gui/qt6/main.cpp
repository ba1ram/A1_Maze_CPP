#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

int main(int argc, char** argv){
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Maze");
    window.resize(700, 500);
    window.setFixedSize(700, 500);
    window.setWindowFlags(window.windowFlags() & ~Qt::WindowMaximizeButtonHint);

    window.setStyleSheet(
        "background-color: #121212;"  
        "color: white;"              
    );


    QWidget* rectangle = new QWidget(&window);
    rectangle->setGeometry(0, 0, 500, window.height()); 
    rectangle->setStyleSheet(
        "background-color: #ffffffff;"  
        "border: 2px solid black;" 
    );
    rectangle->show();

    window.show();

    return app.exec();
}
