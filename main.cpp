#include "game.h"
#include "test.h"
#include <iostream>
#include <sstream>
#include <string>

namespace {

// Memvalidasi satu baris input sebagai satu bilangan bulat.
bool readInt(const std::string& prompt, int& nilai) {
    std::cout << prompt;
    std::string baris;
    if (!std::getline(std::cin, baris)) {
        return false;
    }

    std::istringstream ss(baris);
    char ekstra;
    return (ss >> nilai) && !(ss >> ekstra);
}

void printMenu() {
    std::cout << "\n=== MOBILE LEGENDS: LANE SIMULATOR ===\n"
              << "1. Peta dan status turret\n"
              << "2. Tambahkan minion\n"
              << "3. Antrean minion\n"
              << "4. Spawn minion\n"
              << "5. Gerakkan minion\n"
              << "6. Serang target\n"
              << "7. Status pertandingan\n"
              << "0. Keluar\n";
}
} // namespace

int main(int argc, char** argv) {
    if (argc > 1 && std::string(argv[1]) == "--test") {
        return selfTest();
    }

    GameState s;
    init(s);

    // Menu berulang hingga pengguna keluar atau base lawan hancur.
    while (!s.menang) {
        printMenu();
        int pilihan, lane, damage;

        if (!readInt("Pilihan: ", pilihan)) {
            if (std::cin.eof()) {
                break;
            }
            std::cout << "Input tidak valid\n";
            continue;
        }

        if (pilihan == 0) {
            break;
        }
        if (pilihan == 1) {
            printGraph(s.map);
            continue;
        }
        if (pilihan == 7) {
            status(s);
            continue;
        }
        if (pilihan < 2 || pilihan > 6) {
            std::cout << "Pilihan tidak valid\n";
            continue;
        }

        if (!readInt("Lane (1 Top, 2 Mid, 3 Bottom): ", lane) ||
            !validLane(lane)) {
            std::cout << "Lane tidak valid\n";
            continue;
        }

        bool berhasil = false;
        switch (pilihan) {
            case 2:
                if (!readInt("Damage: ", damage)) {
                    std::cout << "Damage tidak valid\n";
                    continue;
                }
                berhasil = addMinion(s, lane, damage);
                break;
            case 3:
                printQueue(s.antrean[lane - 1]);
                continue;
            case 4:
                berhasil = spawnMinion(s, lane);
                break;
            case 5:
                berhasil = moveMinion(s, lane);
                break;
            case 6:
                berhasil = attackTarget(s, lane);
                break;
        }

        std::cout << (berhasil ? "Aksi berhasil" : "Aksi ditolak") << '\n';
        if (berhasil) {
            status(s);
        }
    }

    if (s.menang) {
        std::cout << "Base lawan hancur. Kemenangan!\n";
    }
    cleanup(s);
    return 0;
}
