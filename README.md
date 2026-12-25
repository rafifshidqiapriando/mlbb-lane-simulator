# MLBB Lane Simulator - Versi Modular

Tugas Besar Struktur Data | Kelompok 1 | S1 Sains Data, Universitas Telkom
- Indra Pradipta Eka Putra (103052300117)
- Rafif Shidqi Apriando (103052300104)

Implementasi referensi berbantuan AI yang dipecah menjadi modul agar mudah dipahami. Kelompok perlu meninjau dan menyesuaikan kode sesuai pekerjaan aktual dan ketentuan akademik. Aturan simulasi, nama fungsi utama, menu, dan 12 tes dari versi awal dipertahankan.

## Struktur file

| File | Peran |
|---|---|
| main.cpp | Menu, validasi input, dan loop program |
| graph.h / graph.cpp | Tipe data Graph dan operasi primitif |
| queue.h / queue.cpp | Minion, NodeMinion, Queue dan operasi FIFO |
| game.h / game.cpp | GameState dan fungsi mekanik |
| test.h / test.cpp | Deklarasi dan implementasi 12 pengujian |
| build.bat | Perintah kompilasi Windows |
| test_results.txt | Hasil tes aktual versi modular |
| demo_output.txt | Keluaran demo Top Lane |
| regression_results.txt | Hasil perbandingan dengan versi lama |

## Cara menjalankan (Windows 11 + VS Code)

Ekstrak ZIP ke folder baru, buka folder yang berisi main.cpp di VS Code, pilih Terminal > New Terminal (PowerShell), lalu pastikan g++ terpasang dan tersedia di PATH.

```powershell
g++ --version
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp graph.cpp queue.cpp game.cpp test.cpp -o simulator.exe
.\simulator.exe
```

Alternatif kompilasi: `.\build.bat` lalu `.\simulator.exe`.
Jika g++ tidak ditemukan, instal compiler MSYS2 UCRT64 dan tambahkan folder bin ke PATH sesuai guideline sebelumnya. Ekstensi C/C++ VS Code bukan compiler.

Jangan compile main.cpp saja; main.cpp memanggil fungsi yang didefinisikan dalam modul lain. Header .h tidak perlu dikompilasi secara terpisah.

Linux/macOS (compiler C++17 tersedia):

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp graph.cpp queue.cpp game.cpp test.cpp -o simulator
./simulator
```

## Uji otomatis

```powershell
.\simulator.exe --test
```

Target 12/12 lulus. Ambil screenshot hasil aktual setelah menjalankannya di laptop.

## Menu dan skenario demo

| Menu | Fungsi |
|---|---|
| 1 | Peta dan status turret |
| 2 | Tambahkan minion (lane lalu damage) |
| 3 | Antrean minion (lane) |
| 4 | Spawn minion (lane) |
| 5 | Gerakkan minion (lane) |
| 6 | Serang target (lane) |
| 7 | Status pertandingan |
| 0 | Keluar |

Lane 1 Top, 2 Mid, 3 Bottom. Setiap angka di bawah dimasukkan secara terpisah dengan Enter.
1. Tambahkan M1: 2, 1, 50.
2. Tambahkan M2: 2, 1, 75.
3. Lihat antrean: 3, 1. M1 di depan M2.
4. Spawn: 4, 1. M1 aktif; lihat antrean dengan 3, 1 untuk melihat M2.
5. Gerak: 5, 1. M1 berada di T1.
6. Serang T1: 6, 1 sebanyak dua kali (HP 100 -> 50 -> 0).
7. Gerak ke B1: 5, 1.
8. Serang B1: 6, 1 sebanyak empat kali (HP 200 -> 150 -> 100 -> 50 -> 0).
9. Program menampilkan kemenangan dan berakhir.

## Struktur data dan batasan

Graph berarah lima vertex dan enam edge, adjacency matrix 5x5; Queue linked list manual tiga buah, satu per lane. Enqueue/dequeue O(1); traversal antrean O(n); isAdjacent O(1); printGraph O(V^2). Tidak menggunakan container pengganti ADT. Turret 100 HP, base 200 HP, damage positif. Satu minion aktif per lane sampai akhir, sehingga antrean berikutnya tertahan; ini konsisten dengan laporan final. Tidak ada serangan balik, hero, GUI, atau database.

## Hubungan antar modul

main.cpp memanggil fungsi pada game.cpp dan test.cpp. game.cpp mengintegrasikan Graph dan Queue: spawnMinion menggunakan dequeue, moveMinion menggunakan isAdjacent, attackTarget menggunakan updateHP dan checkVictory. cleanup mengosongkan antrean dengan dequeue. Header menyatakan kontrak fungsi (deklarasi); file .cpp berisi implementasi.

## GitHub dan laporan

Unggah file sumber, README dan hasil uji, bukan executable. Jangan membuat riwayat commit palsu. Commit dan push perubahan nyata ke repository kelompok. Kode lama tidak otomatis diganti di GitHub oleh paket ini. Pada laporan subbab 5.1, sesuaikan perintah kompilasi agar melibatkan lima file .cpp dan tambahkan keterangan pembagian modul; substansi mekanik dan 12 skenario tetap sama. Dokumentasikan penggunaan AI sesuai instruksi dosen.
