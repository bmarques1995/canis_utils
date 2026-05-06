#include "DroppableTabWidget.hpp"
#include "DroppableTabBar.hpp"

Canis::Shared::DroppableTabWidget::DroppableTabWidget(QWidget* parent) :
	QTabWidget{parent}, m_TabBar{new DroppableTabBar(this)}
{
	setTabBar(m_TabBar);

	connect(m_TabBar, SIGNAL(tabDetached(int, QPoint)),
		this, SLOT(onTabDetached(int, QPoint)));
}

Canis::Shared::DroppableTabWidget::~DroppableTabWidget()
{
	delete m_TabBar;
}

Canis::Shared::DroppableTabBar* Canis::Shared::DroppableTabWidget::customTabBar() const
{
	return m_TabBar;
}

void Canis::Shared::DroppableTabWidget::dragEnterEvent(QDragEnterEvent* event)
{
	qDebug() << "dragEnterEvent";
	QTabWidget::dragEnterEvent(event);
}

void Canis::Shared::DroppableTabWidget::dragMoveEvent(QDragMoveEvent* event)
{
	qDebug() << "dragMoveEvent";
	QTabWidget::dragMoveEvent(event);
}

void Canis::Shared::DroppableTabWidget::dropEvent(QDropEvent* event)
{
	qDebug() << "dropEvent";
	QTabWidget::dropEvent(event);
}

void Canis::Shared::DroppableTabWidget::mouseMoveEvent(QMouseEvent* event)
{
	qDebug() << "mouseMoveEvent";
	QTabWidget::mouseMoveEvent(event);
}

void Canis::Shared::DroppableTabWidget::mousePressEvent(QMouseEvent* event)
{
	qDebug() << "mousePressEvent";
	QTabWidget::mousePressEvent(event);
}

void Canis::Shared::DroppableTabWidget::mouseReleaseEvent(QMouseEvent* event)
{
	qDebug() << "mouseReleaseEvent";
	QTabWidget::mouseReleaseEvent(event);
}

void Canis::Shared::DroppableTabWidget::onTabDetached(int index, QPoint globalPos)
{
	qDebug() << "tab index: " << index << " globalPos: " << globalPos << "\n";
}
