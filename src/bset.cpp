#include "util/utilities.h"
#include "param/parameters.h"
#include "param/param_util/util.h"
#include <iostream>
#include <string>
#include <filesystem>
#include <stdexcept>

using namespace std;

int main(int argc, char* argv[]) {
    try {
        filesystem::path config_file("/etc/BatterYLimiT/config.conf");
        if (argc > 1) {
            //                        general help
            if ( // if you put one parameters name, you'll have to put for all
                check_words(argv[1], "--help") == true or
                check_words(argv[1], "-h", true) == true
            ) {
                print_help(argv[0]);
                return 0;
            }

            //                      program's settings
            // show current settings
            if (check_words(argv[1], "--show-setting")) {
                show_settings();
                return 0;
            }

            if (
                check_words(argv[1], "--status") or
                check_words(argv[1], "-S")
            ) {
                show_current_limit();
                return 0;
            }

            // save settings as preset on file
            if (check_words(argv[1], "--save")){
                save_settings_preset(argc, argv);
                return 0;
            }

            // use default settings
            if (
                check_words(argv[1], "--default") or
                check_words(argv[1], "-D")
            ) {
                set_default_settings(argv);
                return 0;
            }

            // set a new charge limit on current time
            if  (
                check_words(argv[1], "--set") or
                check_words(argv[1], "-s")
            ) {
                set_limit(argc, argv);
                return 0;
            }

            // show all presets avaiable
            if (
                check_words(argv[1], "--list-preset") or
                check_words(argv[1], "-l")
            ) {
                show_presets();
                return 0;
            }

            // select a preset/setting file to use
            if (check_words(argv[1], "--select")) {
                use_preset(argc, argv);
                return 0;
            }

            // define a battery charge limit for current settings
            if (
                check_words(argv[1], "--change-limit") or
                check_words(argv[1], "-C")
            ) {
                define_limit(argc, argv);
                return 0;
            }

            // delete preset
            if (
                check_words(argv[1], "--delete") or
                check_words(argv[1], "-d")
            ) {
                delete_preset(argc, argv);
                return 0;
            }

            // create a new preset
            if (
                check_words(argv[1], "--create") or
                check_words(argv[1], "-c")
            ) {
                create_preset(argc, argv);
                return 0;
            }

            // rename preset
            if (
                check_words(argv[1], "--rename") or
                check_words(argv[1], "-r")
            ) {
                rename_preset(argc, argv);
                return 0;
            }

            cout<< "Error: Unknown option '" << argv[1] << "'\n"
                << "Try '" << argv[0] << " --help' for more information.\n";
            return 0;
        } else {
            string charge_limit;
            std::optional <string> settings_path;

            // get line with settings on it
            settings_path = find_line("setting", config_file);

            // extract path to setting
            if (settings_path != nullopt) {
                settings_path.value() = settings_path->substr(settings_path->find("=")+1);
            }

            if (find_line("=", *settings_path)) { // means your use default config
                settings_path = find_line("limit", settings_path.value());
                charge_limit = settings_path->substr(settings_path->find("=")+1);
            } else { // means your using a preset
                charge_limit = first_line(*settings_path);
            }

            write_limit(charge_limit);
        }
    }
    catch (const runtime_error &error) {
        cerr << "[Runtime Error]: " << error.what() << endl;
    }
    // general errors
    catch (const exception &error) {
        cerr << "[Standard Error]: " << error.what() << endl;
    }
    // unexcpected errors
    catch (...) {
        cerr << "[Critical Error]: unknown and unexcpected error accurred..." << endl;
    }

    return 0;
}
