#pragma once

#include <QApplication>
#include <QLocale>
#include "MasterWindow.hpp"
#include <QTranslator>
#include <QTextEdit>
#include <memory>
#include <QHash>
#include <QUuid>
#include "UuidHash.hpp"

namespace Canis
{
	namespace Notes
	{
		class Orchestrator : public QApplication
		{
			Q_OBJECT
		public:
			Orchestrator(int argc, char** argv);
			~Orchestrator();

			void Run();
		
		public slots:
			void CloseWindow(QUuid uuid);
			void CloseEditor(QUuid uuid);
			void NewWindow(QUuid uuid);
			void NewEditor(QUuid uuid);

		private:
			QString m_ProgramPath;
			QTranslator m_Translator;
			std::unordered_map<
				QUuid,
				std::unique_ptr<MasterWindow>,
				QUuidHash
			> m_Windows;
			std::unordered_map<
				QUuid,
				std::unique_ptr<CustomTextEdit>,
				QUuidHash
			> m_Editors;
			std::unordered_map<QUuid, QUuid, QUuidHash> m_EditorsOwnership;
			size_t m_WindowCount = 0; 
		};
	}
}