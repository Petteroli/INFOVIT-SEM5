#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int count_lines(const char *filepath)
{
    FILE *file = fopen(filepath, "r");
    if (file == NULL)
    {
        return -1; 
    }

    int ch;
    int lines = 0;

    while ((ch = fgetc(file)) != EOF)
    {
        if (ch == '\n')
        {
            lines++;
        }
    }

    if (lines == 0 && ftell(file) == 0) {
    } else {
        fseek(file, -1, SEEK_END);
        ch = fgetc(file);
        if (ch != '\n')
        {
            lines++;
        }
    }

    fclose(file);
    return lines;
}

void logview(const char *filepath, int n)
{
    if (n <= 0)
    {
        printf("Usage: ./logview <filepath> <output_lines>\n"
            "output_lines should be integer and larger than 0.\n");
        return;
    }

    int total_lines = count_lines(filepath);
    if (total_lines == -1)
    {
        printf("Usage: ./logview <filepath> <output_lines>\n"
            "output_lines should be integer and larger than 0.\n");
        return;
    }

    FILE *file = fopen(filepath, "r");
    if (!file)
    {
        printf("Usage: ./logview <filepath> <output_lines>\n"
            "output_lines should be integer and larger than 0.\n");
        return;
    }

    char **lines = malloc(total_lines * sizeof(char *));
    if (!lines)
    {
        perror("Memory allocation failed");
        fclose(file);
        return;
    }

    size_t len = 0;
    char *buffer = NULL;
    int index = 0;

    while (getline(&buffer, &len, file) != -1)
    {
        lines[index] = strdup(buffer);
        index++;
    }

    free(buffer);
    fclose(file);

    int start = (n >= total_lines) ? 0 : total_lines - n;

    for (int i = start; i < total_lines; i++)
    {
        printf("%s", lines[i]);
        free(lines[i]);
    }

    free(lines);
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        printf("Usage: %s <filepath> <output_lines>\noutput_lines should be integer and larger than 0.\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[2]); 

    logview(argv[1], n);

    return 0;
}
