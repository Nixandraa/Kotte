//  To parse this JSON data, first install
//
//      json.hpp  https://github.com/nlohmann/json
//
//  Then include this file, and then do
//
//     Config data = nlohmann::json::parse(jsonString);

#pragma once

#include "kotte/nlohmann/json.hpp"

#include <optional>
#include <stdexcept>
#include <regex>

namespace quicktype_input {
    using nlohmann::json;

#ifndef NLOHMANN_UNTYPED_quicktype_HELPER
#define NLOHMANN_UNTYPED_quicktype_HELPER
    inline json get_untyped(const json& j, const char* property) {
        if (j.find(property) != j.end()) {
            return j.at(property).get<json>();
        }
        return json();
    }

    inline json get_untyped(const json& j, std::string property) {
        return get_untyped(j, property.data());
    }
#endif

    class Actions {
    public:
        Actions() = default;
        virtual ~Actions() = default;

    private:
        std::vector<std::string> quit;
        std::vector<std::string> place_bomb;
        std::vector<std::string> restart;
        std::vector<std::string> detonate;
        std::vector<std::string> pause;

    public:
        const std::vector<std::string>& get_quit() const { return quit; }
        std::vector<std::string>& get_mutable_quit() { return quit; }
        void set_quit(const std::vector<std::string>& value) { this->quit = value; }

        const std::vector<std::string>& get_place_bomb() const { return place_bomb; }
        std::vector<std::string>& get_mutable_place_bomb() { return place_bomb; }
        void set_place_bomb(const std::vector<std::string>& value) { this->place_bomb = value; }

        const std::vector<std::string>& get_restart() const { return restart; }
        std::vector<std::string>& get_mutable_restart() { return restart; }
        void set_restart(const std::vector<std::string>& value) { this->restart = value; }

        const std::vector<std::string>& get_detonate() const { return detonate; }
        std::vector<std::string>& get_mutable_detonate() { return detonate; }
        void set_detonate(const std::vector<std::string>& value) { this->detonate = value; }

        const std::vector<std::string>& get_pause() const { return pause; }
        std::vector<std::string>& get_mutable_pause() { return pause; }
        void set_pause(const std::vector<std::string>& value) { this->pause = value; }
    };

    class Move {
    public:
        Move() = default;
        virtual ~Move() = default;

    private:
        std::vector<std::string> up;
        std::vector<std::string> down;
        std::vector<std::string> left;
        std::vector<std::string> right;

    public:
        const std::vector<std::string>& get_up() const { return up; }
        std::vector<std::string>& get_mutable_up() { return up; }
        void set_up(const std::vector<std::string>& value) { this->up = value; }

        const std::vector<std::string>& get_down() const { return down; }
        std::vector<std::string>& get_mutable_down() { return down; }
        void set_down(const std::vector<std::string>& value) { this->down = value; }

        const std::vector<std::string>& get_left() const { return left; }
        std::vector<std::string>& get_mutable_left() { return left; }
        void set_left(const std::vector<std::string>& value) { this->left = value; }

        const std::vector<std::string>& get_right() const { return right; }
        std::vector<std::string>& get_mutable_right() { return right; }
        void set_right(const std::vector<std::string>& value) { this->right = value; }
    };

    class Directions {
    public:
        Directions() = default;
        virtual ~Directions() = default;

    private:
        Move move;

    public:
        const Move& get_move() const { return move; }
        Move& get_mutable_move() { return move; }
        void set_move(const Move& value) { this->move = value; }
    };

    class Config {
    public:
        Config() = default;
        virtual ~Config() = default;

    private:
        Actions actions;
        Directions directions;

    public:
        const Actions& get_actions() const { return actions; }
        Actions& get_mutable_actions() { return actions; }
        void set_actions(const Actions& value) { this->actions = value; }

        const Directions& get_directions() const { return directions; }
        Directions& get_mutable_directions() { return directions; }
        void set_directions(const Directions& value) { this->directions = value; }
    };
}

namespace quicktype_input {
    void from_json(const json& j, Actions& x);
    void to_json(json& j, const Actions& x);

    void from_json(const json& j, Move& x);
    void to_json(json& j, const Move& x);

    void from_json(const json& j, Directions& x);
    void to_json(json& j, const Directions& x);

    void from_json(const json& j, Config& x);
    void to_json(json& j, const Config& x);

    inline void from_json(const json& j, Actions& x) {
        x.set_quit(j.at("Quit").get<std::vector<std::string>>());
        x.set_place_bomb(j.at("Place_bomb").get<std::vector<std::string>>());
        x.set_restart(j.at("Restart").get<std::vector<std::string>>());
        x.set_detonate(j.at("Detonate").get<std::vector<std::string>>());
        x.set_pause(j.at("Pause").get<std::vector<std::string>>());
    }

    inline void to_json(json& j, const Actions& x) {
        j = json::object();
        j["Quit"] = x.get_quit();
        j["Place_bomb"] = x.get_place_bomb();
        j["Restart"] = x.get_restart();
        j["Detonate"] = x.get_detonate();
        j["Pause"] = x.get_pause();
    }

    inline void from_json(const json& j, Move& x) {
        x.set_up(j.at("up").get<std::vector<std::string>>());
        x.set_down(j.at("down").get<std::vector<std::string>>());
        x.set_left(j.at("left").get<std::vector<std::string>>());
        x.set_right(j.at("right").get<std::vector<std::string>>());
    }

    inline void to_json(json& j, const Move& x) {
        j = json::object();
        j["up"] = x.get_up();
        j["down"] = x.get_down();
        j["left"] = x.get_left();
        j["right"] = x.get_right();
    }

    inline void from_json(const json& j, Directions& x) {
        x.set_move(j.at("Move").get<Move>());
    }

    inline void to_json(json& j, const Directions& x) {
        j = json::object();
        j["Move"] = x.get_move();
    }

    inline void from_json(const json& j, Config& x) {
        x.set_actions(j.at("actions").get<Actions>());
        x.set_directions(j.at("directions").get<Directions>());
    }

    inline void to_json(json& j, const Config& x) {
        j = json::object();
        j["actions"] = x.get_actions();
        j["directions"] = x.get_directions();
    }
}
