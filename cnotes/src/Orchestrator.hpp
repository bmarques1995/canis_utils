#pragma once

#include <QApplication>
#include <QLocale>
#include "MasterWindow.hpp"
#include <QTranslator>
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

		private:
			QString m_ProgramPath;
			QTranslator m_Translator;
			std::unordered_map<
				QUuid,
				std::unique_ptr<MasterWindow>,
				QUuidHash
			> m_Windows;
			size_t m_WindowCount = 0; 
		};
	}
}