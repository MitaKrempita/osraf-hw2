#include "user.h"

void vidi(int argc, char *argv[],int *count, char **name) {
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            printf("\nUse this program to create a big file filled with a-z characters.\nDefault filename: long.txt\nDefault blocks: 150\n");
            printf("Usage: blockwriter [OPTION] \n \n");
            printf("Commad line optins: \n");
            printf("        -h, --help: Show help prompt.\n");
            printf("        -b, --blocks: Number of blocks to write\n");
            printf("        -o, --output-file: Set output filename.\n");
            exit();
        }
        if (strcmp(argv[i], "-b") == 0 || strcmp(argv[i], "--blocks") == 0) {
            if (i + 1 < argc && argv[i + 1][0] != '-') {
                *count = atoi(argv[i + 1]); 
                i++; 
            }
            else {
                printf("Error: Odluci se\n");
                exit();
            }
            if(!*count)
            {
                printf("Broj ne karakter\n");
            }
            
        }
        if (strcmp(argv[i], "-o") == 0 || strcmp(argv[i], "--output-file") == 0) {
            if (i + 1 < argc && argv[i + 1][0] != '-') {
                *name = argv[i + 1]; 
                i++;  
            } else {
                printf("Error: turi mu ime\n");
                exit();
            }
        }
    }
}
int
main(int argc, char *argv[])
{
    char *name = "long.txt"; 
    int count=150;
    
    if (argc > 1) {
        vidi(argc, argv, &count,&name);
    }
   
    int fd = open(name, 0x200 | 0x1);
    char buffer[26];
        for(int j=0;j<26;j++)
        buffer[j] = (char)('a'+j);

        for(int j=1;j<=count;j++)
        {
            printf("Writing block number: %d \n",j);
            for(int i=1;i<=19;i++)
            write(fd,buffer,26);

            write(fd,buffer,18);
        }
    
   
  
    exit();
}
