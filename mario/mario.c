#include <cs50.h>
#include <stdio.h>

void row(int n);

int main(void)
{

    int height;

    do
        height = get_int("What's the height? ");
    while (height <= 0 || height >= 8);

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < height - 1 - i; j++)
            printf(" ");
        row(i + 1);
        printf("  ");
        row(i + 1);
        printf("\n");
    }
}

void row(int n)
{
    for (int i = 0; i < n; i++)
        printf("#");
}

