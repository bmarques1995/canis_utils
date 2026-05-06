#pragma once

#include <QMainWindow>
#include <QFile>
#include <cstdint>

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
			Q_OBJECT
        public:
            MasterWindow(QWidget *parent = nullptr);
			~MasterWindow();
            
            bool isRunning() const;
            void closeEvent(QCloseEvent* event) override;
        
        public slots:
            void onTabCloseRequested(int index);
            void onTabDetached(int index, QPoint globalPos);

            void on_actionNew_triggered();
            void on_actionExit_triggered();

        private:
			Ui::MasterWindow *ui;
			bool m_Running;
            uint32_t m_TabCount;
        };   
    }
}
