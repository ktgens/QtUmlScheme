#include <QApplication>
#include <QMainWindow>
#include <QGraphicsView>
#include <QToolBar>
#include <QAction>
#include <QComboBox>
#include <QLineEdit>
#include <QStyle>
#include <QStyleFactory>
#include "UmlScene.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QStyle *fusion = QStyleFactory::create("Fusion");
    app.setStyle(fusion);
    app.setPalette(fusion->standardPalette());

    QMainWindow window;
    window.setWindowTitle("Построитель UML и блок-схем (ЛР5 / ЛР6 / ЛР8)");
    window.resize(980, 620);

    UmlScene *scene = new UmlScene(&window);
    QGraphicsView *view = new QGraphicsView(scene, &window);
    view->setRenderHint(QPainter::Antialiasing);
    window.setCentralWidget(view);

    QToolBar *toolbar = window.addToolBar("Элементы");

    QComboBox *typeCombo = new QComboBox(&window);
    typeCombo->addItems({
        "Class", "Interface",
        "RoundedRect", "Rect", "Diamond", "Parallelogram", "None"
    });
    toolbar->addWidget(typeCombo);

    QLineEdit *nameEdit = new QLineEdit(&window);
    nameEdit->setPlaceholderText("Имя...");
    nameEdit->setMaximumWidth(130);
    toolbar->addWidget(nameEdit);

    QLineEdit *descEdit = new QLineEdit(&window);
    descEdit->setPlaceholderText("Описание...");
    descEdit->setMaximumWidth(160);
    toolbar->addWidget(descEdit);

    toolbar->addAction("Добавить", scene, [scene, typeCombo, nameEdit, descEdit]() {
        UmlType type = static_cast<UmlType>(typeCombo->currentIndex());
        scene->addUmlItem(type, nameEdit->text(), descEdit->text());
    });

    QAction *connectAct = toolbar->addAction("Связать");
    connectAct->setCheckable(true);
    QObject::connect(connectAct, &QAction::toggled, scene, &UmlScene::setConnectMode);

    toolbar->addAction("Удалить", scene, &UmlScene::deleteSelected);
    toolbar->addAction("Из кода (yacc/lex)", scene, &UmlScene::loadFromCode);

    window.show();
    return app.exec();
}
