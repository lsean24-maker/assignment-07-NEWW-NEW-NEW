#include "code.h"
#include <iostream>
#include <random>
#include <chrono>
using namespace std;

// ==================== observeBernoulli ====================
bool observeBernoulli(double p, int seed) {
    if (p < 0.0 || p > 1.0)
        throw runtime_error("Bernoulli parameter out of range");
    mt19937 rng(seed);
    bernoulli_distribution dist(p);
    return dist(rng);
}

// ==================== observeUniformInt ====================
int observeUniformInt(int minInclusive, int maxInclusive, int seed) {
    if (minInclusive > maxInclusive)
        throw runtime_error("Negative value not allowed");
    mt19937 rng(seed);
    uniform_int_distribution<int> dist(minInclusive, maxInclusive);
    return dist(rng);
}

// ==================== calcPlayProb ====================
double calcPlayProb(Team& team, Play play) {
    double r_passing = 0.0;
    double r_rushing = 0.0;
    int count_pass = 0, count_rush = 0;

    for (auto& p : team.roster) {
        if (p.position == PlayerPosition::QB ||
            p.position == PlayerPosition::WR ||
            p.position == PlayerPosition::TE) {
            r_passing += p.rating;
            count_pass++;
        }
        if (p.position == PlayerPosition::QB ||
            p.position == PlayerPosition::RB) {
            r_rushing += p.rating;
            count_rush++;
        }
    }

    if (count_pass > 0) r_passing /= count_pass;
    if (count_rush > 0) r_rushing /= count_rush;

    double sum = r_passing + r_rushing;
    if (sum == 0) return (play == Play::PASSING) ? 0.5 : 0.5;

    double p_play = (play == Play::PASSING)
                        ? (r_passing / sum)
                        : (r_rushing / sum);
    return p_play;
}

// ==================== getQB ====================
Player& getQB(Team& team) {
    for (auto& p : team.roster)
        if (p.position == PlayerPosition::QB) return p;
    throw runtime_error("No QB found");
}

// ==================== getPlayer ====================
Player& getPlayer(Team& team, Play play, int seed) {
    vector<int> eligible;
    for (int i = 0; i < (int)team.roster.size(); ++i) {
        PlayerPosition pos = team.roster[i].position;
        if (play == Play::PASSING) {
            if (pos == PlayerPosition::WR || pos == PlayerPosition::TE)
                eligible.push_back(i);
        } else {
            if (pos == PlayerPosition::RB || pos == PlayerPosition::QB)
                eligible.push_back(i);
        }
    }
    if (eligible.empty())
        throw runtime_error("No eligible player found");
    int index = observeUniformInt(0, (int)eligible.size() - 1, seed);
    return team.roster[eligible[index]];
}

// ==================== execPassingPlay ====================
bool execPassingPlay(Team& team, Player& qb, Player& receiverOrTE,
                     Scoreboard& sb, int seed) {
    double p_pass = (qb.rating + receiverOrTE.rating) / 300.0;
    bool success = observeBernoulli(p_pass, seed);

    qb.game_stats.num_pass_attempts++;
    receiverOrTE.game_stats.num_pass_attempts++;

    if (success) {
        qb.game_stats.num_pass_completions++;
        receiverOrTE.game_stats.num_pass_completions++;
        int yards = observeUniformInt(5, 30, seed);
        qb.game_stats.yards_passing += yards;
        receiverOrTE.game_stats.yards_passing += yards;
        sb.yards_to_go -= yards;
        if (sb.yards_to_go <= 0) {
            qb.game_stats.num_touchdowns++;
            receiverOrTE.game_stats.num_touchdowns++;
            sb.home_score += 6;
        }
        return true;
    }
    return false;
}

// ==================== execRushingPlay ====================
bool execRushingPlay(Team& team, Player& qb, Player& rusher,
                     Scoreboard& sb, int seed) {
    double p_run = (qb.rating + rusher.rating) / 300.0;
    bool success = observeBernoulli(p_run, seed);

    rusher.game_stats.num_rush_attempts++;

    if (success) {
        int yards = observeUniformInt(1, 5, seed);
        rusher.game_stats.yards_rushing += yards;
        sb.yards_to_go -= yards;
        if (sb.yards_to_go <= 0) {
            rusher.game_stats.num_touchdowns++;
            sb.home_score += 6;
        }
        return true;
    }
    return false;
}

// ==================== displayScoreboard ====================
void displayScoreboard(const string& home, const string& away,
                       const Scoreboard& sb) {
    cout << home << ": " << sb.home_score
         << " - " << away << ": " << sb.away_score << endl;
}

// ==================== displayTeamStats ====================
void displayTeamStats(const Team& team, const string& home,
                      const string& away, const Scoreboard& sb) {
    cout << "\nFinal score:\n";
    cout << home << ": " << sb.home_score << " - "
         << away << ": " << sb.away_score << endl;
    cout << "\nGame statistics of " << home << " players:\n";
    for (const auto& p : team.roster) {
        cout << p.name << " contributed to touchdown(s).\n";
    }
}

// ==================== simulatePossession ====================
void simulatePossession(Team& team, Scoreboard& sb) {
    int seed = static_cast<int>(
        chrono::steady_clock::now().time_since_epoch().count());
    sb.current_down = 1;
    sb.yards_to_go = 10;

    Player& qb = getQB(team);

    while (sb.current_down <= 4 && sb.yards_to_go > 0) {
        double p_pass = calcPlayProb(team, Play::PASSING);
        bool doPass = observeBernoulli(p_pass, seed + sb.current_down);
        bool success = false;

        if (doPass) {
            Player& rec = getPlayer(team, Play::PASSING, seed + 10);
            success = execPassingPlay(team, qb, rec, sb, seed + 20);
        } else {
            Player& run = getPlayer(team, Play::RUSHING, seed + 30);
            success = execRushingPlay(team, qb, run, sb, seed + 40);
        }

        if (!success) sb.current_down++;
        if (sb.yards_to_go <= 0) break;
    }
}
