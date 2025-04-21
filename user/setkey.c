#include "user.h"

void vidi(int argc, char *argv[],int *key) {
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            printf("\nUse this program to set the current active key.\nAfter setting the key, you can use encr and deecr with that k.\nUsage:setkey[OPTION][KEY]\n");
            printf("Commad line optins: \n");
            printf("        -h, --help: Show help prompt.\n");
            printf("        -s, --secret: Entr the key via STDIN.Hide key when entering it\n");
            exit();
        }
        if (strcmp(argv[i], "-s") == 0 || strcmp(argv[i], "--secret") == 0) {
            printf("\n Ukucajte skriveni kljuc:");
               setecho(0);
               int uk=0;
               int flag =1;
               while(flag==1)
               {
                char c;
                read(0,&c,1);
                if(c==10)
                flag=0;
                else if(c<'0' || c>'9')
                {
                    printf("Mora da se ukuca broj! \n");
                    exit();
                }
                else 
                uk = uk*10+(c-'0');
               }
               *key = uk;
               setkey(*key);
               setecho(1);
               printf("\n");
                exit();
        }
        else {
            int valid = 1;
            for (int j = 0; argv[i][j]; j++) {
                if (argv[i][j] < '0' || argv[i][j] > '9') {
                    valid = 0;
                    break;
                }
            }
            if (valid) {
                *key = atoi(argv[i]);
                setkey(*key);
                exit();
            } else {
                printf("Lose si nesto brapo\n");
                exit();
            }
        }
    }
}
int
main(int argc, char *argv[])
{
    int key = 0;

    if (argc > 1) {
        vidi(argc, argv, &key);
    }
    exit();
}