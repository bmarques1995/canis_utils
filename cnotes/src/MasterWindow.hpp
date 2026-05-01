#pragma once

#include <QMainWindow>
#include <QFile>

QT_BEGIN_NAMESPACE
namespace Ui {
    class MasterWindow;
}
QT_END_NAMESPACE

namespace Canis
{
    namespace Notes
    {
        class MasterWindow : public QMainWindow
        {
        public:
            MasterWindow(QWidget *parent = nullptr);
			~MasterWindow();
            
            bool isRunning() const;
            void closeEvent(QCloseEvent* event) override;

		private:
			Ui::MasterWindow *ui;
			bool m_Running;
        };   
    }
}
