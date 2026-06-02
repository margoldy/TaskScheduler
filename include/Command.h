#ifndef COMMAND_H
#define COMMAND_H

#include <string>
#include <functional>
using namespace std;

class Command {
public:
    virtual int execute() = 0;
    virtual ~Command() {}
};

class ExternalCommand : public Command {
    string commandLine;
public:
    ExternalCommand(const string& cmd);
    int execute() override;
};

class FunctionCommand : public Command {
    function<int()> func;
public:
    FunctionCommand(function<int()> f);
    int execute() override;
};

#endif