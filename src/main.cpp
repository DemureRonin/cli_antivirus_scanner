#include "console_app.h"

int main(int argc, char *argv[])
{
    ConsoleApp app;
    try
    {
        app.Run(argc, argv);
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}
