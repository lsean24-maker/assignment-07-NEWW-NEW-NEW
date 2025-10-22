#pragma once
#include <string>
#include <vector>
#include <stdexcept>

// ===== ENUMS =====
enum class PlayerPosition { QB, RB, WR, TE, NUM_POSITIONS };
enum class Play { PASSING, RUSHING, NUM_PLAYS };

// ===== STRUCTS =====
struct PlayerStats {
    int num_pass_attempts;
    int num_pass_completions;
    int num_rush_attempts;
    int num_touchdowns;
    int yards_passing;
    int yards_rushing;
};

struct Player {
    std::string name;
    PlayerPosition position;
    std::string team;
    std::string jersey_number;
    int rating;
    PlayerStats game_stats;
};

struct Team {
    std::string name;
    std::vector<Player> roster;
};

struct Scoreboard {
    int home_score;
    int away_score;
    int current_down;
    int yards_to_go;
};

// ===== FUNCTION PROTOTYPES =====
bool observeBernoulli(double p, int seed);
int observeUniformInt(int minInclusive, int maxInclusive, int seed);

double calcPlayProb(Team& team, Play play);
Player& getQB(Team& team);
Player& getPlayer(Team& team, Play play, int seed);

bool execPassingPlay(Team& team, Player& qb, Player& receiverOrTE,
                     Scoreboard& scoreboard, int seed);
bool execRushingPlay(Team& team, Player& qb, Player& rusher,
                     Scoreboard& scoreboard, int seed);

void displayScoreboard(const std::string& home, const std::string& away,
                       const Scoreboard& scoreboard);
void displayTeamStats(const Team& team, const std::string& home,
                      const std::string& away, const Scoreboard& scoreboard);

void simulatePossession(Team& team, Scoreboard& scoreboard);
