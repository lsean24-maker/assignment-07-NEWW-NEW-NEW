#include "code.h"
#include <iostream>
using namespace std;

int main() {
    Team chiefs;
    chiefs.name = "Chiefs";

    Player qb{"Mahomes", PlayerPosition::QB, "Chiefs", "15", 95};
    Player rb1{"Pacheco", PlayerPosition::RB, "Chiefs", "10", 88};
    Player rb2{"Edwards-Helaire", PlayerPosition::RB, "Chiefs", "25", 80};
    Player wr1{"Brown", PlayerPosition::WR, "Chiefs", "11", 90};
    Player wr2{"Rice", PlayerPosition::WR, "Chiefs", "4", 85};
    Player te{"Kelce", PlayerPosition::TE, "Chiefs", "87", 97};

    chiefs.roster = {qb, rb1, rb2, wr1, wr2, te};

    Scoreboard sb;
    simulatePossession(chiefs, sb);
    displayTeamStats(chiefs, "Chiefs", "Patriots", sb);
}
