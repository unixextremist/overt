#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void loading(){
    const char *s[]={".","..","..."};
    for(int i=0;i<9;i++){
        printf("\r%-3s",s[i%3]); fflush(stdout); sleep(1);
    }
    printf("\r   \r\n");
}

int main(){
    char l[1024],*c,*a;
    printf("Welcome to Overt!\nType `help` for commands.\n");
    while(printf("\033[32mON\033[0m> "),fgets(l,sizeof(l),stdin)){
        l[strcspn(l,"\n")]=0;
        if(!(c=strtok(l," ")))continue;
        a=strtok(NULL,"");
        if(!strcmp(c,"help"))printf("search <query>\nwatch <url>\ndownload <url>\nquit\n");
        else if(!strcmp(c,"search")&&a){
            loading();
            char cmd[1024];
            snprintf(cmd,sizeof(cmd),"yt-dlp \"ytsearch5:%s\" --print \"%%(title)s\\nChannel - %%(channel)s\\nLink - %%(webpage_url)s\\n\" 2>/dev/null | sed G",a);
            system(cmd);
            printf("\nContinue? (\033[32my\033[0m/\033[31mn\033[0m): ");
            char r[8];fgets(r,sizeof(r),stdin);
        }
        else if(!strcmp(c,"watch")&&a){
            char cmd[512];
            snprintf(cmd,sizeof(cmd),"mpv \"%s\" 2>/dev/null",a);
            system(cmd);
        }
        else if(!strcmp(c,"download")&&a){
            char cmd[512];
            snprintf(cmd,sizeof(cmd),"yt-dlp \"%s\" 2>/dev/null",a);
            system(cmd);
        }
        else if(!strcmp(c,"quit"))break;
        else printf("What?\n");
    }
    return 0;
}
