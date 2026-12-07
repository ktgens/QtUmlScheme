#include "UmlScene.h"
#include "parser/uml_parser.h"
#include <QGraphicsSceneMouseEvent>
#include <QFileDialog>
#include <QMessageBox>
#include <QHash>

UmlScene::UmlScene(QObject *parent)
    : QGraphicsScene(parent)
{
    setSceneRect(0, 0, 880, 540);
}

void UmlScene::addUmlItem(UmlType type, const QString &name, const QString &description)
{
    QString title = name.trimmed().isEmpty() ? "placeholder" : name.trimmed();
    UmlItem *item = new UmlItem(type, title, description.trimmed());
    item->setPos(50, 50);
    addItem(item);
}

void UmlScene::setConnectMode(bool enabled)
{
    m_connectMode = enabled;
    m_connectFrom = nullptr;
}

void UmlScene::deleteSelected()
{
    for (QGraphicsItem *selected : selectedItems()) {
        UmlItem *uml = dynamic_cast<UmlItem*>(selected);
        if (!uml) continue;

        QVector<UmlLink*> attached = uml->links();
        for (UmlLink *link : attached) {
            link->fromItem()->removeLink(link);
            link->toItem()->removeLink(link);
            removeItem(link);
            delete link;
        }

        removeItem(uml);
        delete uml;
    }
    m_connectFrom = nullptr;
}

void UmlScene::loadFromCode()
{
    QString filePath = QFileDialog::getOpenFileName(
        nullptr, "Выберите C++ файл для разбора (yacc/lex)", "",
        "C++ файлы (*.h *.hpp *.cpp);;Все файлы (*.*)");
    if (filePath.isEmpty()) return;

    std::vector<ParsedClass> parsed = parseCppWithYaccLex(filePath.toStdString());
    if (parsed.empty()) {
        QMessageBox::information(nullptr, "Разбор кода", "Классы/структуры в файле не найдены.");
        return;
    }

    clear();
    m_connectFrom = nullptr;

    QHash<QString, UmlItem*> createdByName;
    int col = 0;
    int row = 0;

    for (const ParsedClass &cls : parsed) {
        QStringList memberLines;
        for (const std::string &m : cls.members) {
            memberLines << QString::fromStdString(m);
        }

        UmlType type = cls.isInterface ? UmlType::Interface : UmlType::Class;
        QString className = QString::fromStdString(cls.name);
        UmlItem *item = new UmlItem(type, className, memberLines.join("\n"));
        item->setPos(40 + col * 210, 40 + row * 155);
        addItem(item);
        createdByName.insert(className, item);

        col++;
        if (col >= 3) {
            col = 0;
            row++;
        }
    }

    for (const ParsedClass &cls : parsed) {
        if (cls.baseClass.empty()) continue;
        UmlItem *derived = createdByName.value(QString::fromStdString(cls.name), nullptr);
        UmlItem *base = createdByName.value(QString::fromStdString(cls.baseClass), nullptr);
        if (derived && base && derived != base) {
            UmlLink *link = new UmlLink(derived, base);
            derived->addLink(link);
            base->addLink(link);
            addItem(link);
        }
    }
}

void UmlScene::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (m_connectMode && event->button() == Qt::LeftButton) {
        QGraphicsItem *raw = itemAt(event->scenePos(), QTransform());
        UmlItem *clicked = dynamic_cast<UmlItem*>(raw);

        if (!clicked) {
            m_connectFrom = nullptr;
        } else if (!m_connectFrom) {
            m_connectFrom = clicked;
        } else if (m_connectFrom != clicked) {
            UmlLink *link = new UmlLink(m_connectFrom, clicked);
            m_connectFrom->addLink(link);
            clicked->addLink(link);
            addItem(link);
            m_connectFrom = nullptr;
        }
        return;
    }

    QGraphicsScene::mousePressEvent(event);
}
