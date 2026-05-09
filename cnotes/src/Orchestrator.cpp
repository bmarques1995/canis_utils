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
	connect(m_Windows[id].get(), &MasterWindow::closeEditor, this, &Orchestrator::CloseEditor);
	connect(m_Windows[id].get(), &MasterWindow::instantiateWindow, this, &Orchestrator::NewWindow);
	connect(m_Windows[id].get(), &MasterWindow::instantiateEditor, this, &Orchestrator::NewEditor);

	NewEditor(id);
	NewEditor(id);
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

void Canis::Notes::Orchestrator::CloseEditor(QUuid uuid)
{
	m_EditorsOwnership.erase(uuid);
	m_Editors.erase(uuid);
}

void Canis::Notes::Orchestrator::NewWindow(QUuid tabUuid)
{
	QUuid id = QUuid::createUuid();
	m_Windows.emplace(id, std::make_unique<MasterWindow>(id));
	m_Windows[id]->resize(800, 600);
	m_Windows[id]->show();
	m_Windows[id]->addTab(m_Editors[tabUuid].get(), "untitled");
	m_EditorsOwnership[tabUuid] = id;
	connect(m_Windows[id].get(), &MasterWindow::closeWindow, this, &Orchestrator::CloseWindow);
}

void Canis::Notes::Orchestrator::NewEditor(QUuid windowUuid)
{
	QUuid id = QUuid::createUuid();
	m_Editors.emplace(id, std::make_unique<CustomTextEdit>(id));
	m_EditorsOwnership[id] = windowUuid;
	m_Windows[windowUuid]->addTab(m_Editors[id].get(), "untitled");
	connect(m_Windows[windowUuid].get(), &MasterWindow::closeEditor, this, &Orchestrator::CloseEditor);
}

Canis::Notes::CustomTextEdit::CustomTextEdit(QUuid uuid, QWidget* parent) :
	QTextEdit(parent), m_Uuid(uuid)
{
}

QUuid Canis::Notes::CustomTextEdit::uuid() const
{
	return m_Uuid;
}
