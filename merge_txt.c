#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define BUF_SIZE 1

int is_txt_file(const char *filename) { //텍스트 파일 확인 함수
    size_t len = strlen(filename);
    if (len < 4) return 0;
    return (strcmp(filename + (len - 4), ".txt") == 0);
}

int main(int argc, char* argv[])
{
    char *source_dir = argv[1];
    char *output_file = argv[2];
    DIR *dp;
    char *dir;
    struct dirent *d;


    if (argc != 3)
    {
        fprintf(stderr,"사용법: merge_txt sourcedir outputfile\n");
        exit(1);
    }

    if (argc == 1)
        dir = ".";
    if ((dp = opendir(source_dir)) == NULL)
    {
        perror(source_dir);
        exit(1);
    }

    int fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1)
    {
        perror(output_file);
        closedir(dp);
        exit(1);
    }

    while ((d = readdir(dp)) != NULL)
    {
        if (is_txt_file(d->d_name) )
        {
            char filepath[1024];
            //snprintf() 형식화된 데이터를 버퍼로 출력해주는 함수
            //filepath에는 dir/file.txt형식으로 저장됨
            snprintf(filepath, sizeof(filepath), "%s/%s",source_dir, d->d_name);

            int in_file = open(filepath, O_RDONLY);
            if (in_file == -1)
            {
                perror("open input file");
                continue;
            }

            char buf[BUF_SIZE];
            ssize_t bytes_read;
            while ((bytes_read = read(in_file, buf, BUF_SIZE)) > 0)
            {
                if (buf[0] != ' ' && buf[0] != '\t' && buf[0] != '\n')
                {
                    if (write(fd, buf, bytes_read) != bytes_read)
                    {
                        perror("write");
                        close(in_file);
                        close(fd);
                        closedir(dp);
                        exit(1);
                    }
                }
            }
            if (bytes_read == -1)
                perror("read");

            close(in_file);
        }
    }
    closedir(dp);
    close(fd);
    return 0;

}