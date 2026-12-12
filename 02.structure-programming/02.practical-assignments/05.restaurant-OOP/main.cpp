#include <iostream>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

using namespace std;

int main() {
    locale::global(locale("en_US.UTF-8"));

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif


    return 0;
}
