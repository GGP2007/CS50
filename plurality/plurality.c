#include <cs50.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h> // Importante para usar el tipo 'bool'

// Max número de candidatos
#define MAX 9

// Estructura de candidato
typedef struct
{
    string name;
    int votes;
}
candidate;

// Array global de candidatos
candidate candidates[MAX];

// Número de candidatos
int candidate_count;

// Prototipos de funciones (Obligatorios antes del main)
bool vote(string name);
void print_winner(void);

int main(int argc, string argv[])
{
    // Verificar uso correcto
    if (argc < 2)
    {
        printf("Usage: plurality [candidate ...]\n");
        return 1;
    }

    // Inicializar candidatos
    candidate_count = argc - 1;
    if (candidate_count > MAX)
    {
        printf("Maximum number of candidates is %i\n", MAX);
        return 2;
    }

    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i].name = argv[i + 1];
        candidates[i].votes = 0;
    }

    int voter_count = get_int("Number of voters: ");

    // Bucle de votación
    for (int i = 0; i < voter_count; i++)
    {
        string name = get_string("Vote: ");

        // Verificar voto inválido
        if (!vote(name))
        {
            printf("Invalid vote.\n");
        }
    }

    // Imprimir ganador
    print_winner();
}

// Actualiza los totales de votos
bool vote(string name)
{
    for (int i = 0; i < candidate_count; i++)
    {
        if (strcmp(name, candidates[i].name) == 0)
        {
            candidates[i].votes++;
            return true;
        }
    }
    return false;
}

// Imprime el ganador (o ganadores)
void print_winner(void)
{
    int max_votes = 0;

    // Encontrar el número máximo de votos
    for (int i = 0; i < candidate_count; i++)
    {
        if (candidates[i].votes > max_votes)
        {
            max_votes = candidates[i].votes;
        }
    }

    // Imprimir todos los candidatos que tengan ese máximo
    for (int i = 0; i < candidate_count; i++)
    {
        if (candidates[i].votes == max_votes)
        {
            printf("%s\n", candidates[i].name);
        }
    }
}
