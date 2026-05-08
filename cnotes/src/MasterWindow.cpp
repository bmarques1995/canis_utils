#include "ui_masterwindow.h"
#include "MasterWindow.hpp"
#include <QTextEdit>
#include "DroppableTabBar.hpp"
#include <QTabWidget>
#include "Orchestrator.hpp"

Canis::Notes::MasterWindow::MasterWindow(QString uuid, Orchestrator* orchestrator, QWidget* parent) :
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
	ui->tabWidget->addTab(new QTextEdit, "Untitled");
	ui->tabWidget->addTab(new QTextEdit, "Untitled");

	connect(ui->tabWidget, &QTabWidget::tabCloseRequested, this, &MasterWindow::onTabCloseRequested);
	connect(ui->tabWidget->customTabBar(), &Shared::DroppableTabBar::tabDetached,
		this, &MasterWindow::onTabDetached);
	connect(this, &MasterWindow::closeWindow, orchestrator, &Orchestrator::CloseWindow);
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
	emit closeWindow(m_Uuid);
}

void Canis::Notes::MasterWindow::onTabDetached(int index, QPoint globalPos)
{
	/*QWidget* widget = ui->tabWidget->widget(index);
	QString title = ui->tabWidget->tabText(index);

	ui->tabWidget->removeTab(index);

	MasterWindow* window = new MasterWindow(widget);
	window->move(globalPos);
	window->show();

	connect(window, &MasterWindow::reattachRequested,
		this, &MasterWindow::reattachTab);*/
}

void Canis::Notes::MasterWindow::reattachTab(QWidget* content)
{
}

void Canis::Notes::MasterWindow::on_actionNew_triggered()
{
	ui->tabWidget->addTab(new QTextEdit, "Untitled");
	m_TabCount++;
}

void Canis::Notes::MasterWindow::on_actionExit_triggered()
{
	this->close();
}

void Canis::Notes::MasterWindow::onTabCloseRequested(int index)
{
	QWidget* tabItem = ui->tabWidget->widget(index);
	ui->tabWidget->removeTab(index);
	delete tabItem;
	m_TabCount--;
	if(m_TabCount == 0)
	{
		on_actionExit_triggered();
	}
}