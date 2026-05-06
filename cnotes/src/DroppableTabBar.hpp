#pragma once

#include <QTabBar>
#include <QMouseEvent>
#include <QPoint>

namespace Canis
{
	namespace Shared
	{
		class DroppableTabBar : public QTabBar
		{
			Q_OBJECT
		public:
			DroppableTabBar(QWidget* parent = nullptr);
			~DroppableTabBar();

		protected:
			void dragEnterEvent(QDragEnterEvent* event) override;
			void dragMoveEvent(QDragMoveEvent* event) override;
			void dropEvent(QDropEvent* event) override;

			void mouseMoveEvent(QMouseEvent* event) override;
			void mousePressEvent(QMouseEvent* event) override;
			void mouseReleaseEvent(QMouseEvent* event) override;

			void onTabDropped(int from, int to);

		signals:
			void tabDropped(int from, int to);
			void tabDetached(int index, QPoint globalPos);

		public slots:
		
		private:
			QPoint m_DragStartPos;
			int m_DragIndex = -1;
			bool m_Dragging = false;
		};
	}
}
