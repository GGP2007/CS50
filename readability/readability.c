#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <math.h> // 1. ¡No olvides esta para poder usar round()!

int main(void)
{
    string text = get_string("Text: ");

    float words = 1;
    float letters = 0;
    float sentences = 0;

    for (int i = 0, n = strlen(text); i < n; i++)
    {
        if (text[i] == ' ')
        {
            words++;
        }
        else if (isalpha(text[i]))
        {
            letters++;
        }
        else if (text[i] == '.' || text[i] == '?' || text[i] == '!')
        {
            sentences++;
        }
    }

    float L = (letters / words) * 100;
    float S = (sentences / words) * 100;

    // 2. Aplicamos round() para que 7.6 sea 8
    int index = round(0.0588 * L - 0.296 * S - 15.8);

    // 3. Ajustamos los mensajes al formato oficial de CS50
    if (index < 1)
    {
        printf("Before Grade 1\n");
    }
    else if (index >= 16)
    {
        printf("Grade 16+\n");
    }
    else
    {
        printf("Grade %i\n", index);
    }
}
//It was a bright cold day in April, and the clocks were striking thirteen. Winston Smith, his chin nuzzled into his breast in an effort to escape the vile wind, slipped quickly through the glass doors of Victory Mansions, though not quickly enough to prevent a swirl of gritty dust from entering along with him.
