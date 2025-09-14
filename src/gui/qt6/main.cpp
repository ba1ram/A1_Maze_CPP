#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>
#include <QtWidgets/QComboBox>
#include <QtGui/QPainter>

class GridWidget : public QWidget {
public:
    GridWidget(int rows, int cols, QWidget* parent = nullptr)
        : QWidget(parent), m_rows(rows), m_cols(cols) {
        setFixedSize(500, 500); // фиксируем размер сетки
    }

protected:
    void paintEvent(QPaintEvent* event) override {
        Q_UNUSED(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        QPen pen(Qt::black);
        pen.setWidth(2);
        painter.setPen(pen);

        int w = width();
        int h = height();

        for (int i = 1; i < m_rows; ++i)
            painter.drawLine(0, i*h/m_rows, w, i*h/m_rows);

        for (int j = 1; j < m_cols; ++j)
            painter.drawLine(j*w/m_cols, 0, j*w/m_cols, h);
    }

private:
    int m_rows;
    int m_cols;
};

int main(int argc, char** argv){
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Maze");
    window.resize(730, 520);
    window.setFixedSize(730, 520);
    window.setStyleSheet("background-color: #3c3c3c; color: white;");

    int padding = 10; // отступ сверху и слева

    // Сетка
    GridWidget* rectangle = new GridWidget(10, 10, &window);
    rectangle->move(padding, padding); // позиция от верхнего и левого края
    rectangle->setStyleSheet("background-color: #d7d7d7; border: 2px solid black;");
    rectangle->show();

    // Выпадающий список
    QComboBox* comboBox = new QComboBox(&window);
    comboBox->addItems({"Лабиринт", "Пещера"});
    comboBox->setGeometry(rectangle->x() + rectangle->width() + 10, padding, 200, 50); // справа от сетки
    comboBox->setStyleSheet(
        "QComboBox {"
        "   color: white;"
        "   font-size: 20px;"
        "   text-align: center;"    /* текст по центру */
        "}"
        "QComboBox QAbstractItemView {"
        "   selection-background-color: #a0a0a0;"
        "}"
    );
    comboBox->show();

    window.show();
    return app.exec();
}
