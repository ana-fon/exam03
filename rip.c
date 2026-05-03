#include <stdio.h>

int check(char *s)
{
    int bal = 0;
    for(int i = 0; s[i]; i++){
        if (s[i] == '(') bal++;
        if (s[i] == ')') bal--;
        if (bal < 0) return 0;
    }
    return bal == 0;
}

void    solve(char *s, int target, int idx, int current_rm)
{
    if (target == current_rm){
        if (check(s))
            puts(s);
        return;
    }
    for (int i = idx; s[i]; i++){
        if (s[i] == '(' || s[i] == ')')
        {
            char tmp = s[i];
            s[i] = ' ';
            solve(s, target, idx + 1, current_rm + 1);
            s[i] = tmp;
        }
    }
}

int main(int ac, char **av)
{
    if (ac != 2) return 1;
    char *s = av[1];
    int left = 0, right = 0;
    for (int i = 0; s[i]; i++){
        if (s[i] == '(') left++;
        else if (s[i] == ')')
        {
            if (left > 0) left--;
            else right++;
        }
    }
    solve(s, left + right, 0, 0);
    return 0;
}