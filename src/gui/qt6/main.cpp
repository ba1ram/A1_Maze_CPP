#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QPushButton>
#include <QtGui/QPainter>
#include <QtWidgets/QFileDialog>
#include <vector>
#include <iostream>
#include "../../backend/A1_Maze.h"

class Cell {
public:
    Cell(int row, int col)
        : m_row(row), m_col(col), top(false), bottom(false), left(false), right(false) {}

    int row() const { return m_row; }
    int col() const { return m_col; }

    bool hasTop() const { return top; }
    bool hasBottom() const { return bottom; }
    bool hasLeft() const { return left; }
    bool hasRight() const { return right; }

    void setTop(bool value) { top = value; }
    void setBottom(bool value) { bottom = value; }
    void setLeft(bool value) { left = value; }
    void setRight(bool value) { right = value; }

private:
    int m_row;
    int m_col;
    bool top;
    bool bottom;
    bool left;
    bool right;
};


class GridWidget : public QWidget {
public:
    GridWidget(int rows, int cols, QWidget* parent = nullptr)
        : QWidget(parent), m_rows(rows), m_cols(cols) {
        setFixedSize(500, 500);

        // Создаем ячейки
        for (int i = 0; i < m_rows; ++i) {
            std::vector<Cell> rowCells;
            for (int j = 0; j < m_cols; ++j) {
                rowCells.emplace_back(i, j);
            }
            m_cells.push_back(rowCells);
        }
    }

    Cell& getCell(int row, int col) {
        return m_cells[row][col];
    }

    void setRowsCols(int rows, int cols) {
        m_rows = rows;
        m_cols = cols;

        m_cells.clear();
        for (int i = 0; i < m_rows; ++i) {
            std::vector<Cell> rowCells;
            for (int j = 0; j < m_cols; ++j) {
                rowCells.emplace_back(i, j);
            }
            m_cells.push_back(rowCells);
        }
    }
protected:
    void paintEvent(QPaintEvent* event) override {
        Q_UNUSED(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        int cellWidth = (m_cols > 0) ? width() / m_cols : width();
        int cellHeight = (m_rows > 0) ? height() / m_rows : height();

        QPen pen(Qt::black);
        pen.setWidth(2);
        painter.setPen(pen);

        for (int i = 0; i < m_rows; ++i) {
            for (int j = 0; j < m_cols; ++j) {
                int x = j * cellWidth;
                int y = i * cellHeight;
                Cell& cell = m_cells[i][j];

                // Рисуем только те стены, которые есть
                if (cell.hasTop()) painter.drawLine(x, y, x + cellWidth, y);
                if (cell.hasBottom()) painter.drawLine(x, y + cellHeight, x + cellWidth, y + cellHeight);
                if (cell.hasLeft()) painter.drawLine(x, y, x, y + cellHeight);
                if (cell.hasRight()) painter.drawLine(x + cellWidth, y, x + cellWidth, y + cellHeight);
            }
        }
    }

private:
    int m_rows;
    int m_cols;
    std::vector<std::vector<Cell>> m_cells;
};

int main(int argc, char** argv){
    QApplication app(argc, argv);

    Maze maze;

    QWidget window;
    window.setWindowTitle("Maze");
    window.resize(730, 520);
    window.setFixedSize(730, 520);
    window.setStyleSheet("background-color: #3c3c3c; color: white;");

    int padding = 10; // отступ сверху и слева

    // Сетка
    GridWidget* grid  = new GridWidget(maze.cols(), maze.rows(), &window);
    grid->move(padding, padding); // позиция от верхнего и левого края
    grid->setStyleSheet("background-color: #d7d7d7; border: 2px solid black;");


    // Выпадающий список
    QComboBox* comboBox = new QComboBox(&window);
    comboBox->addItems({"Labyrinth"});
    comboBox->setGeometry(grid->x() + grid->width() + 10, padding, 200, 50); // справа от сетки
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



    QPushButton* resetBtn = new QPushButton(&window);
    resetBtn->setText("Reset");
    resetBtn->setGeometry(grid->x() + grid->width() + 10, grid->y() + grid->height() - 50, 200, 50);
    resetBtn->setStyleSheet(
        "font-size: 20px;"   // размер текста
        //"font-weight: bold;" // жирный (по желанию)
    );
    resetBtn->show();


    QPushButton* fromFileBtn = new QPushButton(&window);
    fromFileBtn->setText("Import");
    fromFileBtn->setGeometry(grid->x() + grid->width() + 10, resetBtn->y() - resetBtn->height() - 5, 200, 50);
    fromFileBtn->setStyleSheet(
        "font-size: 20px;"   // размер текста
        //"font-weight: bold;" // жирный (по желанию)
    );
    QObject::connect(fromFileBtn, &QPushButton::clicked, [&]() {
        QString fileName = QFileDialog::getOpenFileName(
            &window,
            "Load from file",
            "",
            "All files (*.*);;Labyrinth (*.mz);;Text files (*.txt)"
        );

        if (!fileName.isEmpty()) {
            std::cout << "Выбран файл: " << fileName.toStdString() << std::endl;
            maze.load_from_file(fileName.toStdString());
            grid->setRowsCols(maze.rows(), maze.cols());

            for(int i = 0; i < maze.rows(); i++){
                for(int j = 0; j < maze.cols(); j++){
                    grid->getCell(i, j).setRight(maze.get_call(i, j).right);
                    grid->getCell(i, j).setBottom(maze.get_call(i, j).bottom);
                    grid->update(); 
                }
            }

            // TODO: здесь можно написать загрузку лабиринта из файла
        }
    });

    fromFileBtn->show();



    window.show();
    return app.exec();
}
