#include "test.h"
#include "game.h"
#include <iostream>
#include <string>

// Dua belas skenario yang sama dengan laporan Tahap 2.
// Dijalankan berurutan pada satu GameState melalui opsi --test.
int selfTest() {
    GameState s;
    init(s);

    int lulus = 0;
    auto test = [&](bool ok, const std::string& nama) {
        std::cout << (ok ? "PASS " : "FAIL ") << nama << '\n';
        if (ok) {
            lulus++;
        }
    };

    // 1. Antrean kosong tidak dapat di-spawn.
    test(!spawnMinion(s, 1), "Spawn kosong ditolak");

    // 2. M1 masuk dahulu, maka M1 keluar dahulu.
    test(addMinion(s, 1, 50) && addMinion(s, 1, 75) &&
         spawnMinion(s, 1) && s.aktif[0].id == 1 &&
         s.antrean[0].front != nullptr &&
         s.antrean[0].front->info.id == 2, "FIFO");

    // 3. Slot terisi: penolakan tidak boleh membuang M2.
    test(!spawnMinion(s, 1) && s.antrean[0].front != nullptr &&
         s.antrean[0].front->info.id == 2, "Slot aktif menolak spawn");

    // 4-6. Validasi posisi dan edge.
    test(!attackTarget(s, 1), "Serang B0 ditolak");
    test(moveMinion(s, 1) && s.aktif[0].posisi == 1,
         "Perpindahan sesuai edge");
    test(!moveMinion(s, 1), "Turret aktif menghalangi");

    // 7-8. Turret dengan 100 HP membutuhkan dua serangan 50.
    test(attackTarget(s, 1) && s.map.vertex[1].hp == 50,
         "HP turret berkurang");
    test(attackTarget(s, 1) && s.map.vertex[1].hp == 0 &&
         moveMinion(s, 1) && s.aktif[0].posisi == 4,
         "Turret hancur, akses B1");

    // 9. Damage melebihi HP dan pengambilan node terakhir.
    test(addMinion(s, 2, 150) && spawnMinion(s, 2) &&
         moveMinion(s, 2) && attackTarget(s, 2) &&
         s.map.vertex[2].hp == 0 && s.antrean[1].rear == nullptr,
         "Overkill dan rear kosong");

    // 10. Lane dan damage di luar domain tidak valid.
    test(!addMinion(s, 4, 50) && !addMinion(s, 3, 0),
         "Validasi input domain");

    // 11. Dua lane menyerang vertex base yang sama.
    test(moveMinion(s, 2) && attackTarget(s, 2) &&
         attackTarget(s, 1) && s.menang && s.map.vertex[4].hp == 0,
         "Base bersama dan kemenangan");

    // 12. Aksi permainan tidak diterima setelah menang.
    test(!moveMinion(s, 2) && !addMinion(s, 3, 50) &&
         !attackTarget(s, 1), "Aksi setelah menang ditolak");

    cleanup(s);
    std::cout << lulus << "/12 lulus\n";
    return lulus == 12 ? 0 : 1;
}
