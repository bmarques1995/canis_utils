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
        struct Orchestrator;
        class MasterWindow : public QMainWindow
        {
			Q_OBJECT
        public:
            MasterWindow(QString uuid, Orchestrator* orchestrator, QWidget *parent = nullptr);
			~MasterWindow();
            
            bool isRunning() const;
            void closeEvent(QCloseEvent* event) override;
        
        signals:
            void reattachRequested(QWidget* content);

            void closeWindow(QString uuid);

        public slots:
            void onTabCloseRequested(int index);
            void onTabDetached(int index, QPoint globalPos);
            void reattachTab(QWidget* content);

            void on_actionNew_triggered();
            void on_actionExit_triggered();

        private:
			Ui::MasterWindow *ui;
			bool m_Running;
            uint32_t m_TabCount;
            static size_t s_InstanceCount;
            QString m_Uuid;
        };   
    }
}
