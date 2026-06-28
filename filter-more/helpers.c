#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Sumamos y dividimos por 3.0 para tener precisión
            float average = (image[i][j].rgbtRed + image[i][j].rgbtGreen + image[i][j].rgbtBlue) / 3.0;
            int final_avg = round(average);

            image[i][j].rgbtRed = final_avg;
            image[i][j].rgbtGreen = final_avg;
            image[i][j].rgbtBlue = final_avg;
        }
    }
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            // Guardamos el PÍXEL completo (R, G y B a la vez)
            RGBTRIPLE temp = image[i][j];

            // Intercambiamos los píxeles enteros
            image[i][j] = image[i][width - j - 1];
            image[i][width - j - 1] = temp;
        }
    }
    return;
}
// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
        for (int j = 0; j < width; j++)
            copy[i][j] = image[i][j];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            float counter = 0, r = 0, g = 0, b = 0;

            for (int x = -1; x <= 1; x++)
            {
                for (int y = -1; y <= 1; y++)
                {
                    int ni = i + x;
                    int nj = j + y;

                    // IMPORTANTE: ni >= 0 y nj >= 0
                    if (ni >= 0 && ni < height && nj >= 0 && nj < width)
                    {
                        r += copy[ni][nj].rgbtRed;
                        g += copy[ni][nj].rgbtGreen;
                        b += copy[ni][nj].rgbtBlue;
                        counter++; // SOLO sumamos si el píxel existe
                    }
                }
            }
            image[i][j].rgbtRed = round(r / counter);
            image[i][j].rgbtGreen = round(g / counter);
            image[i][j].rgbtBlue = round(b / counter);
        }
    }
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    float Gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};

    float Gy[3][3] = {
        {-1, -2, -1},
        { 0,  0,  0},
        { 1,  2,  1},
    };

    RGBTRIPLE copy[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            float Gx_red = 0; float Gy_red = 0; float Gx_green = 0; float Gy_green = 0; float Gx_blue = 0; float Gy_blue = 0;
            for (int x = -1; x <= 1; x++)
            {
                for (int y = -1; y <= 1; y++)
                {
                    int coordenatesI = i + x;
                    int coordenatesJ = j + y;

                    if (coordenatesI >= 0 && coordenatesI < height && coordenatesJ >= 0 && coordenatesJ < width)
                    {
                        Gx_red += copy[coordenatesI][coordenatesJ].rgbtRed * Gx[x + 1][y + 1];
                        Gy_red += copy[coordenatesI][coordenatesJ].rgbtRed * Gy[x + 1][y + 1];

                        Gx_green += copy[coordenatesI][coordenatesJ].rgbtGreen * Gx[x + 1][y + 1];
                        Gy_green += copy[coordenatesI][coordenatesJ].rgbtGreen * Gy[x + 1][y + 1];

                        Gx_blue += copy[coordenatesI][coordenatesJ].rgbtBlue * Gx[x + 1][y + 1];
                        Gy_blue += copy[coordenatesI][coordenatesJ].rgbtBlue * Gy[x + 1][y + 1];
                    }

                }
            }

            float final_red = sqrt(Gx_red*Gx_red + Gy_red*Gy_red);
            float final_green = sqrt(Gx_green*Gx_green + Gy_green*Gy_green);
            float final_blue = sqrt(Gx_blue*Gx_blue + Gy_blue*Gy_blue);

            if (final_red > 255)
            {
                final_red = 255;
            }

            if (final_green > 255)
            {
                final_green = 255;
            }

            if (final_blue > 255)
            {
                final_blue = 255;
            }

            image[i][j].rgbtRed = round(final_red);
            image[i][j].rgbtGreen = round(final_green);
            image[i][j].rgbtBlue = round(final_blue);
        }
    }
    return;
}
