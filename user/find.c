#include <kernel/types.h>
#include <kernel/stat.h>
#include <user/user.h>
#include <kernel/fs.h>
#include <kernel/fcntl.h>

void find(char *path, char *filename);
char *splitPath(char *path);

int main(int argc, char **argv)
{
    if (argc != 3)
    {
        fprintf(2, "Usage: find <path> <filename>\n");
        exit(1);
    }
    find(argv[1], argv[2]);
    exit(0);
}

void find(char *path, char *filename)
{
    char buf[512], *p;
    int fd;
    // 接收读取的目录项
    struct dirent de;
    // 接受文件元数据
    struct stat st;

    // fstat是按照文件描述符获取文件元数据的系统调用，stat是按照路径获取文件元数据的系统调用
    if ((fd = open(path, O_RDONLY)) < 0)
    {
        fprintf(2, "find: cannot open %s\n", path);
        exit(1);
    }
    if (fstat(fd, &st) < 0)
    {
        fprintf(2, "find: cannot stat %s\n", path);
        close(fd);
        exit(1);
    }

    switch (st.type)
    {
    case T_DEVICE:
    case T_FILE:
        if (!strcmp(splitPath(path), filename))
        {
            printf("%s\n", path);
            break;
        }
        break;
    case T_DIR:
        if (strlen(path) + 1 + DIRSIZ + 1 > sizeof(buf))
        {
            fprintf(2, "find: path too long\n");
            break;
        }

        strcpy(buf, path);
        p = buf + strlen(buf);
        *p++ = '/';

        // 逐项读取目录中的目录项，直到读取完为止
        while (read(fd, &de, sizeof(de)) == sizeof(de))
        {
            // 需要查找的目录不能为.和..，并且目录项的inum不能为空
            if (de.inum == 0)
            {
                // 说明此目录项是空的
                continue;
            }
            memmove(p, de.name, DIRSIZ);
            p[DIRSIZ] = '\0';

            if ((!strcmp(p, ".") || !strcmp(p, "..")))
            {
                continue;
            }
            if (stat(buf, &st) < 0)
            {
                fprintf(2, "find: cannot stat %s\n", buf);
                continue;
            }

            if (!strcmp(p, filename))
            {
                printf("%s\n", buf);
            }

            // 继续递归查找
            if (st.type == T_DIR)
            {
                find(buf, filename);
            }
        }
        break;
    }
    close(fd);
}

char *splitPath(char *path)
{
    char *temp;
    for (temp = path + strlen(path); temp >= path && *temp != '/'; temp--)
        ;
    return temp + 1;
}