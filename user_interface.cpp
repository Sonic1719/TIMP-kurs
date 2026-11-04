#include "user_interface.h"
#include <iostream>
#include <boost/program_options.hpp>

namespace po = boost::program_options;

UserInterface::UserInterface() : port(33333), help_requested(false) {}

void UserInterface::parse(int argc, char** argv) {
    po::options_description desc("Доступные параметры");
    desc.add_options()
        ("help,h", "Показать справку по интерфейсу командной строки программы")
        ("config,c", po::value<std::string>(&config_path)->default_value("/etc/vcalc.conf"), "Путь к файлу конфигурации доступа")
        ("log,l", po::value<std::string>(&log_path)->default_value("/var/log/vcalc.log"), "Путь к файлу журнала работы")
        ("port,p", po::value<int>(&port)->default_value(33333), "TCP-порт сетевого сервера");

    po::variables_map vm;
    po::store(po::parse_command_line(argc, argv, desc), vm);

    if (vm.count("help") || argc == 1) {
        std::cout << "Сетевой сервер обработки числовых векторов\n" << std::endl;
        std::cout << desc << std::endl;
        help_requested = true;
        return;
    }
    po::notify(vm);
}
