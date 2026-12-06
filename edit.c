#include<stdio.h>
#include<string.h>
#include "fun.h"
#include<stdlib.h>
void copy_mp3(char *temp,char *sample){
    FILE *sourc=fopen(sample,"rb");
    FILE *dest=fopen(temp,"wb");
    unsigned char buffer[1024];
    size_t bytes;
    if(sourc == NULL || dest == NULL){
        printf("File opening failed\n");
        return;
    }
    while((bytes = fread(buffer, 1, sizeof(buffer), sourc)) > 0)
    {
        fwrite(buffer, 1, bytes, dest);
    }

    fclose(sourc);
    fclose(dest);

    printf("MP3 copied successfully\n");
}
int find_frame(FILE *ptr, char *comp_tag,unsigned int *size,unsigned long *frame_position)
{
    unsigned char header[10];
    char frameid[5];
    unsigned int tag_size;
    unsigned int frame_size;
    unsigned int bytes = 0;
    fseek(ptr, 0, SEEK_SET);
    //Reading header of file
    fread(header, 1, 10, ptr);
    // getting the total size file here every byte contain 7 bytes;
    tag_size = ((header[6] & 0x7F) << 21) |
               ((header[7] & 0x7F) << 14) |
               ((header[8] & 0x7F) << 7)  |
                (header[9] & 0x7F);

    while(bytes < tag_size)
    {
        // Position of current frame header 
        long position = ftell(ptr);
        //Read frame header 
        fread(header, 1, 10, ptr);
        bytes += 10;
        //storing into string 
        frameid[0] = header[0];
        frameid[1] = header[1];
        frameid[2] = header[2];
        frameid[3] = header[3];
        frameid[4] = '\0';
       /*header[0]–header[3]: frame ID, such as TIT2
        header[4]–header[7]: frame size
        header[8]–header[9]: flags*/
        //converting 32-bit intergeer
        frame_size = (header[4] << 24) |
                     (header[5] << 16) |
                     (header[6] << 8)  |
                      header[7];

        //return size and frame position after frame found.
        if(strcmp(frameid, comp_tag) == 0)
        {
            *size = frame_size;
            *frame_position = position;
            return 1;
        }

        /* Skip frame data */
        fseek(ptr, frame_size, SEEK_CUR);

        bytes += frame_size;
    }

    return 0;
}
void replace_data(char *frame_id,char *new_text){
    FILE *ptr=fopen("temp.mp3","r+b");
    if(ptr==NULL){
        printf(" file not opened ");
        return;
    }
    unsigned int old_size;
    unsigned long frame_position;
    if(find_frame(ptr,frame_id,&old_size,&frame_position)){
        printf("Tag found :\n");
        printf("artist size : %u\n",old_size);
        printf("Frame position :%ld\n",frame_position);
        unsigned int new_size=strlen(new_text)+1;
        unsigned char id3_header[10];
        fseek(ptr,0,SEEK_SET);
        fread(id3_header,1,10,ptr);//coping ID3 header iin 1st 10 bytes.
        unsigned int old_tag_size;
        //get old size to old_tag_size
        old_tag_size=((id3_header[6]&0x7F)<<21)|((id3_header[7]&0x7F)<<14)|((id3_header[8]&0x7F)<<7)|(id3_header[9]&0x7F);
        unsigned int new_tag_size;
        new_tag_size=old_tag_size-old_size+new_size;
        
         // Convert new tag size to SYNCHSAFE
         id3_header[6]=((new_tag_size>>21)&0x7F);
         id3_header[7]=((new_tag_size>>14)&0x7F);
         id3_header[8]=((new_tag_size>>7)&0x7F);
         id3_header[9]=(new_tag_size&0x7F);
        FILE *new_file=fopen("temp2.mp3","wb");
        if(new_file==NULL){
            printf("FILE is not opened ");
            return;
        }
        fseek(ptr,0,SEEK_SET);
        for(int i=0;i<frame_position;i++){
            char ch=getc(ptr);
            if(ch == EOF)
                break;
            fputc(ch, new_file);  
        }
        unsigned char new_header[10];
        new_header[0]=frame_id[0];
        new_header[1]=frame_id[1];
        new_header[2]=frame_id[2];
        new_header[3]=frame_id[3];
        new_header[4]=((new_size>>24)&0xff);
        new_header[5]=((new_size>>16)&0xff);
        new_header[6]=((new_size>>8)&0xff);
        new_header[7]=((new_size)&0xff);
        new_header[8]=0;
        new_header[9]=0;
        
        fwrite(new_header,1,10,new_file);
        unsigned char encoding = 0;
        fwrite(&encoding, 1, 1, new_file);
        fwrite(new_text,1,strlen(new_text),new_file);
        fseek(ptr,frame_position + 10 + old_size, SEEK_SET);
        //copy remaining part
        unsigned char buffer[1024];
        size_t bytes;
        while((bytes = fread(buffer, 1, sizeof(buffer), ptr)) > 0){
            fwrite(buffer,1,bytes,new_file);
        }
        fclose(new_file);
        fclose(ptr);
        remove("temp.mp3");
        rename("temp2.mp3", "temp.mp3");
        printf("Data changed successfully\n");
    }
    fclose(ptr);
}

void edit_title(char *new_title){
    replace_data("TIT2", new_title);
}

void edit_artist(char *new_artist){
    replace_data("TPE1", new_artist);}

void edit_album(char *new_album){
    replace_data("TALB", new_album);}

void edit_year(char *new_year){
    replace_data("TYER", new_year);
}

void edit_genre(char *new_genre){
    replace_data("TCON", new_genre);}

void edit_comment(char *new_comment){
    replace_data("COMM", new_comment);
}

