#include <stdint.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
    // Check command-line arguments
    if (argc != 2)
    {
        fprintf(stderr, "Usage: ./recover card.raw\n");
        return 1;
    }

    // Open memory card
    FILE *card = fopen(argv[1], "rb");

    if (card == NULL)
    {
        perror("Input file");
        return 1;
    }

    // Create a buffer for one block
    uint8_t buffer[512];

    // Image counter
    int count = 0;

    // Current output file
    FILE *output = NULL;

    char filename[8];

    // Read memory card block by block
    while (fread(buffer, 1, 512, card) == 512)
    {
        // Check for JPEG signature
        if (buffer[0] == 0xff &&
            buffer[1] == 0xd8 &&
            buffer[2] == 0xff &&
            (buffer[3] & 0xf0) == 0xe0)
        {
            // Close previous image
            if (output != NULL)
            {
                if (fclose(output) != 0)
                {
                    perror("Could not close output file");
                    fclose(card);
                    return 1;
                }

                output = NULL;
            }

            // Create filename
            snprintf(filename, sizeof(filename), "%03i.jpg", count);

            // Open new image
            output = fopen(filename, "wb");

            if (output == NULL)
            {
                perror("Could not create output file");
                fclose(card);
                return 1;
            }

            count++;
        }

        // Write block if an image has started
        if (output != NULL)
        {
            if (fwrite(buffer, 1, 512, output) != 512)
            {
                perror("Could not write output file");
                fclose(output);
                fclose(card);
                return 1;
            }
        }
    }

    // Check for input read errors
    if (ferror(card))
    {
        perror("Could not read input file");

        if (output != NULL)
        {
            fclose(output);
        }

        fclose(card);
        return 1;
    }

    // Close last image
    if (output != NULL)
    {
        if (fclose(output) != 0)
        {
            perror("Could not close output file");
            fclose(card);
            return 1;
        }
    }

    // Close memory card
    if (fclose(card) != 0)
    {
        perror("Could not close input file");
        return 1;
    }

    return 0;
}