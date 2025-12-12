#include "Database.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>

namespace fs = std::filesystem;

Database::Database()
    : gamesDirectory("games")
{
}

Database& Database::instance() {
    static Database db;
    return db;
}

void Database::init() {
    try {
        if (!fs::exists(gamesDirectory)) {
            fs::create_directories(gamesDirectory);
        }
    } catch (const std::exception& e) {
        std::cerr << "Error creating games directory: " << e.what() << "\n";
    }
}

std::vector<std::string> Database::listGames() const {
    std::vector<std::string> names;
    try {
        if (!fs::exists(gamesDirectory)) return names;

        for (const auto& entry : fs::directory_iterator(gamesDirectory)) {
            if (entry.is_regular_file()) {
                auto path = entry.path();
                if (path.extension() == ".json") {
                    names.push_back(path.stem().string());
                }
            }
        }
        std::sort(names.begin(), names.end());
    } catch (const std::exception& e) {
        std::cerr << "Error listing games: " << e.what() << "\n";
    }
    return names;
}

bool Database::saveGame(const std::string& name,
                        const std::vector<std::string>& moves) const
{
    if (name.empty()) return false;

    fs::path filePath = fs::path(gamesDirectory) / (name + ".json");
    std::ofstream out(filePath);
    if (!out) {
        std::cerr << "Could not open file for writing: " << filePath << "\n";
        return false;
    }

    out << "{\n";
    out << "  \"name\": \"" << name << "\",\n";
    out << "  \"moves\": [\n";

    for (size_t i = 0; i < moves.size(); ++i) {
        out << "    \"" << moves[i] << "\"";
        if (i + 1 < moves.size()) out << ",";
        out << "\n";
    }

    out << "  ]\n";
    out << "}\n";

    return true;
}

bool Database::loadGame(const std::string& name,
                        std::vector<std::string>& movesOut) const
{
    movesOut.clear();

    fs::path filePath = fs::path(gamesDirectory) / (name + ".json");
    std::ifstream in(filePath);
    if (!in) {
        std::cerr << "Could not open game file: " << filePath << "\n";
        return false;
    }

    std::stringstream buffer;
    buffer << in.rdbuf();
    std::string content = buffer.str();

    // Very simple parsing: find the [ ... ] block and split on commas
    auto start = content.find('[');
    auto end = content.find(']');
    if (start == std::string::npos || end == std::string::npos || end <= start) {
        std::cerr << "Invalid game file format.\n";
        return false;
    }

    std::string movesBlock = content.substr(start + 1, end - start - 1);

    std::stringstream ss(movesBlock);
    std::string token;
    while (std::getline(ss, token, ',')) {
        // trim spaces
        token.erase(0, token.find_first_not_of(" \t\n\r"));
        token.erase(token.find_last_not_of(" \t\n\r") + 1);

        // remove surrounding quotes if present
        if (!token.empty() && token.front() == '"') token.erase(0, 1);
        if (!token.empty() && token.back() == '"') token.pop_back();

        if (!token.empty()) {
            movesOut.push_back(token);
        }
    }

    return !movesOut.empty();
}
