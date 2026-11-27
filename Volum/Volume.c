#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    // Check command-line arguments
    if (argc != 4)
    {
        printf("Usage: ./volume input.wav output.wav factor\n");
        return 1;
    }

    // Open input file
    FILE *input = fopen(argv[1], "rb");
    if (input == NULL)
    {
        printf("Could not open input file.\n");
        return 1;
    }

    // Open output file
    FILE *output = fopen(argv[2], "wb");
    if (output == NULL)
    {
        printf("Could not open output file.\n");
        fclose(input);
        return 1;
    }

    // Get volume factor
    float factor = atof(argv[3]);

    // Copy WAV header (44 bytes)
    uint8_t header[44];

    if (fread(header, sizeof(uint8_t), 44, input) != 44)
    {
        printf("Could not read WAV header.\n");
        fclose(input);
        fclose(output);
        return 1;
    }

    if (fwrite(header, sizeof(uint8_t), 44, output) != 44)
    {
        printf("Could not write WAV header.\n");
        fclose(input);
        fclose(output);
        return 1;
    }

    // Read and modify audio samples
    int16_t sample;

    while (fread(&sample, sizeof(int16_t), 1, input) == 1)
    {
        sample = sample * factor;

        if (fwrite(&sample, sizeof(int16_t), 1, output) != 1)
        {
            printf("Could not write audio sample.\n");
            fclose(input);
            fclose(output);
            return 1;
        }
    }

    // Check for read errors
    if (ferror(input))
    {
        printf("Could not read audio samples.\n");
        fclose(input);
        fclose(output);
        return 1;
    }

    // Close files
    fclose(input);
    fclose(output);

    return 0;
}