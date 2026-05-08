#include "Orchestrator.hpp"

extern int qInitResources();
extern int qCleanupResources();

Canis::Notes::Orchestrator::Orchestrator(int argc, char** argv) :
	QApplication(argc, argv)
{
	qInitResources();
	QUuid id = QUuid::createUuid();
	m_Windows.emplace(id, std::make_unique<MasterWindow>(id));
	m_Windows[id]->resize(800, 600);
	m_Windows[id]->show();
	//m_Window.setWindowTitle("cnotes");
	connect(m_Windows[id].get(), &MasterWindow::closeWindow, this, &Orchestrator::CloseWindow);
}

Canis::Notes::Orchestrator::~Orchestrator()
{
	qCleanupResources();
}

void Canis::Notes::Orchestrator::Run()
{
	while (m_Windows.size() > 0)
	{
		processEvents();
	}
}

void Canis::Notes::Orchestrator::CloseWindow(QUuid uuid)
{
	m_Windows.erase(uuid);
}
