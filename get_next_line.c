/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbigot <nbigot@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/06 17:44:18 by nbigot            #+#    #+#             */
/*   Updated: 2026/05/13 11:48:36 by nbigot           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*free_and_null(char *buffer)
{
	free(buffer);
	return (NULL);
}

char	*extract_line(char *buffer)
{
	char		*output;
	size_t		len;
	size_t		i;

	if (buffer == NULL || buffer[0] == '\0')
		return (NULL);
	len = 0;
	while (buffer[len] && buffer[len] != '\n')
		len++;
	if (buffer[len] == '\n')
		len++;
	output = malloc(len + 1);
	if (!output)
		return (NULL);
	i = 0;
	while (i < len)
	{
		output[i] = buffer[i];
		i++;
	}
	output[len] = '\0';
	return (output);
}

char	*clean_buffer(char *buffer)
{
	char		*new_buffer;
	size_t		i;
	size_t		j;

	if (buffer == NULL)
		return (NULL);
	i = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (buffer[i] == '\0' || buffer[i + 1] == '\0')
		return (free_and_null(buffer));
	i++;
	new_buffer = malloc(ft_strlen_gnl(buffer) - i + 1);
	if (!new_buffer)
		return (free_and_null(buffer));
	j = 0;
	while (buffer[i + j])
	{
		new_buffer[j] = buffer[i + j];
		j++;
	}
	new_buffer[j] = '\0';
	free(buffer);
	return (new_buffer);
}

static char	*read_loop(int fd, char *buffer)
{
	char		*tmp;
	ssize_t		bytes_read;

	tmp = malloc(BUFFER_SIZE + 1);
	if (!tmp)
		return (free_and_null(buffer));
	bytes_read = 1;
	while (!ft_strchr_gnl(buffer, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, tmp, BUFFER_SIZE);
		if (bytes_read == -1)
		{
			free(tmp);
			return (free_and_null(buffer));
		}
		tmp[bytes_read] = '\0';
		buffer = ft_strjoin_gnl(buffer, tmp);
	}
	free(tmp);
	return (buffer);
}

char	*get_next_line(int fd)
{
	static char	*buffer;
	char		*output;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = read_loop(fd, buffer);
	output = extract_line(buffer);
	buffer = clean_buffer(buffer);
	return (output);
}

/*#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include "get_next_line.h"

static void     print_line_detailed(char *line, int line_num)
{
        int     i;

        if (!line)
        {
                printf("Ligne %d : [NULL]\n", line_num);
                return ;
        }
        printf("Ligne %d : [", line_num);
        i = 0;
        while (line[i])
        {
                if (line[i] == '\n')
                        printf("\\n");
                else if (line[i] == '\t')
                        printf("\\t");
                else
                        printf("%c", line[i]);
                i++;
        }
        printf("]  (longueur : %d)\n", (int)strlen(line));
}

static int      test_read_all(int fd, const char *source_name)
{
        char    *line;
        int             line_num;

        printf("\n══════════════════════════════════════════════════════════════\n");
        printf("  TEST : %s\n", source_name);
        printf("  BUFFER_SIZE = %d\n", BUFFER_SIZE);
        printf("══════════════════════════════════════════════════════════════\n");
        if (fd < 0)
        {
                printf("ERREUR : impossible d'ouvrir le fichier.\n");
                return (1);
        }
        line_num = 1;
        line = get_next_line(fd);
        while (line != NULL)
        {
                print_line_detailed(line, line_num);
                free(line);
                line_num++;
                line = get_next_line(fd);
        }
        printf("--- Fin (NULL retourné après %d ligne(s)) ---\n", line_num - 1);
        return (0);
}

static int      test_invalid_fd(void)
{
        char    *line;

        printf("\n══════════════════════════════════════════════════════════════\n");
        printf("  TEST : File descriptor invalide (fd = 42)\n");
        printf("══════════════════════════════════════════════════════════════\n");
        line = get_next_line(42);
        if (line == NULL)
        {
                printf("✓ OK : NULL retourné comme attendu\n");
                return (0);
        }
        else
        {
                printf("✗ ERREUR : la fonction a retourné quelque chose : [%s]\n", line);
                free(line);
                return (1);
        }
}

static int      test_negative_fd(void)
{
        char    *line;

        printf("\n══════════════════════════════════════════════════════════════\n");
        printf("  TEST : File descriptor négatif (fd = -1)\n");
        printf("══════════════════════════════════════════════════════════════\n");
        line = get_next_line(-1);
        if (line == NULL)
        {
                printf("✓ OK : NULL retourné comme attendu\n");
                return (0);
        }
        else
        {
                printf("✗ ERREUR : la fonction a retourné quelque chose : [%s]\n", line);
                free(line);
                return (1);
        }
}

static int      test_stdin(void)
{
        printf("\n══════════════════════════════════════════════════════════════\n");
        printf("  TEST : Lecture sur stdin\n");
        printf("══════════════════════════════════════════════════════════════\n");
        printf("Tape des lignes au clavier. Termine avec Ctrl+D (EOF).\n");
        printf("───────────────────────────────────────────────────────────\n");
        return (test_read_all(0, "stdin"));
}

int     main(int argc, char **argv)
{
        int     fd;

        if (argc == 1)
                return (test_stdin());
        if (argc == 2 && strcmp(argv[1], "--fd-error") == 0)
        {
                test_invalid_fd();
                test_negative_fd();
                return (0);
        }
        if (argc == 2 && strcmp(argv[1], "--all-errors") == 0)
        {
                test_invalid_fd();
                test_negative_fd();
                return (0);
        }
        if (argc == 2)
        {
                fd = open(argv[1], O_RDONLY);
                test_read_all(fd, argv[1]);
                if (fd >= 0)
                        close(fd);
                return (0);
        }
        printf("Usage:\n");
        printf("  %s <fichier>          : teste sur un fichier\n", argv[0]);
        printf("  %s                    : teste sur stdin\n", argv[0]);
        printf("  %s --fd-error         : teste les fd invalides\n", argv[0]);
        return (1);
}*/
