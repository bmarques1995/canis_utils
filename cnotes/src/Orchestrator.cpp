#include "Orchestrator.hpp"

extern int qInitResources();
extern int qCleanupResources();

Canis::Notes::Orchestrator::Orchestrator(int argc, char** argv) :
	QApplication(argc, argv)
{
	qInitResources();
	QUuid id = QUuid::createUuid();
	auto idTreated = id.toString();
	m_Windows[idTreated].reset(new MasterWindow(idTreated, this));
	m_Windows[idTreated]->resize(800, 600);
	m_Windows[idTreated]->show();
	//m_Window.setWindowTitle("cnotes");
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

void Canis::Notes::Orchestrator::CloseWindow(QString uuid)
{
	m_Windows.erase(uuid);
}
