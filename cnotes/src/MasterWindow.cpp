#include "ui_masterwindow.h"
#include "MasterWindow.hpp"
#include <QTextEdit>
#include "DroppableTabBar.hpp"
#include <QTabWidget>
#include "Orchestrator.hpp"

Canis::Notes::MasterWindow::MasterWindow(QUuid uuid, QWidget* parent) :
	m_Running(true),
	m_TabCount(2),
	QMainWindow(parent),
	ui(new Ui::MasterWindow),
	m_Uuid(uuid)
{
	ui->setupUi(this);
	setCentralWidget(ui->tabWidget);
	ui->tabWidget->setTabsClosable(true);
	ui->tabWidget->setMovable(true);
	ui->tabWidget->setDocumentMode(true);
	ui->tabWidget->setAcceptDrops(true);

	connect(ui->tabWidget, &QTabWidget::tabCloseRequested, this, &MasterWindow::onTabCloseRequested);
	connect(ui->tabWidget->customTabBar(), &Shared::DroppableTabBar::tabDetached,
		this, &MasterWindow::onTabDetached);
}

Canis::Notes::MasterWindow::~MasterWindow()
{
}

bool Canis::Notes::MasterWindow::isRunning() const
{
	return m_Running;
}

void Canis::Notes::MasterWindow::closeEvent(QCloseEvent* event)
{
	m_Running = false;
	closeAllTabs();
	emit closeWindow(m_Uuid);
}

void Canis::Notes::MasterWindow::onTabDetached(int index, QPoint globalPos)
{
	/*CustomTextEdit* tabItem = reinterpret_cast<CustomTextEdit*>(ui->tabWidget->widget(index));
	QString title = ui->tabWidget->tabText(index);

	ui->tabWidget->removeTab(index);

	emit instantiateWindow(tabItem->uuid());*/

	/*window->move(globalPos);
	window->show();

	connect(window, &MasterWindow::reattachRequested,
		this, &MasterWindow::reattachTab);*/
}

void Canis::Notes::MasterWindow::reattachTab(QWidget* content)
{
}

void Canis::Notes::MasterWindow::on_actionNew_triggered()
{
	emit instantiateEditor(m_Uuid);
}

void Canis::Notes::MasterWindow::on_actionExit_triggered()
{
	this->close();
}

void Canis::Notes::MasterWindow::closeAllTabs()
{
	auto numTabs = ui->tabWidget->count();
	for (int i = 0; i < numTabs; i++)
	{
		onTabCloseRequested(numTabs - i - 1);
	}
}

void Canis::Notes::MasterWindow::addTab(QWidget* content, QString title)
{
	ui->tabWidget->addTab(content, "Untitled");
	m_TabCount++;
}

void Canis::Notes::MasterWindow::onTabCloseRequested(int index)
{
	CustomTextEdit* tabItem = reinterpret_cast<CustomTextEdit*>(ui->tabWidget->widget(index));
	ui->tabWidget->removeTab(index);
	if(tabItem != nullptr)
		emit closeEditor(tabItem->uuid());
	m_TabCount--;
	if(m_TabCount == 0)
	{
		on_actionExit_triggered();
	}
}