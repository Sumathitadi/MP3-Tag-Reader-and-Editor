#include<stdio.h>
#include "fun.h"
int main(int argc,char *argv[]){
    if(argc<2){
        printf("Error :Not provied option ");
    }
    if(strcmp(argv[1],"-help")==0){
        help_mp3();
    }
    else if(strcmp(argv[1],"-v")==0){
        view_mp3(argv[2]);
    }
    else if(strcmp(argv[1],"-o")==0){
        view_mp3(argv[2]);
    }
    else if(strcmp(argv[1],"-e")==0){
        if(argc<3){
            printf("--Provide Edit option and Replace data--\n");
            return 0;
        }
        else{
            if(strcmp(argv[2],"-t")==0){
                if(argc==4){
                    edit_title(argv[3]);
                }
                else{
                    printf("--Provide Title Name--\n");
                }
            }
            else if(strcmp(argv[2],"-a")==0){
                if(argc==4){
                    edit_artist(argv[3]);
                }
                else{
                    printf("--Provide Artist Name--\n");
                }
                
            }
            else if(strcmp(argv[2],"-A")==0){
                if(argc==4){
                    edit_album(argv[3]);
                }
                else{
                    printf("--Provide Album Name--\n");
                }
            }
            else if(strcmp(argv[2],"-y")==0){
                if(argc==4){
                    edit_year(argv[3]);
                }
                else{
                    printf("--Provide New Year--\n");
                }
                
            }
            else if(strcmp(argv[2],"-g")==0){
                if(argc==4){
                    edit_genre(argv[3]);
                }
                else{
                    printf("--Provide New Year--\n");
                }
            }
            else if(strcmp(argv[2],"-c")==0){
                if(argc==4){
                    edit_genre(argv[3]);
                }
                else{
                    printf("--Provide New Year--\n");
                }
            }
            
        }
    }
    else if(strcmp(argv[1],"-copy")==0){
        if(argc<3){
            printf("--Provide dest file and Source File--");
        }
        else{
            copy_mp3(argv[2],argv[3]);
        }
        
    }
    return 0;

}
