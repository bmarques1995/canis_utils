#include "DroppableTabBar.hpp"
#include <QApplication>

Canis::Shared::DroppableTabBar::DroppableTabBar(QWidget* parent) :
	QTabBar{parent}
{
}

Canis::Shared::DroppableTabBar::~DroppableTabBar()
{
}

void Canis::Shared::DroppableTabBar::dragEnterEvent(QDragEnterEvent* event)
{
	qDebug() << "dragEnterEvent";
	QTabBar::dragEnterEvent(event);
}

void Canis::Shared::DroppableTabBar::dragMoveEvent(QDragMoveEvent* event)
{
	qDebug() << "dragMoveEvent";
	QTabBar::dragMoveEvent(event);
}

void Canis::Shared::DroppableTabBar::dropEvent(QDropEvent* event)
{
	qDebug() << "dropEvent";
	QTabBar::dropEvent(event);
}

void Canis::Shared::DroppableTabBar::mouseMoveEvent(QMouseEvent* event)
{
	if (!(event->buttons() & Qt::LeftButton))
		return;

	if ((event->pos() - m_DragStartPos).manhattanLength() <
		QApplication::startDragDistance())
		return;

	m_Dragging = true;
	QTabBar::mouseMoveEvent(event);
}

void Canis::Shared::DroppableTabBar::mousePressEvent(QMouseEvent* event)
{
	m_DragStartPos = event->pos();
	m_DragIndex = tabAt(m_DragStartPos);
	QTabBar::mousePressEvent(event);
}

void Canis::Shared::DroppableTabBar::mouseReleaseEvent(QMouseEvent* event)
{
	if (m_Dragging && m_DragIndex >= 0) {
		if (!rect().contains(event->pos())) {
			emit tabDetached(m_DragIndex, event->globalPos());
		}
	}

	m_Dragging = false;
	m_DragIndex = -1;
	QTabBar::mouseReleaseEvent(event);
}

void Canis::Shared::DroppableTabBar::onTabDropped(int from, int to)
{
}
