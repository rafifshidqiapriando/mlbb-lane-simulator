#include "game.h"
#include <iostream>
#include <string>

namespace {
const std::string LANES[3] = {"Top", "Mid", "Bottom"};
}

// Membangun model lima simpul dan enam edge sesuai laporan Tahap 1.
void init(GameState& s) {
    createGraph(s.map);
    addVertex(s.map, {0, "B0", "Base sendiri", 0, 200});
    addVertex(s.map, {4, "B1", "Base lawan", 0, 200});

    for (int i = 0; i < 3; i++) {
        int id = i + 1;
        addVertex(s.map, {
            id, "T" + std::to_string(id) + " " + LANES[i],
            "Turret", id, 100
        });
        addEdge(s.map, 0, id);
        addEdge(s.map, id, 4);
        createQueue(s.antrean[i]);
    }
}

bool validLane(int lane) {
    return lane >= 1 && lane <= 3;
}

// Membuat data minion dengan ID berurutan dan posisi -1 (menunggu).
bool addMinion(GameState& s, int lane, int damage) {
    if (s.menang || !validLane(lane) || damage <= 0) {
        return false;
    }
    enqueue(s.antrean[lane - 1], {s.nextId++, lane, damage, -1});
    return true;
}

// Menghubungkan Queue dengan keadaan aktif pada Graph.
bool spawnMinion(GameState& s, int lane) {
    if (s.menang || !validLane(lane)) {
        return false;
    }

    int i = lane - 1;
    if (s.adaAktif[i] || !dequeue(s.antrean[i], s.aktif[i])) {
        return false;
    }

    s.aktif[i].posisi = 0; // Base sendiri (B0).
    s.adaAktif[i] = true;
    return true;
}

bool moveMinion(GameState& s, int lane) {
    if (s.menang || !validLane(lane)) {
        return false;
    }

    int i = lane - 1;
    if (!s.adaAktif[i]) {
        return false;
    }

    int posisi = s.aktif[i].posisi;

    // Tidak bisa bergerak dari B1 atau melewati turret yang masih aktif.
    if (posisi == 4 || (posisi == lane && s.map.vertex[posisi].hp > 0)) {
        return false;
    }

    int target = posisi == 0 ? lane : 4;
    if (!isAdjacent(s.map, posisi, target)) {
        return false;
    }

    s.aktif[i].posisi = target;
    return true;
}

bool checkVictory(GameState& s) {
    s.menang = s.map.vertex[4].hp == 0;
    return s.menang;
}

// Serangan hanya berlaku pada vertex lawan yang sedang ditempati.
bool attackTarget(GameState& s, int lane) {
    if (s.menang || !validLane(lane)) {
        return false;
    }

    int i = lane - 1;
    if (!s.adaAktif[i]) {
        return false;
    }

    int posisi = s.aktif[i].posisi;
    if ((posisi != lane && posisi != 4) || s.map.vertex[posisi].hp <= 0) {
        return false;
    }

    updateHP(s.map, posisi, s.aktif[i].damage);
    checkVictory(s);
    return true;
}

void status(const GameState& s) {
    printGraph(s.map);
    for (int i = 0; i < 3; i++) {
        std::cout << LANES[i] << ": ";
        if (s.adaAktif[i]) {
            std::cout << "M" << s.aktif[i].id
                      << " @ " << s.map.vertex[s.aktif[i].posisi].nama;
        } else {
            std::cout << "Tidak ada minion aktif";
        }
        std::cout << '\n';
    }
    std::cout << (s.menang ? "MENANG" : "Berlangsung") << '\n';
}

// Bebaskan semua node yang masih menunggu saat program selesai.
void cleanup(GameState& s) {
    Minion m{};
    for (int i = 0; i < 3; i++) {
        while (dequeue(s.antrean[i], m)) {
            // Dequeue sendiri sudah menghapus node.
        }
        s.adaAktif[i] = false;
    }
}
