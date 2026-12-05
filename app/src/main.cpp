#include <bb/cascades/Application>

#include "applicationui.h"

using namespace bb::cascades;

Q_DECL_EXPORT int main(int argc, char **argv)
{
    Application app(argc, argv);
    ApplicationUI applicationUi(&app);
    return Application::exec();
}
