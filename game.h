#ifndef MLBB_GAME_H
#define MLBB_GAME_H

#include "graph.h"
#include "queue.h"

// Satu Graph bersama, satu Queue dan satu slot aktif per lane.
struct GameState {
    Graph map;
    Queue antrean[3];
    Minion aktif[3]{};
    bool adaAktif[3]{};
    bool menang = false;
    int nextId = 1;
};

void init(GameState& s);
bool validLane(int lane);
bool addMinion(GameState& s, int lane, int damage);
bool spawnMinion(GameState& s, int lane);
bool moveMinion(GameState& s, int lane);
bool attackTarget(GameState& s, int lane);
bool checkVictory(GameState& s);
void status(const GameState& s);
void cleanup(GameState& s);

#endif
