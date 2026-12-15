#define MAGIC_ENUM_RANGE_MAX 350

#include "kotte/application.hpp"
#include <kotte/nlohmann/json.hpp>
#include <kotte/magic_enum/magic_enum.hpp>
#include "kotte/config.hpp"
#include "kotte/inputJSON.hpp"
#include <raylib.h>
#include <cstdint>
#include <exception>
#include <fstream>
#include <stdexcept>

std::vector<int> read_keys(const std::vector<std::string>& names) {
    std::vector<int> keys;
    for (const auto& name : names) {
        keys.push_back(magic_enum::enum_cast<KeyboardKey>(name, magic_enum::case_insensitive).value());
    }
    return keys;
}

int main([[maybe_unused]] int argc, [[maybe_unused]]  char** argv){    
    try{
        std::ifstream config_file{"config/config.json"};
        if (!config_file.is_open()) {
            throw std::runtime_error{ "Could not open config.json" };
            };
        std::ifstream input_file{"config/input.json"};
        if (!input_file.is_open()) {
            throw std::runtime_error{ "Could not open input.json" };
            };

        const quicktype::Config config = nlohmann::json::parse(config_file).get<quicktype::Config>();
        const quicktype_input::Config input_config = nlohmann::json::parse(input_file).get<quicktype_input::Config>();

        kotte::Input input;
        auto& actions = input_config.get_actions();
        input.bind(kotte::Action::Quit, read_keys(actions.get_quit()));
        input.bind(kotte::Action::Place_bomb, read_keys(actions.get_place_bomb()));
        input.bind(kotte::Action::Restart, read_keys(actions.get_restart()));
        input.bind(kotte::Action::Detonate, read_keys(actions.get_detonate()));
        input.bind(kotte::Action::Pause, read_keys(actions.get_pause()));

        auto& move = input_config.get_directions().get_move();
        input.bind(kotte::Direction::Move, read_keys(move.get_left()),
            read_keys(move.get_right()), read_keys(move.get_up()), read_keys(move.get_down()));


        kotte::Application app{1280, 720, "Kotte", config, input};
        app.run();

    } catch(const std::exception& error){
        TraceLog(LOG_ERROR, "%s", error.what());
        return 1;
    }    
    return 0;
}
