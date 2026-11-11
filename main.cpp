#include <iostream>
#include "user_interface.h"
#include "logger.h"
#include "user_database.h"
#include "authenticator.h"
#include "server.h"

int main(int argc, char** argv) {
    try {
        if (argc == 1) {
            std::cout << "[Уведомление]: Сервер запущен без параметров. Будут применены настройки по умолчанию.\n"
                      << "Для получения информации о доступных ключах ознакомьтесь со справкой ниже:\n" << std::endl;
        }

        UserInterface ui;
        ui.parse(argc, argv);

        if (ui.is_help_requested()) return 0;

        Logger logger(ui.get_log_path());
        UserDatabase db(ui.get_config_path(), logger);
        Authenticator auth(db, logger);

        Server server(ui.get_port(), logger, auth);
        server.start();

    } catch (const std::exception& e) {
        std::cerr << "Критический сбой: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}

