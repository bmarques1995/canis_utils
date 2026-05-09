#pragma once

#include <QMainWindow>
#include <QFile>
#include <cstdint>
#include <QUuid>
#include "UuidHash.hpp"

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
            friend class Orchestrator;
			Q_OBJECT
        public:
            MasterWindow(QUuid uuid, QWidget *parent = nullptr);
			~MasterWindow();
            
            bool isRunning() const;
            void closeEvent(QCloseEvent* event) override;
        
        signals:
            void reattachRequested(QWidget* content);

            void closeWindow(QUuid uuid);
            void instantiateWindow(QUuid uuid);

            void closeEditor(QUuid uuid);
			void instantiateEditor(QUuid uuid);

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
            QUuid m_Uuid;

            void closeAllTabs();
			void addTab(QWidget* content, QString title);
        };   
    }
}
