#include "user.h"
#include <kernel/types.h>
#include <kernel/fs.h>
#include <kernel/stat.h>

void sve()
{
    int fd;
    struct dirent de;
    struct stat st;
    
    if ((fd = open(".", 0)) < 0)
        exit();
    
    while (read(fd, &de, sizeof(de)) == sizeof(de))
    {
        if (de.inum == 0)
            continue;
        char path[128];
        int i = 0;
        path[i++] = '.';
        path[i++] = '/';
        for (int j = 0; de.name[j] != 0 && i < sizeof(path) - 1; j++)
            path[i++] = de.name[j];
        path[i] = 0;

        if (stat(path, &st) < 0 || st.type == T_DIR)
            {
                printf("Didnt decrypt file :%s \n", de.name);
                continue;
            }
        int broj = open(path, 0);
        if (broj < 0)
            continue;
           
        int rez = decr(broj);
        if (rez == -4)
            printf("Ne postojeci fajl\n");
        else if (rez == -1)
            printf("Fali kljuc\n");
        else if (rez == -2)
            printf("Ne mogu T_DEV fajlovi\n");
        else if (rez == -3)
        printf("Already encrypted file %s \n",de.name);
        else printf("Decrypted file: %s \n", de.name);
    }

    close(fd);
    exit();
}


void vidi(int argc, char *argv[],int *fd) {
    char* name;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            printf("\nUse this program to decrypt one or more files with a given key\n");
            printf("Usage: decr [OPTION] \n \n");
            printf("Commad line optins: \n");
            printf("        -h, --help: Show help prompt.\n");
            printf("        -a, --all: Decrypt all files in current directory\n");
        }
        if (strcmp(argv[i], "-a") == 0 || strcmp(argv[i], "--decrypt-all") == 0) {
            sve();
        }
        else {
            name = argv[i]; 
            i++;}
    }
    *fd = open(name,0);
    int rez = decr(*fd);
    if(rez==-4)
    printf("Ne postojeci fajl\n");
    else if (rez==-1)
    printf("Fali kljuc\n");
    else if(rez==-2)
    printf("Ne mogu T_DEV fajlovi\n");
    else if (rez == -5)
    printf("Ne mogu T_DIR fajlovi\n");
    else if(rez ==-3)
    printf("Nije enkriptovan \n");
    exit();
}
int
main(int argc, char *argv[])
{
    int fd;
    if (argc > 1) {
        vidi(argc, argv, &fd);
    }
    exit();
}