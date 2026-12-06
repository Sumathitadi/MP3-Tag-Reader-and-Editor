#ifndef CONTACT_H
#define CONTACT_H
#include <stdio.h>
#include<string.h>
struct header{
unsigned char header[100];
unsigned int size;
}head;
//edit
void copy_mp3(char *,char *); 
void edit_title(char *);
void edit_artist(char *);
void edit_album(char *);
void edit_year(char *);
void edit_genre(char *);
void edit_comment(char *);
void edit_mp3();
int find_frame(FILE *ptr, char *search_frame,unsigned int *size,unsigned long *frame_position);
void replace_data(char *frame_id,char *new_text);
//veiw
void print_text_frame(unsigned char*,unsigned long int);
//main
unsigned char header[100];
unsigned int size;
void view_mp3(char *);
void edit_mp3();
void help_mp3();

#endif
