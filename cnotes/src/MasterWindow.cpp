#include "ui_masterwindow.h"
#include "MasterWindow.hpp"

Canis::Notes::MasterWindow::MasterWindow(QWidget* parent) :
	m_Running(true),
	QMainWindow(parent),
	ui(new Ui::MasterWindow)
{
	ui->setupUi(this);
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
}
