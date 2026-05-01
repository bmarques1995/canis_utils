#include "Orchestrator.hpp"

extern int qInitResources();
extern int qCleanupResources();

Canis::Notes::Orchestrator::Orchestrator(int argc, char** argv) :
	m_App(argc, argv)
{
	qInitResources();
	m_Window = std::make_unique<MasterWindow>();
	m_Window->resize(800, 600);
	m_Window->show();
	//m_Window.setWindowTitle("cnotes [untitled*]");
}

Canis::Notes::Orchestrator::~Orchestrator()
{
	qCleanupResources();
}

void Canis::Notes::Orchestrator::Run()
{
	while (m_Window->isRunning())
	{
		m_App.processEvents();
	}
}
