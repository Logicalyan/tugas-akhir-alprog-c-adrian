#ifndef PENGGUNA_H
#define PENGGUNA_H

typedef enum {
    ADMIN,
    MEMBER
} Role;

typedef struct User {
    int id;
    int noIdentitas;
    char nama[50];
    char password[50];
    Role role;
} Pengguna;

#endif