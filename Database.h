#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include <vector>

class Database {
public:
    // Singleton access
    static Database& instance();

    // Ensure games directory exists
    void init();

    // List game names (without .json extension)
    std::vector<std::string> listGames() const;

    // Save moves as a JSON-like file: {"name": "...", "moves":[ "...", ... ]}
    bool saveGame(const std::string& name,
                  const std::vector<std::string>& moves) const;

    // Load moves from a game file; returns false if not found / parse error
    bool loadGame(const std::string& name,
                  std::vector<std::string>& movesOut) const;

private:
    Database();
    std::string gamesDirectory;
};

#endif // DATABASE_H
