#include "Command.h"
#include <cstdlib>
#include <iostream>
using namespace std;

ExternalCommand::ExternalCommand(const string& cmd) : commandLine(cmd) {}

int ExternalCommand::execute() {
    cout << "[ExternalCommand] Запущено: " << commandLine << endl;
    return system(commandLine.c_str());
}

FunctionCommand::FunctionCommand(function<int()> f) : func(f) {}

int FunctionCommand::execute() {
    cout << "[FunctionCommand] Запущена функция" << endl;
    if (func) return func();
    return 0;
}