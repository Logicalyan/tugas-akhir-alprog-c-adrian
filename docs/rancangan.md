## Rancangan Program

## Rancangan Pseudocode

Algoritma Penambahan Data Mahasiswa/Siswa
BEGIN
    INPUT NIM atau NISN
    WHILE panjang(NIM) != 10 DO
        OUTPUT "NIM salah! Harus 10 digit. Masukkan NIM lagi:"
        INPUT NIM
    ENDWHILE

    OUTPUT "Masukkan Nama Lengkap"
    INPUT Nama
    OUTPUT "Pendaftaran berhasil untuk ", Nama
END

Algoritma Penambahan Data Tugas
BEGIN
    OUTPUT "Masukkan Nama Tugas (wajib diisi!):"
    INPUT NamaTugas
    WHILE NamaTugas == "" OR NULL DO
        OUTPUT "Nama Tugas Wajib diisi. Masukkan Nama Tugas: "
        INPUT Nama
    ENDWHILE

    OUTPUT "Masukkan Deskripsi Tugas (wajib diisi!): "
    INPUT DeskripsiTugas
    WHILE DeskripsiTugas == "" OR NULL DO
        OUTPUT "Deskripsi Tugas Wajib diisi. Masukkan Deskripsi Tugas: "
        INPUT DeskripsiTugas
    ENDWHILE

    OUTPUT "Masukkan Deadline Tugas (wajib diisi!): "
    INPUT DeadlineTugas
    WHILE DeadlineTugas == "" OR NULL OR DeadlineTugas DO 
        OUTPUT "Deadline Tugas Wajib diisi. Masukkan Deskripsi Tugas: "
        INPUT DeadlineTugas
    ENDWHILE
