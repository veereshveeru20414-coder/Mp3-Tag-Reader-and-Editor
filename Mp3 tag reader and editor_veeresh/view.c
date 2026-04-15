#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include "view.h" 

//convert 4-byte syncsafe integer to normal integer
static int syncsafe_to_int(unsigned char size[4])
{
    return (size[0] << 21)|(size[1] << 14)|(size[2] << 7)|(size[3]);
}

void view_mp3(FILE *fp)
{
    printf("\n<----VIEW CONTACT---->\n");

    char id[4];
    unsigned char version[2];
    unsigned char flag;
    unsigned char size_bytes[4];

    //check ID3 tag
    fread(id, 3, 1, fp);
    id[3]='\0';//Null terminate string

    if(strcmp(id, "ID3")!=0)//check if file contains ID3 tag
    {
        printf("It is not a mp3 file\n");
        return;
    }

    //Read ID3 header
    fread(version, 2, 1, fp);//Read version

    fread(&flag, 1, 1, fp);//skip flags

    fread(size_bytes, 4, 1, fp);//Read tag size

    int tag_size=syncsafe_to_int(size_bytes);//convert tag size

    printf("ID3 version : %d.%d\n", version[0], version[1]);

    long start=ftell(fp);//get starting position of frames
    long end=start+tag_size;//calculate end position of tag

    while(ftell(fp) < end)//loop through all frames
    {
        char frame_id[5];
        unsigned char frame_size_bytes[4];
        int frame_size;
    

        fread(frame_id, 4, 1, fp);//read frame id
        frame_id[4]='\0';//null terminate frame id

        if(frame_id[0]=='\0')//brake if empty frame
        {
            break;
        }

        fread(frame_size_bytes, 4, 1, fp);//read frame size
        frame_size=syncsafe_to_int(frame_size_bytes);//convert size

        fseek(fp, 2, SEEK_CUR);//skip frame flags

        if(frame_size<=0)
        {
            break;
        }

        char *data=(char *)malloc(frame_size);//memory allocation
        fread(data, frame_size, 1, fp);//read frame data

        char *text=data+1;//skip encoding byte

        if(strcmp(frame_id, "TIT2")==0)
            printf("Title   : %s\n", text);//print title
        else if(strcmp(frame_id, "TYER")==0)
            printf("Year    : %s\n", text);//print year
        else if(strcmp(frame_id, "TPE1")==0)
            printf("Artist  : %s\n", text);//print artist name
        else if(strcmp(frame_id, "TALB")==0)
            printf("Album   : %s\n", text);//prints album
        else if(strcmp(frame_id, "TCON")==0)
            printf("Genre   : %s\n", text);//prints genre
        else if(strcmp(frame_id, "COMM")==0)
        {
            char *comment=data+1;//skip encoding
            comment=comment+strlen(comment)+1;//skip language field
            printf("Comment : %s\n", comment);//print comments
        }

        free(data);//free allocated memory
    }
}