#include <iostream>
#include <string>
#include "TaskMode.h"
#include "AutoMode.h"
#include "DevMode.h"

using namespace std;

static void printHelp() {
    cout << "--dev   - режим тестирования (1 сек = 1 минута)" << endl;
    cout << "--tasks - режим для добавления задач" << endl;
    cout << "без аргументов - авторежим (загрузка из 'tasks.txt')" << endl;
}

int main(int argc, char* argv[]) {
    if (argc > 1) {
        string arg = argv[1];
        if (arg == "--dev") {
            devMode();
        } else if (arg == "--tasks") {
            taskMode();
        } else {
            printHelp();
            return 1;
        }
    } else {
        autoMode();
    }
    return 0;
}