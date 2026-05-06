#pragma once

#include <QTabWidget>
#include "DroppableTabBar.hpp"

namespace Canis
{
	namespace Shared
	{
		class DroppableTabWidget : public QTabWidget
		{
			Q_OBJECT
		public:
			DroppableTabWidget(QWidget* parent = nullptr);
			virtual ~DroppableTabWidget();

			DroppableTabBar* customTabBar() const;

		protected:
			void dragEnterEvent(QDragEnterEvent* event) override;
			void dragMoveEvent(QDragMoveEvent* event) override;
			void dropEvent(QDropEvent* event) override;
			void mouseMoveEvent(QMouseEvent* event) override;
			void mousePressEvent(QMouseEvent* event) override;
			void mouseReleaseEvent(QMouseEvent* event) override;

		public slots:
			void onTabDetached(int index, QPoint globalPos);


		protected:
			DroppableTabBar* m_TabBar;
		};
	}
}
