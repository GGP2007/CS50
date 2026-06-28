#include <cs50.h>
#include <stdio.h>

int main(void)
{
    long num = get_long("Credit number: ");
    long n_copy = num; // Usamos copia para no perder el original
    int contador = 1;
    int suma_total = 0;

    while (n_copy > 0)
    {
        int digito = n_copy % 10; // coge la ultima cifra

        if (contador % 2 == 0) // Si es posición par (2da, 4ta...)
        {
            int producto = digito * 2;
            // Sumamos los dígitos del producto (ej: si es 12, suma 1 + 2)
            suma_total += (producto / 10) + (producto % 10);
        }
        else // Si es posición impar (1ra, 3ra...)
        {
            suma_total += digito;
        }

        n_copy /= 10; // Pasamos al siguiente dígito
        contador++; // suma 1 al contador, asi hace que "cuente" las cifras
    }
    if (suma_total % 10 == 0)
    {
        long comienzo = num;
        while (comienzo >= 100)
        {
            comienzo /= 10;
        }
        // Ahora 'comienzo' vale exactamente los dos primeros dígitos (ej: 34, 51, 40...)
        int primer_digito = comienzo / 10;
        int digitos_reales = contador - 1;

        if (digitos_reales == 15 && (comienzo == 34 || comienzo == 37))
        {
            printf("AMEX\n");
        }
        else if (digitos_reales == 16 && (comienzo >= 51 && comienzo <= 55))
        {
            printf("MASTERCARD\n");
        }
        else if ((digitos_reales == 13 || digitos_reales == 16) && primer_digito == 4)
        {
            printf("VISA\n");
        }
        else
        {
            printf("INVALID\n");
        }
    }
    else
    {
        printf("INVALID\n");
    }
}


