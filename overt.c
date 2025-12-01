#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>

void trim(char *str) {
    char *start = str;
    while(*start && isspace(*start)) start++;
    char *end = str + strlen(str) - 1;
    while(end > str && isspace(*end)) end--;
    *(end + 1) = '\0';
    if(start != str) memmove(str, start, strlen(start) + 1);
}

int main(){
    char l[1024],*c,*a;
    printf("Welcome to Overt!\nType `help` for commands.\n");
    while(printf("\033[32mON\033[0m> "),fgets(l,sizeof(l),stdin)){
        l[strcspn(l,"\n")]=0;
        if(!(c=strtok(l," ")))continue;
        a=strtok(NULL,"");
        if(a) trim(a);
        if(!strcmp(c,"help"))printf("search <query>\nwatch <url>\ndownload <url>\nquit\n");
        else if(!strcmp(c,"search")&&a){
            char cmd[1024];
            snprintf(cmd,sizeof(cmd),"yt-dlp \"ytsearch9:%s\" --print \"%%(title)s Channel - %%(channel)s Link - %%(webpage_url)s\" 2>/dev/null",a);
            FILE *fp = popen(cmd, "r");
            if(fp){
                char line[512];
                int count = 0;
                while(fgets(line,sizeof(line),fp)){
                    line[strcspn(line,"\n")]=0;
                    printf("%s\n\n",line);
                    count++;
                    if(count % 3 == 0 && count < 9){
                        printf("Continue? (\033[32my\033[0m/\033[31mn\033[0m): ");
                        char r[256];
                        if(fgets(r,sizeof(r),stdin)){
                            // Clear any remaining input in stdin
                            if(!strchr(r,'\n')){
                                int ch;
                                while((ch=getchar())!='\n'&&ch!=EOF);
                            }
                            if(r[0]=='n'||r[0]=='N')break;
                        }
                    }
                }
                pclose(fp);
            }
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
