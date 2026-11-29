#include <filesystem>
#include <fstream>
#include <string>
#include <iostream>

void show_file(std::filesystem::path file) {
    std::ifstream somefile(file);
    std::string line;

    if (somefile.is_open()) {
        while (std::getline(somefile, line)) {
            std::cout << line << std::endl;
        }
    } else {
        throw std::runtime_error("cannot show file!\nfile path: " + file.string());
    }

    somefile.close();
}

void print_help(const std::string &program) {
    std::cout
        << "Usage of " << program << " and available options" << std::endl
        << "Manage battery chage limit and battery presets." << std::endl << std::endl
        << "Settings:" << std::endl
        << " -h, --help                                 Show this help message and exit" << std::endl
        << " -s, --set < limit= >                       Set a battery charge limit for current use\n    Note that running just `sudo bat`, reapplies the config limit!" << std::endl
        << " -S, --status                               Show current battery limit in use" << std::endl
        << "     --show-setting                         Show configuration file in current use" << std::endl
        << "     --save < name= >                       Save current battery limit as a preset" << std::endl
        << "     --select < name= >                     Select a preset to use\n    Note that the battery limit on it will be immediately applied!" << std::endl
        << " -d, --default                              Use default battery limit and settings" << std::endl
        << " -l, --list-preset                          Shows all available presets to use" << std::endl
        << " -r, --rename < oldname= > < newname= >     Rename a preset" << std::endl
        << " -c, --create < name= > < limit= >          Create a new preset" << std::endl
        << " -C, --change-limit                         Change battery limit on current settings file in use" << std::endl
        << " -d, --delete < name= >                     Delete a preset" << std::endl
        << "";
}
