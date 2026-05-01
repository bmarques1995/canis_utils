#pragma once

#include <QApplication>
#include <QLocale>
#include "MasterWindow.hpp"
#include <QTranslator>
#include <memory>

namespace Canis
{
	namespace Notes
	{
		class Orchestrator
		{
		public:
			Orchestrator(int argc, char** argv);
			~Orchestrator();

			void Run();
		
		private:
			QString m_ProgramPath;
			QApplication m_App;
			QTranslator m_Translator;
			std::unique_ptr<MasterWindow> m_Window;
		};
	}
}