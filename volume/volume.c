#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// Number of bytes in .wav header
const int HEADER_SIZE = 44;

int main(int argc, char *argv[])
{
    // 1. Check command-line arguments
    if (argc != 4)
    {
        printf("Usage: ./volume input.wav output.wav factor\n");
        return 1;
    }

    // 2. Open files (MODO BINARIO "rb" y "wb")
    FILE *input = fopen(argv[1], "rb");
    if (input == NULL)
    {
        printf("Could not open input file.\n");
        return 1;
    }

    FILE *output = fopen(argv[2], "wb");
    if (output == NULL)
    {
        printf("Could not open output file.\n");
        fclose(input); // Importante cerrar el otro antes de salir
        return 1;
    }

    float factor = atof(argv[3]); // atof convierte el texto "2.0" a el numero "2.0"

    uint8_t header[HEADER_SIZE];
    if (fread(header, HEADER_SIZE, 1, input))
    {
        fwrite(header, HEADER_SIZE, 1, output);
    }

    // 4. Update volume of samples
    int16_t buffer;
    while(fread(&buffer, sizeof(buffer), 1, input) == 1)
    {
        buffer *= factor;
        fwrite(&buffer, sizeof(buffer), 1, output);
    }

    // 5. Close files
    fclose(input);
    fclose(output);

    return 0;
}
