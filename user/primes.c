#include<kernel/types.h>
#include<kernel/stat.h>
#include<user/user.h>

void primes(int read_fd);

int main(int argc,char **argv){
    if(argc != 1){
        fprintf(2,"Usage: primes\n");
        exit(1);
    }

    int fd[2];
    pipe(fd);
    if(fork()==0){
        // 从左邻居读，向右邻居写
        close(fd[1]);
        primes(fd[0]);
        close(fd[0]);
        exit(0);
    }
    else{
        close(fd[0]);
        for(int i=2;i<=280;i++){
            write(fd[1],&i,sizeof(i));
        }
        close(fd[1]);
        wait(0);
        exit(0);
    }
}

void primes(int read_fd){
    int prime;
    if(read(read_fd,&prime,sizeof(prime)) == 0){
        close(read_fd);
        return;
    }
    printf("prime %d\n",prime);

    int fd[2];
    pipe(fd);
    if(fork() == 0){
        close(fd[1]);
        close(read_fd);
        primes(fd[0]);
        close(fd[0]);
        return;
    }
    else{
        close(fd[0]);
        int num;
        while(read(read_fd,&num,sizeof(num))){
            if(num % prime != 0){
                write(fd[1],&num,sizeof(num));
            }
        }
        close(fd[1]);
        wait(0);
        return;
    }
}