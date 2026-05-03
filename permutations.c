#include <stdio.h>
#include <stdlib.h>

void    solve(char *src, char *res, int pos, int len)
{
    if (pos == len){
        puts(res);
        return;
    }
    for(int i = 0; i < len; i++){
        int safe = 1;
        for(int j = 0; j < pos; j++){
            if (src[i] == res[j]) safe = 0;
        }
        if (safe){
            res[pos] = src[i];
            solve(src, res, pos + 1, len);
        }
    }
}

int main(int ac, char **av)
{
    if (ac != 2) return 1;
    int len = 0;
    char *src = av[1];
    while (src[len]) len++;
    for(int i = 0; i < len; i++){
        for (int j = i + 1; j < len; j++){
            if (src[i] > src[j]){
                char tmp = src[i];
                src[i] = src[j];
                src[j] = tmp;
            }
        }
    }
    char *res = calloc(len + 1, 1);
    if (!res) return 1;
    solve(src, res, 0, len);
    free(res);
    return 0;
}