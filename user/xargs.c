#include<kernel/types.h>
#include<kernel/stat.h>
#include<user/user.h>
#include<kernel/param.h>

void xargs(char **args,int base_argc);

int main(int argc,char **argv){
    if(argc<2){
        fprintf(2,"Usage: xargs <command> [args...]\n");
        exit(1);
    }
    if(argc >=MAXARG){
        fprintf(2,"xargs: too many arguments\n");
        exit(1);
    }

    char *args[MAXARG];
    for(int i=1;i<argc;i++){
        args[i-1] = argv[i];
    }
    xargs(args,argc-1);
    exit(0);
}

void xargs(char **args,int base_argc){
    // 需要将参数传递给exec系统调用，因此需要构造一个参数数组
    // 需要从标准输入中读取参数，并将其添加到参数数组中
    char buf[512];
    int idx = base_argc;
    while(gets(buf,sizeof(buf))){
        if(buf[0] == '\0'){
            break;
        }
        if(idx >= MAXARG-1){
            fprintf(2,"xargs: too many arguments\n");
            exit(1);
        }

        int len = strlen(buf);
        if(len >0 && buf[len-1] == '\n'){
            buf[len-1] = '\0';
        }
        args[idx++] = buf;
        args[idx] = 0;

        if(fork()){
            wait(0);
            idx = base_argc;
        }
        else{
            exec(args[0],args);
            fprintf(2,"xargs: exec %s failed\n",args[0]);
            exit(1);
        }
    }
}