/*Name :- Veeresh G S 
dexcription :- An Mp3 tag reader and editor is a program that reades and modifies metadata
stored in mp3 files such as title ,year, artist, genre, comments etc. it works by accessing
the Id3 tags inside the Mp3 file & allowes users to view and update this data easily.*/
#include<stdio.h> 
#include "view.h"
#include "edit.h"

//function to display help menu
void help_mp3()
{
    printf("<----Mp3 tag reder/editor help---->\n");
    printf("Usage\n");
    printf("./a.out -v [file-name]  : view_mp3 tags\n");
    printf("./a.out -e [file-name]  : edit_mp3 tags\n");
    printf("./a.out -h              : Display help\n");
}

int main(int argc, char *argv[])
{
    //check if no arguments are passed
    if(argc < 2)
    {
        help_mp3();//show help if arguments are missing
        return 0;
    }

    if(argv[1][0] != '-')//check if flag starts with '-'
    {
        printf("Invalid flag format\n");
        help_mp3();//show help for invalid format
        return 0;
    }

    int choice = argv[1][1];//store the option character(v/e/h)

    FILE *fp;

    switch(choice)
    {
        //view mp3 tag
        case 'v':
            if(argc < 3)//checks if file name is provided
            {
                printf("Error : usage ./a.out -v [file-name]\n");
                return 0;
            }

            //opens file and checks exists or not
            fp = fopen(argv[2], "r");
            if(fp == NULL)
            {
                printf("Error : File not found\n");
                return 0;
            }

            view_mp3(fp);
            fclose(fp);
            break;

        case 'e':
            if(argc < 3)//check if file name provided
            {
                printf("Error : usage ./a.out -e [file-name]\n");
                return 0;
            }

            //opens file and checks exists or not.
            fp = fopen(argv[2], "r");
            if(fp == NULL)
            {
                printf("Error : File not found\n");
                return 0;
            }

            edit_mp3(fp, argv[2]);
            break;

        case 'h':
            help_mp3();//help option
            break;

        default:
            printf("Unknown option: %s\n", argv[1]);//for invalid option
            help_mp3();//shows help function
    }
    
    return 0;
}