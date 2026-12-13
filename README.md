# MLBB Lane Simulator
Implementasi referensi berbantuan AI berdasarkan rancangan Kelompok 1 (Indra Pradipta Eka Putra, 103052300117; Rafif Shidqi Apriando, 103052300104). Perlu ditinjau dan disesuaikan oleh kelompok sebelum pengumpulan.

Simulasi console C++17: peta dan HP turret/base, enqueue, tampilkan antrean, spawn, gerak, serangan, status, kemenangan. Graph berarah adjacency matrix 5x5; tiga Queue linked list manual, satu slot aktif per lane. Tidak memakai STL container untuk ADT.

Kompilasi: `g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o simulator`
Jalankan: `./simulator` (Windows: `simulator.exe`). Uji otomatis: `./simulator --test`.

Aturan: turret 100 HP, base 200 HP, damage input positif. Minion aktif bertahan sampai simulasi berakhir; antrean berikutnya tidak dapat spawn selama slot terisi. Tidak ada serangan balik, hero, atau database.

Riwayat commit: buat commit yang mencerminkan pekerjaan nyata kelompok; tidak ada riwayat GitHub yang diklaim di paket ini.
