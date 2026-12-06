#include<stdio.h>
#include "fun.h"
#include<string.h>
#include<stdlib.h>
void print_text_frame(unsigned char *frame_data, unsigned long int frame_size)
{
    unsigned char data[100];
    int j = 0;
    for(int i = 1; i < frame_size && j < 99; i++)
    {
        data[j++] = frame_data[i];
    }
    data[j] = '\0';
    printf("%s\n", data);
}

unsigned int framesize(unsigned char *header)
{
    unsigned int size;
    size = (header[4] << 24) |
           (header[5] << 16) |
           (header[6] << 8) |
            header[7];
    return size;
}
int check_id3_header(unsigned char *header)
{
    if(header[0] == 'I' &&
       header[1] == 'D' &&
       header[2] == '3')
    {
        return 1;
    }
    return 0;
}
unsigned int get_tag_size(unsigned char *header)
{
    return ((header[6] & 0x7F) << 21) |
           ((header[7] & 0x7F) << 14) |
           ((header[8] & 0x7F) << 7) |
           (header[9] & 0x7F);
}
void view_mp3(char *filename){
    
    FILE *ptr=fopen(filename,"rb");
    if(ptr==NULL){
        printf("file is not opened");
    }
    fread(header,1,10,ptr);
    if(check_id3_header(header)){
        printf("ID3 tag Found\n");
        printf("Version : %d \n",header[3]);
    }
    else{
        printf("ID3 tag not found ");
        fclose(ptr);
    }
    unsigned long int frame_size;
    unsigned char* frame_data;
    int c=0;
    while(c<6){
        fread(header,1,10,ptr);
        char frame_id[5];

        frame_id[0] = header[0];
        frame_id[1] = header[1];
        frame_id[2] = header[2];
        frame_id[3] = header[3];
        frame_id[4] = '\0';
        frame_size = framesize(header);
        frame_data=malloc(frame_size);
        if(frame_data==NULL){
            printf("Memory allocated failed \n");
            c++;
            fclose(ptr);
        }
        fread(frame_data,1,frame_size,ptr);
    
        if(strcmp(frame_id,"TIT2")==0){
            printf("Title : ");
            print_text_frame(frame_data,frame_size);
            c++;
            
            
        }
        else if(strcmp(frame_id, "TPE1") == 0){
            printf("Artist : ");
            print_text_frame(frame_data,frame_size);
            c++;
        }
        else if(strcmp(frame_id, "TALB") == 0){
            printf("Album : ");
            print_text_frame(frame_data,frame_size);
            c++;
        }
        else if(strcmp(frame_id, "TYER") == 0){
            printf("Year : ");
            print_text_frame(frame_data,frame_size);
            c++;
        }

        else if(strcmp(frame_id, "TCON") == 0){
            printf("Genre : ");
            print_text_frame(frame_data,frame_size);
            c++;
        }
        else if(strcmp(frame_id,"COMM")==0){
            printf("Comment: ");
            print_text_frame(frame_data,frame_size);
            c++;
        }
        free(frame_data);

    }
    printf("\n");
    fclose(ptr);
    return ;
}
void help_mp3()
{
    printf("\n");
    printf("====================================================\n");
    printf("                 MP3 TAG READER                     \n");
    printf("====================================================\n");

    printf("\n[ COPY / FRESH EDIT ]\n");
    printf(" ./a.out -copy <destination> <source>\n");
    printf("       Copy an MP3 file for fresh editing\n");

    printf("\n[ VIEW ]\n");
    printf(" ./a.out -v <filename>\n");
    printf("       View MP3 tag information\n");

    printf(" ./a.out -o <filename>\n");
    printf("       View original MP3 tag information\n");

    printf("\n[ EDIT ]\n");
    printf(" ./a.out -e -t <title>       Edit Title\n");
    printf(" ./a.out -e -a <artist>      Edit Artist\n");
    printf(" ./a.out -e -A <album>       Edit Album\n");
    printf(" ./a.out -e -y <year>        Edit Year\n");
    printf(" ./a.out -e -g <genre>       Edit Genre\n");
    printf(" ./a.out -e -c <comment>     Edit Comment\n");

    printf("\n[ HELP ]\n");
    printf(" ./a.out -h\n");
    printf("       Display help and usage information\n");

    printf("\n====================================================\n");
}