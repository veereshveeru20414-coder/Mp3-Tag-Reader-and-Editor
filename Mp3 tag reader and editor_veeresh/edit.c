#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "edit.h" 

//function to remove newline character from input string.
void remove_newline(char *str)
{
    int i=0;
    while(str[i] != '\0')
    {
        if(str[i]=='\n')
        {
            str[i]='\0';
            break;
        }
        i++;
    }
}

//function to edit mp3 tag
void edit_mp3(FILE *fp, char *filename)
{
    int choice;//stores user choice
    char new_data[100];//stores new tag value
    char frame_to_edit[5];//stores frame_id(TIT2, TPE1 etc).
    FILE *temp;//temporary file

    printf("\n<----EDIT CONTACT---->\n");
    printf("1. Title\n2. Year\n3. Artist\n4. Album\n5. Genre\n6. Comment\n");
    printf("Enter the choice you want to edit : ");
    scanf("%d", &choice);
    getchar();//clear input buffer

    switch(choice)
    {
        case 1:
            strcpy(frame_to_edit, "TIT2");
            break;
        
        case 2: 
            strcpy(frame_to_edit, "TYER");
            break;

        case 3:
            strcpy(frame_to_edit, "TPE1");
            break;

        case 4:
            strcpy(frame_to_edit, "TALB");
            break;

        case 5:
            strcpy(frame_to_edit, "TCON");
            break;
        
        case 6:
            strcpy(frame_to_edit, "COMM");
            break;

        default:
            printf("Invalid input\n");
    }

    printf("Enter the newdata: ");
    fgets(new_data, sizeof(new_data), stdin);//read input line
    remove_newline(new_data);//remove newline

    //create temp file.
    if((temp=fopen("temp.mp3", "w"))==NULL)
    {
        printf("File not found\n");
        return;
    }

    //copy ID3 header
    unsigned char header[10];//header is 10 bytes
    fread(header, 10, 1, fp);//read header from fp
    fwrite(header, 10, 1, temp);//copy to temp file

    //checking ID3 tag
    if(strncmp(header, "ID3", 3)!=0)
    {
        printf("No ID3 tag found\n");
        return;
    }

    int tag_size=0;
    //convert syncsafe to integer
    tag_size=(header[6]<<21)|(header[7] <<14)|(header[8]<<7)|(header[9]);

    int bytes_read=0;

    while(bytes_read<tag_size)
    {
        char id[5]={0};
        unsigned char size_bytes[4];
        unsigned char flags[2];

        fread(id, 4, 1, fp);//read frame id
        fread(size_bytes, 4, 1, fp);//read frame size
        fread(flags, 2, 1, fp);//rread frame flags

        if(id[0] == '\0')//end of frames
            break;

        //converting frame size into integer 
        int frame_size=(size_bytes[0]<<24)|(size_bytes[1]<<16)|(size_bytes[2]<<8)|(size_bytes[3]);

        char *data=malloc(frame_size);//allocate memory
        fread(data, 1, frame_size, fp);//read frame data

        fwrite(id, 4, 1, temp);//copy id from fp
        fwrite(size_bytes, 4, 1, temp);//copy size from fp
        fwrite(flags, 2, 1, temp);//copy flagfrom fp

        if(strcmp(id, frame_to_edit)==0)
        {
            fwrite(data, 1, 1, temp);//writes encoding byte
            fwrite(new_data, 1, strlen(new_data), temp);//writes new value

            int remain=frame_size - (strlen(new_data)+1);//remaining space
            for(int i=0; i<remain; i++)
                fputc(0, temp);//fill with zero
        }
        else
        {
            fwrite(data, 1, frame_size, temp);//copy unchnged frame
        }

        free(data);
        bytes_read=bytes_read+10+frame_size;//move to next frame

    }

    char buffer[1024];//buffer for audio data
    int n;
    while((n=fread(buffer, 1, 1024, fp))>0)//copy audio data
    {
        fwrite(buffer, 1, n, temp);
    }

    fclose(fp);//close file
    fclose(temp);//close temp file

    remove(filename);//delete old file
    rename("temp.mp3", filename);//rename temp file as mp3 file

    printf("Tag updated successfully\n");
    return;
}