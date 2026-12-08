## Rancangan Program

## Rancangan Pseudocode

### Algoritma Penambahan Data Mahasiswa/Siswa
``` bash 
BEGIN
    INPUT NoIdentitas
    WHILE panjang(NoIdentitas) != 7 DO
        OUTPUT "NIM/NISN salah! Harus 10 digit. Masukkan NIM/NISN lagi: "
        INPUT NoIdentitas
    ENDWHILE

    OUTPUT "Masukkan Nama Lengkap"
    INPUT Nama
    WHILE Nama == "" OR NULL DO
        OUTPUT "Nama wajib diisi. Masukkan Nama Lengkap: "
        INPUT Nama
    ENDWHILE
    
    INPUT Password
    WHILE Password == "" OR NULL DO
        OUTPUT "Password wajib diisi. Masukkan Password: "
        INPUT Password
    ENDWHILE

    SET Role = "Member"

    OUTPUT "Pendaftaran akun berhasil untuk ", Nama

    SIMPAN(NoIdentitas, Nama, Password, Role)
END
```

### Algoritma Penambahan Data Tugas
``` bash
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
    WHILE DeadlineTugas == "" OR NULL OR DeadlineTugas <= NOW() DO
        IF DeadlineTugas == "" THEN
            OUTPUT "Error: waktu deadline tugas wajib diisi!"
        ELSE IF DeadlineTugas <= NOW() THEN
            OUTPUT "Error: Waktu deadline tidak boleh sebelum waktu saat ini!"
        ENDIF

        OUTPUT "Deadline Tugas Wajib diisi. Masukkan Deadline Tugas: "
        INPUT DeadlineTugas
    ENDWHILE
END
```

### Algoritma Autentikasi Login
```bash
BEGIN LOGIN
    SET statusLogin = FALSE

    WHILE statusLogin == FALSE DO
        OUTPUT "Masukkan Nomor Identitas: "
        INPUT noIdentitas

        OUTPUT "Masukkan Password"
        INPUT Password

        IF noIdentitas == "" OR Password == "" THEN
            OUTPUT "NIM/NISN dan Password wajib diisi"
        ELSE 
            SET dataPengguna = CARI_PENGGUNA(noIdentitas dan Password)

            IF dataPengguna == NULL THEN
                OUTPUT "Login gagal! Nomor Identitas atau Password salah. Silahkan coba lagi."
            ELSE
                SET statusLogin = TRUE
                SET sessionPengguna = dataPengguna
            ENDIF
        ENDIF
    ENDWHILE

    OUTPUT "Berhasil Login, Silahkan Masuk ", sesiPengguna.Nama

    IF sesiPengguna.Role == "ADMIN" THEN
        OUTPUT "Mengarahkan ke terminal admin... "
        REDIRECT to dashboard admin
        OUTPUT "Selamat datang, ", Nama
    ELSE IF sesiPengguna.Role == "MEMBER" THEN
        OUTPUT "Mengarahkan ke terminal member... "
        REDIRECT to halaman member
        OUTPUT "Selamat datang, ", Nama
    ENDIF
END
```

### Algoritma Function Cari Pengguna
 