#include "UmlItem.h"
#include <QPainter>
#include <QPen>

UmlItem::UmlItem(UmlType type, const QString &name, const QString &description)
    : m_type(type), m_name(name), m_description(description)
{
    setFlag(ItemIsMovable);
    setFlag(ItemIsSelectable);
    setFlag(ItemSendsGeometryChanges);
}

QRectF UmlItem::boundingRect() const
{
    return QRectF(0, 0, 160, 100);
}

void UmlItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    QRectF r = boundingRect();
    painter->setPen(QPen(isSelected() ? Qt::blue : Qt::black, 2));
    painter->setBrush(Qt::white);
    painter->drawRect(r);

    painter->setPen(Qt::black);
    if (m_type == UmlType::Class) {
        painter->drawText(QRectF(0, 0, r.width(), 30), Qt::AlignCenter, m_name);
        painter->drawLine(QPointF(0, 30), QPointF(r.width(), 30));
        painter->drawText(QRectF(6, 34, r.width() - 12, 62), Qt::AlignLeft | Qt::AlignTop | Qt::TextWordWrap, m_description);
    } else if (m_type == UmlType::Interface) {
        painter->drawText(QRectF(0, 2, r.width(), 18), Qt::AlignCenter, "<<interface>>");
        painter->drawText(QRectF(0, 18, r.width(), 22), Qt::AlignCenter, m_name);
        painter->drawLine(QPointF(0, 42), QPointF(r.width(), 42));
        painter->drawText(QRectF(6, 46, r.width() - 12, 50), Qt::AlignLeft | Qt::AlignTop | Qt::TextWordWrap, m_description);
    }
}

QPointF UmlItem::sceneCenter() const
{
    return mapToScene(boundingRect().center());
}

void UmlItem::addLink(UmlLink *link)
{
    m_links.append(link);
}

void UmlItem::removeLink(UmlLink *link)
{
    m_links.removeOne(link);
}

QVariant UmlItem::itemChange(GraphicsItemChange change, const QVariant &value)
{
    if (change == ItemPositionHasChanged) {
        for (UmlLink *link : m_links) {
            link->updatePosition();
        }
    }
    return QGraphicsItem::itemChange(change, value);
}

UmlLink::UmlLink(UmlItem *from, UmlItem *to)
    : m_from(from), m_to(to)
{
    setPen(QPen(Qt::black, 2));
    setZValue(-1);
    updatePosition();
}

void UmlLink::updatePosition()
{
    if (m_from && m_to) {
        setLine(QLineF(m_from->sceneCenter(), m_to->sceneCenter()));
    }
}
