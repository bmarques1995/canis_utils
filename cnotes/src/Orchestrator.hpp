#pragma once

#include <QApplication>
#include <QLocale>
#include "MasterWindow.hpp"
#include <QTranslator>
#include <memory>
#include <QScopedPointer>
#include <unordered_map>
#include <QUuid>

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
			void CloseWindow(QString uuid);

		private:
			QString m_ProgramPath;
			QTranslator m_Translator;
			std::unordered_map<QString, QScopedPointer<MasterWindow>> m_Windows;
			size_t m_WindowCount = 0; 
		};
	}
}