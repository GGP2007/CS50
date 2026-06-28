#include <cs50.h>
#include <stdio.h>

int main(void)
{
    int change;
    do
    {
        change = get_int("Change owed: ");
    }
    while (change < 0);
    // no se pone += pq no hay nada a lo que sumar
    int coins25 = change / 25;
    change %= 25;

    int coins10 = change / 10;
    change %= 10;

    int coins5 = change / 5;
    change %= 5;

    int coins1 = change;

    printf("quarters: %i, dimes: %i, nickels: %i, pennies %i\n", coins25, coins10, coins5, coins1);
}
