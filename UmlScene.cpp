#include "UmlScene.h"
#include <QGraphicsSceneMouseEvent>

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
