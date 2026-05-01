#include "Orchestrator.hpp"

using namespace Canis::Notes;

int main(int argc, char* argv[])
{
    {
        Orchestrator controller(argc, argv);
        controller.Run();
    }
    return 0;
}