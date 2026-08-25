#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QPushButton>
#include <QtGui/QPainter>
#include <QtWidgets/QFileDialog>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QInputDialog>
#include <QtCore/QTimer>
#include <vector>
#include <iostream>
#include "../../backend/A1_Maze.h"
#include "QtWidgets/QMessageBox"

class CaveWidget : public QFrame {
public:
    CaveWidget(int rows, int cols, QWidget* parent = nullptr)
        : QFrame(parent), m_rows(rows), m_cols(cols) 
    {
        setFixedSize(500, 500);
        move(10, 10);
        
        // Инициализируем пещеру (все клетки "мертвые")
        m_cave.resize(rows, std::vector<bool>(cols, false));
        
        setFrameShape(QFrame::Panel);
        setFrameShadow(QFrame::Sunken);
        setLineWidth(3);
        if(m_rows == 0 || m_cols == 0)
            setStyleSheet("background-color: #4f4f4f;");
        else 
            setStyleSheet("background-color: #d7d7d7;");
        show();
    }

    void setCaveData(const std::vector<std::vector<bool>>& cave) {
        m_cave = cave;
        m_rows = cave.size();
        m_cols = cave.empty() ? 0 : cave[0].size();
        update();
    }

    void setRowsCols(int rows, int cols) {
        m_rows = rows;
        m_cols = cols;
        m_cave.resize(rows, std::vector<bool>(cols, false));
        update();
    }

    void set_cell(int row, int col, bool state){
        m_cave[row][col] = state;
    }

protected:
    void paintEvent(QPaintEvent* event) override {
        Q_UNUSED(event);
        if (m_rows == 0 || m_cols == 0) return;

        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        int cellWidth = width() / m_cols;
        int cellHeight = height() / m_rows;

        // Рисуем сетку и закрашиваем "живые" клетки
        for (int i = 0; i < m_rows; ++i) {
            for (int j = 0; j < m_cols; ++j) {
                int x = j * cellWidth;
                int y = i * cellHeight;

                if (m_cave[i][j]) {
                    // Живая клетка - закрашиваем
                    painter.fillRect(x, y, cellWidth, cellHeight, Qt::black);
                }

                // Рисуем сетку
                painter.setPen(QPen(Qt::gray, 1));
                painter.drawRect(x, y, cellWidth, cellHeight);
            }
        }
    }

private:
    int m_rows = 0;
    int m_cols = 0;
    std::vector<std::vector<bool>> m_cave;
};




class MazeSizeDialog : public QDialog {
public:
    MazeSizeDialog(QWidget *parent = nullptr) : QDialog(parent) {
        setWindowTitle("Maze size");

        QVBoxLayout *layout = new QVBoxLayout(this);

        QHBoxLayout *rowsLayout = new QHBoxLayout();
        rowsLayout->addWidget(new QLabel("Rows count:"));
        rowsSpin = new QSpinBox();
        rowsSpin->setRange(1, 1000);
        rowsSpin->setValue(20);
        rowsLayout->addWidget(rowsSpin);
        layout->addLayout(rowsLayout);

        QHBoxLayout *colsLayout = new QHBoxLayout();
        colsLayout->addWidget(new QLabel("Columns count:"));
        colsSpin = new QSpinBox();
        colsSpin->setRange(1, 1000);
        colsSpin->setValue(20);
        colsLayout->addWidget(colsSpin);
        layout->addLayout(colsLayout);

        QHBoxLayout *buttonsLayout = new QHBoxLayout();
        QPushButton *okBtn = new QPushButton("OK");
        QPushButton *cancelBtn = new QPushButton("Cancel");
        buttonsLayout->addWidget(okBtn);
        buttonsLayout->addWidget(cancelBtn);
        layout->addLayout(buttonsLayout);

        connect(okBtn, &QPushButton::clicked, this, &QDialog::accept);
        connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    }

    int rows() const { return rowsSpin->value(); }
    int cols() const { return colsSpin->value(); }

private:
    QSpinBox *rowsSpin;
    QSpinBox *colsSpin;
};

class CaveSizeDialog : public QDialog {
public:
    CaveSizeDialog(QWidget *parent = nullptr) : QDialog(parent) {
        setWindowTitle("Cave size");

        QVBoxLayout *layout = new QVBoxLayout(this);

        QHBoxLayout *rowsLayout = new QHBoxLayout();
        rowsLayout->addWidget(new QLabel("Rows count:"));
        rowsSpin = new QSpinBox();
        rowsSpin->setRange(1, 1000);
        rowsSpin->setValue(20);
        rowsLayout->addWidget(rowsSpin);
        layout->addLayout(rowsLayout);

        QHBoxLayout *colsLayout = new QHBoxLayout();
        colsLayout->addWidget(new QLabel("Columns count:"));
        colsSpin = new QSpinBox();
        colsSpin->setRange(1, 1000);
        colsSpin->setValue(20);
        colsLayout->addWidget(colsSpin);
        layout->addLayout(colsLayout);

        QHBoxLayout *chanceLayout = new QHBoxLayout();
        chanceLayout->addWidget(new QLabel("Chance:"));
        chanceSpin = new QSpinBox();
        chanceSpin->setRange(0, 1000);
        chanceSpin->setValue(45);
        chanceLayout->addWidget(chanceSpin);
        layout->addLayout(chanceLayout);

        QHBoxLayout *buttonsLayout = new QHBoxLayout();
        QPushButton *okBtn = new QPushButton("OK");
        QPushButton *cancelBtn = new QPushButton("Cancel");
        buttonsLayout->addWidget(okBtn);
        buttonsLayout->addWidget(cancelBtn);
        layout->addLayout(buttonsLayout);

        connect(okBtn, &QPushButton::clicked, this, &QDialog::accept);
        connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    }

    int rows() const { return rowsSpin->value(); }
    int cols() const { return colsSpin->value(); }
    int chance() const { return chanceSpin->value(); }

private:
    QSpinBox *rowsSpin;
    QSpinBox *colsSpin;
    QSpinBox *chanceSpin;
};

class CaveBirthAndDeathDialog : public QDialog {
public:
    CaveBirthAndDeathDialog(QWidget *parent = nullptr) : QDialog(parent) {
        setWindowTitle("Birth and death limits");

        QVBoxLayout *layout = new QVBoxLayout(this);

        QHBoxLayout *birthLayout = new QHBoxLayout();
        birthLayout->addWidget(new QLabel("Birth limit:"));
        birthSpin = new QSpinBox();
        birthSpin->setRange(1, 1000);
        birthSpin->setValue(4);
        birthLayout->addWidget(birthSpin);
        layout->addLayout(birthLayout);

        QHBoxLayout *deathLayout = new QHBoxLayout();
        deathLayout->addWidget(new QLabel("Death limit:"));
        deathSpin = new QSpinBox();
        deathSpin->setRange(1, 1000);
        deathSpin->setValue(3);
        deathLayout->addWidget(deathSpin);
        layout->addLayout(deathLayout);

        QHBoxLayout *buttonsLayout = new QHBoxLayout();
        QPushButton *okBtn = new QPushButton("OK");
        QPushButton *cancelBtn = new QPushButton("Cancel");
        buttonsLayout->addWidget(okBtn);
        buttonsLayout->addWidget(cancelBtn);
        layout->addLayout(buttonsLayout);

        connect(okBtn, &QPushButton::clicked, this, &QDialog::accept);
        connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    }

    int birth() const { return birthSpin->value(); }
    int death() const { return deathSpin->value(); }

private:
    QSpinBox *birthSpin;
    QSpinBox *deathSpin;
};

class MazeSolvingDialog : public QDialog {
public:
    MazeSolvingDialog(QWidget *parent = nullptr) : QDialog(parent) {
        setWindowTitle("Solving");

        QVBoxLayout *mainLayout = new QVBoxLayout(this);


        QLabel *startLabel = new QLabel("Start point");
        startLabel->setStyleSheet("font-weight: bold; margin-top: 5px;");
        mainLayout->addWidget(startLabel);

        QHBoxLayout *startRowLayout = new QHBoxLayout();
        startRowLayout->addWidget(new QLabel("Row:"));
        startRowSpin = new QSpinBox();
        startRowSpin->setRange(0, 1000);
        startRowSpin->setValue(0);
        startRowLayout->addWidget(startRowSpin);
        mainLayout->addLayout(startRowLayout);

        QHBoxLayout *startColLayout = new QHBoxLayout();
        startColLayout->addWidget(new QLabel("Column:"));
        startColSpin = new QSpinBox();
        startColSpin->setRange(0, 1000);
        startColSpin->setValue(0);
        startColLayout->addWidget(startColSpin);
        mainLayout->addLayout(startColLayout);


        QLabel *endLabel = new QLabel("End point");
        endLabel->setStyleSheet("font-weight: bold; margin-top: 10px;");
        mainLayout->addWidget(endLabel);

        QHBoxLayout *endRowLayout = new QHBoxLayout();
        endRowLayout->addWidget(new QLabel("Row:"));
        endRowSpin = new QSpinBox();
        endRowSpin->setRange(0, 1000);
        endRowSpin->setValue(1);
        endRowLayout->addWidget(endRowSpin);
        mainLayout->addLayout(endRowLayout);

        QHBoxLayout *endColLayout = new QHBoxLayout();
        endColLayout->addWidget(new QLabel("Column:"));
        endColSpin = new QSpinBox();
        endColSpin->setRange(0, 1000);
        endColSpin->setValue(1);
        endColLayout->addWidget(endColSpin);
        mainLayout->addLayout(endColLayout);


        QHBoxLayout *buttonsLayout = new QHBoxLayout();
        QPushButton *okBtn = new QPushButton("OK");
        QPushButton *cancelBtn = new QPushButton("Cancel");

        buttonsLayout->addWidget(okBtn);
        buttonsLayout->addWidget(cancelBtn);

        mainLayout->addLayout(buttonsLayout);

        connect(okBtn, &QPushButton::clicked, this, &QDialog::accept);
        connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    }

    // Getters
    int startRow() const { return startRowSpin->value(); }
    int startCol() const { return startColSpin->value(); }
    int endRow()   const { return endRowSpin->value(); }
    int endCol()   const { return endColSpin->value(); }

private:
    QSpinBox *startRowSpin;
    QSpinBox *startColSpin;
    QSpinBox *endRowSpin;
    QSpinBox *endColSpin;
};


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


class GridWidget : public QFrame {
public:
    GridWidget(int rows, int cols, QWidget* parent = nullptr)
        : QFrame(parent), m_rows(rows), m_cols(cols) 
    {
        setFixedSize(500, 500);
        createCells();
        move(10, 10);

        // Настройка рамки для эффекта выпуклости
        setFrameShape(QFrame::Panel);   // форма панели
        setFrameShadow(QFrame::Sunken); // эффект выпуклости
        setLineWidth(3);  // толщина рамки
        setMidLineWidth(1); // дополнительная линия посередине
        if(m_rows == 0 || m_cols == 0)
            setStyleSheet("background-color: #4f4f4f;");
        else 
            setStyleSheet("background-color: #d7d7d7;");
        show();
    }

    void createCells() {
        m_cells.clear();
        for (int i = 0; i < m_rows; ++i) {
            std::vector<Cell> rowCells;
            for (int j = 0; j < m_cols; ++j) {
                rowCells.emplace_back(i, j);
            }
            m_cells.push_back(rowCells);
        }
        update();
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

    void setPath(const std::vector<std::pair<int,int>>& path) {
        m_path = path;
        update();
    }
protected:
    void paintEvent(QPaintEvent* event) override {
        Q_UNUSED(event);
        if (m_cells.empty()) return; 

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

                if (cell.hasTop()) painter.drawLine(x, y, x + cellWidth, y);
                if (cell.hasBottom()) painter.drawLine(x, y + cellHeight, x + cellWidth, y + cellHeight);
                if (cell.hasLeft()) painter.drawLine(x, y, x, y + cellHeight);
                if (cell.hasRight()) painter.drawLine(x + cellWidth, y, x + cellWidth, y + cellHeight);
            }
        }
        if (!m_path.empty()) {
            QPen pathPen(Qt::red);
            pathPen.setWidth(2);
            painter.setPen(pathPen);

            for (size_t i = 1; i < m_path.size(); ++i) {
                auto [r1, c1] = m_path[i - 1];
                auto [r2, c2] = m_path[i];

                int x1 = c1 * cellWidth + cellWidth / 2;
                int y1 = r1 * cellHeight + cellHeight / 2;
                int x2 = c2 * cellWidth + cellWidth / 2;
                int y2 = r2 * cellHeight + cellHeight / 2;

                painter.drawLine(x1, y1, x2, y2);
            }
        }
    }

private:
    int m_rows = 0;
    int m_cols = 0;
    std::vector<std::vector<Cell>> m_cells;
    std::vector<std::pair<int,int>> m_path;
};

int main(int argc, char** argv) {
    QApplication app(argc, argv);

    Maze maze;
    Cave cave;

    QWidget window;
    window.setWindowTitle("A1_Maze");
    window.resize(730, 520);
    window.setFixedSize(730, 520);
    window.setStyleSheet("background-color: #3c3c3c; color: white;");

    // ComboBox для выбора режима
    QComboBox* modeCombo = new QComboBox(&window);
    modeCombo->setGeometry(520, 10, 200, 30);
    modeCombo->addItem("Maze");
    modeCombo->addItem("Cave");
    modeCombo->setStyleSheet("font-size: 16px;");

    QStackedWidget* stackedWidget = new QStackedWidget(&window);
    stackedWidget->setGeometry(10, 10, 500, 500);

    GridWidget* grid = new GridWidget(0, 0, &window); 
    CaveWidget* caveWidget = new CaveWidget(0, 0, &window);

    stackedWidget->addWidget(grid);
    stackedWidget->addWidget(caveWidget); 

    QPushButton* resetBtn = new QPushButton("Reset", &window);
    resetBtn->setGeometry(520, 460, 200, 50);
    resetBtn->setStyleSheet("font-size: 20px;");
    resetBtn->show();

    QPushButton* toFileBtn = new QPushButton("Export", &window);
    toFileBtn->setGeometry(520, 400, 200, 50);
    toFileBtn->setStyleSheet("font-size: 20px;");
    toFileBtn->show();

    QPushButton* fromFileBtn = new QPushButton("Import", &window);
    fromFileBtn->setGeometry(520, 340, 200, 50);
    fromFileBtn->setStyleSheet("font-size: 20px;");
    fromFileBtn->show();

    QPushButton* solvingBtn = new QPushButton("Solving", &window);
    solvingBtn->setGeometry(520, 280, 200, 50);
    solvingBtn->setStyleSheet("font-size: 20px;");
    solvingBtn->show();

    QPushButton* agentBtn = new QPushButton("Agent", &window);
    agentBtn->setGeometry(520, 220, 200, 50);
    agentBtn->setStyleSheet("font-size: 20px;");
    agentBtn->show();

    QPushButton* generateBtn = new QPushButton("Generate", &window);
    generateBtn->setGeometry(520, 160, 200, 50);
    generateBtn->setStyleSheet("font-size: 20px;");
    generateBtn->show();

    QPushButton* autoBtn = new QPushButton(&window);
    autoBtn->setGeometry(520, 280, 100, 50);
    autoBtn->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaPlay));
    autoBtn->setText("Auto");
    autoBtn->setStyleSheet("font-size: 16px; padding: 5px;");
    autoBtn->setEnabled(cave.rows() > 0 && cave.cols() > 0 ? true : false);
    autoBtn->show();

    QPushButton* nextBtn = new QPushButton(&window);
    nextBtn->setGeometry(620, 280, 100, 50);
    nextBtn->setIcon(QApplication::style()->standardIcon(QStyle::SP_ArrowRight));
    nextBtn->setText("Next");
    nextBtn->setStyleSheet("font-size: 16px; padding: 5px;");
    nextBtn->setEnabled(cave.rows() > 0 && cave.cols() > 0 ? true : false);
    nextBtn->show();

    auto updateButtonsState = [&]() {
        bool caveExists = (cave.rows() > 0 && cave.cols() > 0);
        autoBtn->setEnabled(caveExists);
        nextBtn->setEnabled(caveExists);
        
        // Визуальная обратная связь
        if (caveExists) {
            autoBtn->setStyleSheet("font-size: 16px; color: white;");
            nextBtn->setStyleSheet("font-size: 16px; color: white;");
        } else {
            autoBtn->setStyleSheet("font-size: 16px; color: gray;");
            nextBtn->setStyleSheet("font-size: 16px; color: gray;");
        }
    };

    auto updateMode = [&](int index) {
        if (index == 0) { // Maze mode
            autoBtn->setVisible(false);
            nextBtn->setVisible(false);
            generateBtn->setGeometry(520, 160, 200, 50);
            agentBtn->setVisible(true);
            solvingBtn->setVisible(true);
            fromFileBtn->setGeometry(520, 340, 200, 50);
            toFileBtn->setVisible(true);
        } else { // Cave mode
            autoBtn->setVisible(true);
            nextBtn->setVisible(true);
            generateBtn->setGeometry(520, 340, 200, 50);
            agentBtn->setVisible(false);
            solvingBtn->setVisible(false);
            fromFileBtn->setGeometry(520, 400, 200, 50);
            toFileBtn->setVisible(false);
        }
    };

    QTimer* messageTimer = new QTimer(&window);
    QObject::connect(messageTimer, &QTimer::timeout, [&]() {
        cave.cellular_iteration();
        for(int i = 0; i < cave.rows(); i++){
            for(int j = 0; j < cave.cols(); j++){
                caveWidget->set_cell(i, j, cave.get_call(i, j));
            }
        }
        caveWidget->update();
    });
    

    QObject::connect(modeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                     [&](int index) {
                         resetBtn->click();
                         stackedWidget->setCurrentIndex(index);
                         updateMode(index);
                         if (messageTimer->isActive()) {
                             // Если таймер уже запущен - останавливаем
                             messageTimer->stop();
                             autoBtn->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaPlay));
                             autoBtn->setText(" Auto"); // Текст с пробелом для выравнивания
                             return;
                         }
                     });
    updateMode(0);


    QObject::connect(autoBtn, &QPushButton::clicked, [&]() {
        if (messageTimer->isActive()) {
            // Если таймер уже запущен - останавливаем
            messageTimer->stop();
            autoBtn->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaPlay));
            autoBtn->setText(" Auto"); // Текст с пробелом для выравнивания
            return;
        }
        
        bool ok;
        int value = QInputDialog::getInt(&window, 
            "Frequency", 
            "How many milliseconds does one step take:", 
            1000,     // значение по умолчанию
            1,        // минимум
            10000,    // максимум
            50,       // шаг
            &ok
        );
        if (!ok) {
            resetBtn->click();
            return;
        }
        
        messageTimer->start(value);
        autoBtn->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaStop));
        autoBtn->setText(" Stop"); // Текст с пробелом для выравнивания
        caveWidget->update();
    });

    QObject::connect(nextBtn, &QPushButton::clicked, [&]() {
        cave.cellular_iteration();
        for(int i = 0; i < cave.rows(); i++){
            for(int j = 0; j < cave.cols(); j++){
                caveWidget->set_cell(i, j, cave.get_call(i, j));
            }
        }
        caveWidget->update();
    });

    QObject::connect(generateBtn, &QPushButton::clicked, [&]() {
        if (modeCombo->currentIndex() == 0) {
            try {
                MazeSizeDialog dialog(&window);
                if (dialog.exec() != QDialog::Accepted) return;

                int rows = dialog.rows();
                int cols = dialog.cols();

                maze.generate(rows, cols);
                // Пересоздаём виджет сетки
                grid->setParent(nullptr);
                delete grid;
                grid = new GridWidget(maze.rows(), maze.cols(), &window);

                for(int i = 0; i < maze.rows(); i++){
                    for(int j = 0; j < maze.cols(); j++){
                        grid->getCell(i, j).setRight(maze.get_call(i, j).right);
                        grid->getCell(i, j).setBottom(maze.get_call(i, j).bottom);
                    }
                }
                grid->update();

            } catch (const std::exception& e) {
                // Показываем пользователю окно с ошибкой
                QMessageBox::critical(&window, "Ошибка генерации лабиринта", e.what());
            }
        } else{
            try {
                CaveSizeDialog dialog(&window);
                if (dialog.exec() != QDialog::Accepted) return;

                CaveBirthAndDeathDialog dialogBD(&window);
                if (dialogBD.exec() != QDialog::Accepted) return;

                int rows = dialog.rows();
                int cols = dialog.cols();
                int chance = dialog.chance();
                int birth = dialogBD.birth();
                int death = dialogBD.death();

                cave.generate(rows, cols, chance);
                cave.set_birth(birth);
                cave.set_death(death);
                // Пересоздаём виджет сетки
                caveWidget->setParent(nullptr);
                delete caveWidget;
                caveWidget = new CaveWidget(cave.rows(), cave.cols(), &window);

                for(int i = 0; i < cave.rows(); i++){
                    for(int j = 0; j < cave.cols(); j++){
                        caveWidget->set_cell(i, j, cave.get_call(i, j));
                    }
                }
                caveWidget->update();
                updateButtonsState();
            } catch (const std::exception& e) {
                // Показываем пользователю окно с ошибкой
                QMessageBox::critical(&window, "Ошибка генерации пещеры", e.what());
            }
        }
    });

   QObject::connect(solvingBtn, &QPushButton::clicked, [&]() {
        try {
            MazeSolvingDialog dialog(&window);
            if (dialog.exec() != QDialog::Accepted) return;

            auto path = maze.bfs_solving({dialog.startRow(), dialog.startCol()},
                                         {dialog.endRow(), dialog.endCol()});

            grid->setPath(path);

        } catch (const std::exception& e) {
            // Показываем пользователю окно с ошибкой
            QMessageBox::critical(&window, "Ошибка решения лабиринта", e.what());
        }
    });

   QObject::connect(agentBtn, &QPushButton::clicked, [&]() {
        try {
            MazeSolvingDialog dialog(&window);
            if (dialog.exec() != QDialog::Accepted) return;

            QLearningAgent agent(maze, {dialog.endRow(), dialog.endCol()});
            agent.train(maze.rows() * maze.cols() * 10, maze.rows() * maze.cols() * 30);
            auto path = agent.solve({dialog.startRow(), dialog.startCol()});
            grid->setPath(path);
        } catch (const std::exception& e) {
            // Показываем пользователю окно с ошибкой
            QMessageBox::critical(&window, "Ошибка агента", e.what());
        }
    });

   QObject::connect(fromFileBtn, &QPushButton::clicked, [&]() {
        if (modeCombo->currentIndex() == 0) {
            QString fileName = QFileDialog::getOpenFileName(&window, "Load from file", "", "Labyrinth (*.mz);;");
            if (!fileName.isEmpty()) {
                try {               
                    // Попытка загрузки лабиринта
                    maze.load_from_file(fileName.toStdString());

                    // Пересоздаём виджет сетки
                    grid->setParent(nullptr);
                    delete grid;
                    grid = new GridWidget(maze.rows(), maze.cols(), &window);

                    for(int i = 0; i < maze.rows(); i++){
                        for(int j = 0; j < maze.cols(); j++){
                            grid->getCell(i, j).setRight(maze.get_call(i, j).right);
                            grid->getCell(i, j).setBottom(maze.get_call(i, j).bottom);
                        }
                    }
                    grid->update();

                } catch (const std::exception& e) {
                    // Показываем пользователю окно с ошибкой
                    QMessageBox::critical(&window, "Ошибка загрузки лабиринта", e.what());
                }
            }
        }else {
            if (messageTimer->isActive()) {
                // Если таймер уже запущен - останавливаем
                messageTimer->stop();
                autoBtn->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaPlay));
                autoBtn->setText(" Auto"); // Текст с пробелом для выравнивания
            }
            QString fileName = QFileDialog::getOpenFileName(&window, "Load from file", "", "Cave (*.cv);;");
            if (!fileName.isEmpty()) {
                try { 
                    CaveBirthAndDeathDialog dialogBD(&window);
                    if (dialogBD.exec() != QDialog::Accepted) return; 
                    cave.set_birth(dialogBD.birth());
                    cave.set_death(dialogBD.death());            
                    // Попытка загрузки лабиринта
                    cave.load_from_file(fileName.toStdString());

                    // Пересоздаём виджет сетки
                    caveWidget->setParent(nullptr);
                    delete caveWidget;
                    caveWidget = new CaveWidget(cave.rows(), cave.cols(), &window);

                    for(int i = 0; i < cave.rows(); i++){
                        for(int j = 0; j < cave.cols(); j++){
                            caveWidget->set_cell(i, j, cave.get_call(i, j));
                        }
                    }
                    caveWidget->update();
                    updateButtonsState();
                } catch (const std::exception& e) {
                    // Показываем пользователю окно с ошибкой
                    QMessageBox::critical(&window, "Ошибка загрузки пещеры", e.what());
                }
            }
        }
    });


    QObject::connect(toFileBtn, &QPushButton::clicked, [&]() {
        QString fileName = QFileDialog::getSaveFileName(
            &window,
            "Save to file",
            "",
            "Labyrinth (*.mz);;"
        );

        if (!fileName.isEmpty()) {
            try {
                maze.save_to_file(fileName.toStdString());
            } catch (const std::exception& e) {
                QMessageBox::critical(&window, "Ошибка сохранения лабиринта", e.what());
            }
        }
    });


    QObject::connect(resetBtn, &QPushButton::clicked, [&]() {
        cave.release();
        grid->setParent(nullptr);
        caveWidget->setParent(nullptr);
        delete grid;
        delete caveWidget;

        grid = new GridWidget(0, 0, &window);
        caveWidget = new CaveWidget(0, 0, &window);
        updateButtonsState();
        if (messageTimer->isActive()) {
            // Если таймер уже запущен - останавливаем
            messageTimer->stop();
            autoBtn->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaPlay));
            autoBtn->setText(" Auto"); // Текст с пробелом для выравнивания
            
            return;
        }
    });
    
    window.show();
    return app.exec();

}