# Overworld Encounters untuk Ultra Moon Expansion 1.42

Plugin 3GX ini menambahkan Pokémon liar yang terlihat di rumput pada **Pokémon Ultra Moon USA v1.0** (`00040000001B5100`) dengan **USUM Expansion 1.42** dan **Dynamic Randomizer v0.2**. Build pengembangan ini memakai model, data spesies, dan battle dari game milik pemain.

## Instalasi di Azahar

1. Pastikan Expansion 1.42 untuk Ultra Moon sudah terpasang. Di direktori pengguna Azahar, `load/mods/00040000001B5100/romfs/` berisi overlay Expansion dan `load/mods/00040000001B5100/exefs/code.bin` memakai hasil Dynamic Randomizer v0.2. SHA-256 executable target adalah `b84c9c0c4b0f1f07e364c0789c3149eb6ce5f98ed3447bcf808f259773db5825`.
2. Tutup game. Ekstrak folder `luma` dari ZIP instalasi ke **SDMC Azahar**. Hasilnya harus `sdmc/luma/plugins/00040000001B5100/OverworldEncounters.3gx`.
3. Aktifkan **3GX Plugin Loader** di pengaturan sistem Azahar. Boot game dari awal. Tekan **SELECT**, pilih **Overworld encounters: OFF** untuk mengaktifkan spawn, lalu berjalan di rumput. File `owe_log.txt` di sebelah plugin mencatat hasil pemeriksaan kompatibilitas.
4. Untuk kembali ke encounter Dynamic Randomizer, pilih **Overworld encounters: ON** untuk mematikannya. Untuk mencopot plugin, tutup game lalu pindahkan file `OverworldEncounters.3gx` keluar dari folder judul.

### Following Pokémon

Paket `ultra_moon_1e982.zip` berisi `Gen7FieldFollower.3gx` untuk judul yang sama. Azahar memuat satu file 3GX per game. Simpan plugin yang ingin dinonaktifkan di luar folder judul. Build ini menyertakan pengikut tim dalam plugin encounter. Pilih **Party follower: ON** dan **Model limit: 2** atau **3**. Pokémon pertama di tim yang bukan Egg mengikuti jejak pemain. Implementasi ini memakai identitas model dari party dan berbagi slot dengan Pokémon liar. Fitur tambahan dari plugin mandiri seperti riding dan menu follower aslinya tidak termasuk. [Source dan lisensi Aqua](https://github.com/Aqua-0/Gen-VII-Follower-Pokemon/tree/354a1e1809c400dc1387d70eb7d22b0d44bbca45). [Pemilihan plugin dalam Azahar](https://github.com/azahar-emu/azahar/blob/2127.1/src/core/hle/service/plgldr/plgldr.cpp)

## Perilaku spawn

- Pool default mencakup 1.024 spesies bentuk dasar dari Gen 1–9, termasuk Pokémon asal Galar dan Paldea. Pool mengikuti ID v0.2, yaitu 1–1023 dan 1025. Terapagos (#1024) dilewati. Bentuk regional alternatif belum masuk pool. Opsi **Species pool: 1-807** membatasi spawn baru ke ID awal.
- Spesies dipilih ketika Pokémon muncul. Tabel rumput lokal menentukan rentang level. Saat disentuh, game memakai spesies, bentuk, level, dan status shiny spawn. Slot spesies pk3DS boleh kosong. Plugin memasok sepuluh pilihan sementara untuk battle itu, sehingga tabel area tetap utuh.
- Spawn liar dimulai setelah cerita membuka encounter liar. Follower bisa tampil lebih awal. Jika Pokémon Search sedang menawarkan encounter khusus di petak tersebut, game tetap menangani encounter itu.
- Default memakai dua slot model 3D untuk satu follower dan satu Pokémon liar, dengan suara Pokémon dimatikan. Batas satu slot memprioritaskan Pokémon liar. Tiga slot tersedia jika memori game mencukupi.
- Mode 2D opsional membutuhkan `owe_icons.bin` di samping plugin. Buat dari RomFS Expansion sendiri dengan `python tools/make_icons.py "path/to/romfs/a/0/6/2" owe_icons.bin`. Mode 3D langsung memakai arsip model game.

## Verifikasi

Pemeriksaan offline mencocokkan 43 lokasi di executable, 16 lokasi di FieldRo, relokasi stub loader, dua bagian patch v0.2, syarat encounter dari cerita dan Pokémon Search, serta lima rangkaian instruksi untuk pemilihan slot dan pembuatan Pokémon battle. Sebanyak 35 lokasi executable bertepatan dengan ekspor bernama dari `static.crs`. Audit RomFS memeriksa rekaman personal dan header komponen model untuk 1.025 spesies serta mendekode 1.508 ikon. Uji pool mencakup seluruh indeks dan batas di luar rentang.

Uji C++ mencakup lawan pertama setelah randomisasi ulang, lawan tambahan, kondisi shiny dan biasa, serta pergerakan follower. Azahar Windows 2127.1 memuat plugin dengan overlay v0.2 dan membaca 1.508 ikon dari file opsional. Pada profil uji terpisah, executable Expansion tanpa v0.2 memicu penolakan sebelum pemasangan hook.

Kecocokan visual saat battle, perilaku follower, animasi, pergantian area, FPS, serta pemakaian memori pada **POCO F5 / Android 15** masih memerlukan pengujian di perangkat. Jika pelepasan sebuah model macet, log mencatat kondisi tersebut. Plugin mempertahankan blok yang masih digunakan dan menghentikan alokasi 3D baru sampai game ditutup.

## Build dan pemeriksaan lokal

Build membutuhkan devkitARM, libctru, Git, Bash, dan Python 3. Framework dibangun dari commit yang dipin di `scripts/get_ctrpf.sh`.

```sh
c++ -std=c++17 -fsyntax-only tests/expansion_species.cpp tests/encounter_identity.cpp tests/search_encounter.cpp
c++ -std=c++17 tests/follower_trail.cpp -o /tmp/owe-follower-test && /tmp/owe-follower-test
bash scripts/get_ctrpf.sh
bash plugin/build.sh
python3 tools/package_expansion.py
```

Dengan salinan game milik sendiri, kedua pemeriksaan berikut membaca data secara lokal.

```sh
python3 tools/verify_expansion.py /path/to/v02/exefs/code.bin /path/to/extracted/romfs
python3 tools/check_expansion_assets.py /path/to/UltraMoon_Expansion/romfs
```

GitHub Actions membangun paket pada branch `dev/**` dan menyediakan ZIP sebagai artifact. Paket berisi plugin, petunjuk, lisensi, dan checksum. Proyek awal dan dokumentasi arsitekturnya berasal dari [PU-OverworldEncounters](https://github.com/faathark-ctrl/PU-OverworldEncounters). Catatan `docs/DESIGN.md` dan `docs/RE_NOTES.md` menjelaskan implementasi awal v1.2. Kode plugin memakai [lisensi MIT](LICENSE). [CTRPluginFramework](https://gitlab.com/thepixellizeross/ctrpluginframework) menggunakan lisensinya sendiri.
