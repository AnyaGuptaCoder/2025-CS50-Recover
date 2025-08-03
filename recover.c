#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: ./recover FILE\n");
        return 1;
    }
    FILE *card = fopen(argv[1], "r");
    if (card == NULL)
    {
        printf("Could not open file %s.\n", argv[1]);
        return 1;
    }

    // Define buffer and variables
    uint8_t buffer[512];
    FILE *img = NULL;
    int files = 0;
    char filename[8];
    bool writing = false;

    // Read 512-byte blocks
    while (fread(buffer, 1, 512, card) == 512)
    {
        // Check for JPEG header
        if (buffer[0] == 0xff &&
            buffer[1] == 0xd8 &&
            buffer[2] == 0xff &&
            (buffer[3] & 0xf0) == 0xe0)
        {
            if (writing)
            {
                fclose(img);
            }
            else
            {
                writing = true;
            }

            sprintf(filename, "%03i.jpg", files++);
            img = fopen(filename, "w");
            if (img == NULL)
            {
                printf("Could not create output file %s.\n", filename);
                fclose(card);
                return 1;
            }

            fwrite(buffer, 1, 512, img);
        }
        else if (writing)
        {
            fwrite(buffer, 1, 512, img);
        }
    }
    if (img != NULL)
    {
        fclose(img);
    }
    fclose(card);

    return 0;
}
