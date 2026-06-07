#include "get_next_line.h"

char *ft_strchr(char *s, int c)
{
    int i = 0;
    if (!s)
        return NULL;
    while (s[i])
    {
        if (s[i] == (char)c)
            return (&s[i]);
        i++;
    }
    if ((char)c == '\0')
        return (&s[i]);
    return NULL;
}

void *ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t i = 0;
	while (i < n)
	{
		((char *)dest)[i] = ((char *)src)[i];
		i++;
	}
	return (dest);
}

size_t ft_strlen(char *s)
{
	size_t len = 0;
    if (!s)
		return 0;
	while (s[len] != '\0')
        len++;
    return (len);
}

int str_append_mem(char **s1, char *s2, size_t size2)
{
	size_t size1;
    char *temp;

    if (*s1)
        size1 = ft_strlen(*s1);
    else
        size1 = 0;
    temp = malloc(size1 + size2 + 1);
    if (!temp)
    {
        if (*s1)
            free(*s1);
        return 0;
    }
    if (*s1)
        ft_memcpy(temp, *s1, size1);
    ft_memcpy(temp + size1, s2, size2);
    temp[size1 + size2] = '\0';
    if (*s1)
        free(*s1);
    *s1 = temp;
    return 1;
}

int str_append_str(char **s1, char *s2)
{
    size_t size2 = ft_strlen(s2);
	return str_append_mem(s1, s2, size2);
}

void *ft_memmove(void *dest, const void *src, size_t n)
{
	size_t i;

    if(!dest || !src)
        return NULL;
    if(dest > src)
    {
        i = n;
        while(i > 0)
        {
            i--;
            ((char *)dest)[i] = ((char *)src)[i];
        }
    }
    else if(dest < src)
    {
        i = 0;
        while (i < n)
        {
            ((char *)dest)[i] = ((char *)src)[i];
            i++;
        }
    }
    return dest;
}

char *get_next_line(int fd)
{
    static char b[BUFFER_SIZE + 1] = "";
    char *ret = NULL;
    char *temp;
    int read_ret;

    while (1)
    {
        temp = ft_strchr(b, '\n');
        if (temp)
        {
            if (!str_append_mem(&ret, b, temp - b + 1))
                return NULL;
            ft_memmove(b, temp + 1, ft_strlen(temp + 1) + 1);
            return ret;
        }
        if (!str_append_str(&ret, b))
            return NULL;

        read_ret = read(fd, b, BUFFER_SIZE);
        if (read_ret <= 0)
        {
            b[0] = '\0';
            if (ret && *ret)
                return ret;
            free(ret);
            return NULL;
        }

        b[read_ret] = '\0';
    }

}

#include <fcntl.h>
#include <unistd.h>

/* int main(void)
{
    int     fd;
    char    *linha;
    size_t  len;

    // Abre o teu ficheiro de testes
    fd = open("test.txt", O_RDONLY);
    if (fd == -1)
    {
        write(2, "Erro ao abrir o ficheiro\n", 25);
        return (1);
    }

    // Lê linha a linha
    while ((linha = get_next_line(fd)) != NULL)
    {
        // Descobre o tamanho da linha para o write saber quantos bytes escrever
        len = 0;
        while (linha[len])
            len++;

        // Escreve a linha diretamente no terminal (fd 1 = stdout)
        write(1, linha, len); 

        // Liberta a memória em segurança
        free(linha);
    }
    
    close(fd);
    return (0);
} */