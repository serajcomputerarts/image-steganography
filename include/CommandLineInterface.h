#ifndef COMMAND_LINE_INTERFACE_H
#define COMMAND_LINE_INTERFACE_H

class CommandLineInterface {
private:
    static void printUsage();
    static void handleHideCommand(int argc, char* argv[]);
    static void handleExtractCommand(int argc, char* argv[]);
    static void handleInfoCommand(int argc, char* argv[]);

public:
    static int run(int argc, char* argv[]);
};

#endif
