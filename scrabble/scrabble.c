#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    string word[2];
    word[0] = get_string("Word: ");
    word[1] = get_string("Word: ");

    int sum1 = 0;
    int sum2 = 0;

    int POINTS[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

    for (int i = 0, n = strlen(word[0]); i < n; i++)
    {
        if (isalpha(word[0][i]))
        {
            char c = toupper(word[0][i]);
            int position = c - 'A';
            sum1 += POINTS[position];
        }
        else
        {
            continue;
        }
    }

    for (int i = 0, n = strlen(word[1]); i < n; i++)
    {
        if (isalpha(word[1][i]))
        {
            char c = toupper(word[1][i]);
            int position = c - 'A';
            sum2 += POINTS[position];
        }
        else
        {
            continue;
        }
    }

    if (sum1 > sum2)
    {
        printf("Player 1 wins with %i points", sum1);
    }
    else if (sum2 > sum1)
    {
        printf("Player 2 wins with %i points", sum2);
    }
    else
    {
        printf("Tie!");
    }
    printf("\n");
}
