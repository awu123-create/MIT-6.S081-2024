#include <kernel/types.h>
#include <kernel/stat.h>
#include <user/user.h>

// 通过一对管道在两个进程之间传递字节
int main(void)
{
    int fd1[2]; // 父 -> 子
    int fd2[2]; // 子 -> 父
    pipe(fd1);
    pipe(fd2);

    int pid = fork();
    if (pid == 0)
    {
        // 子进程
        close(fd1[1]);
        close(fd2[0]);
        read(fd1[0], "x", 1);
        printf("%d: received ping\n", getpid());
        write(fd2[1], "y", 1);
        exit(0);
    }
    else
    {
        // 父进程
        close(fd1[0]);
        close(fd2[1]);
        write(fd1[1], "x", 1);
        read(fd2[0], "y", 1);
        printf("%d: received pong\n", getpid());
        wait(0);
        exit(0);
    }
}