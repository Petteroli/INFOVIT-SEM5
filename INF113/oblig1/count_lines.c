#include <stdio.h>
#include <stdlib.h>

/*
    * Helper Function: count_lines
    * ----------------------------
    *   Opens a file and counts the number of lines with text (including empty lines).
    *
    *   filepath: The path to the file.
    *
    *   returns: int  (number of lines), or -1 on error
    */
int count_lines(const char *filepath)
{
    FILE *file = fopen(filepath, "r");
    if (file == NULL)
    {
        printf("Error opening file");
        return 0;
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
    }   else {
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

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s <filepath>\n", argv[0]);
        return 1;
    }

    int total_lines = count_lines(argv[1]);

    if (total_lines == -1)
    {
        return 1;
    }

    printf("The file '%s' contains %d lines of text.\n", argv[1], total_lines);

    return 0;
}
