#include <cs50.h>
#include <stdio.h>
#include <string.h>

// Máximos permitidos
#define MAX 9

// Estructura para los pares de candidatos
typedef struct
{
    int winner;
    int loser;
} pair;

// --- VARIABLES GLOBALES (Esto faltaba) ---
string candidates[MAX];
int preferences[MAX][MAX];
bool locked[MAX][MAX];
pair pairs[MAX * (MAX - 1) / 2];
int pair_count;
int candidate_count;

// --- PROTOTIPOS ---
bool vote(int rank, string name, int ranks[]);
void record_preferences(int ranks[]);
void add_pairs(void);
void sort_pairs(void);
void lock_pairs(void);
bool makes_circle(int perdedor, int ganador_original);
void print_winner(void);

int main(int argc, string argv[])
{
    if (argc < 2)
    {
        printf("Usage: tideman [candidate ...]\n");
        return 1;
    }

    candidate_count = argc - 1;
    if (candidate_count > MAX)
    {
        candidate_count = MAX;
    }

    // Inicializar matrices
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i] = argv[i + 1];
        for (int j = 0; j < candidate_count; j++)
        {
            preferences[i][j] = 0;
            locked[i][j] = false;
        }
    }

    int num_voters = get_int("Number of voters: ");
    for (int j = 0; j < num_voters; j++)
    {
        int ranks[candidate_count];
        for (int rank = 0; rank < candidate_count; rank++) // Corregido k++ por rank++
        {
            string name = get_string("Rank %i: ", rank + 1);
            if (!vote(rank, name, ranks))
            {
                printf("Invalid vote.\n");
                return 3;
            }
        }
        record_preferences(ranks);
    }

    add_pairs();
    sort_pairs();
    lock_pairs();
    print_winner();

    return 0;
}

bool vote(int rank, string name, int ranks[])
{
    for (int i = 0; i < candidate_count; i++)
    {
        if (strcmp(candidates[i], name) == 0)
        {
            ranks[rank] = i;
            return true;
        }
    }
    return false;
}

void record_preferences(int ranks[])
{
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = i + 1; j < candidate_count; j++)
        {
            preferences[ranks[i]][ranks[j]]++;
        }
    }
}

void add_pairs(void)
{
    pair_count = 0;
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            if (preferences[i][j] > preferences[j][i])
            {
                pairs[pair_count].winner = i;
                pairs[pair_count].loser = j;
                pair_count++;
            }
        }
    }
}

void sort_pairs(void)
{
    for (int i = 0; i < pair_count; i++)
    {
        for (int j = i + 1; j < pair_count; j++)
        {
            int m_i = preferences[pairs[i].winner][pairs[i].loser] - preferences[pairs[i].loser][pairs[i].winner];
            int m_j = preferences[pairs[j].winner][pairs[j].loser] - preferences[pairs[j].loser][pairs[j].winner];

            if (m_j > m_i)
            {
                pair temp = pairs[i];
                pairs[i] = pairs[j];
                pairs[j] = temp;
            }
        }
    }
}

void lock_pairs(void)
{
    for (int i = 0; i < pair_count; i++)
    {
        if (!makes_circle(pairs[i].loser, pairs[i].winner)) // Ojo aquí: perdedor busca al ganador
        {
            locked[pairs[i].winner][pairs[i].loser] = true;
        }
    }
}

bool makes_circle(int perdedor, int ganador_original)
{
    if (perdedor == ganador_original)
    {
        return true;
    }

    for (int i = 0; i < candidate_count; i++)
    {
        if (locked[perdedor][i])
        {
            if (makes_circle(i, ganador_original))
            {
                return true;
            }
        }
    }
    return false;
}

void print_winner(void)
{
    for (int j = 0; j < candidate_count; j++)
    {
        bool alguien_le_gana = false;
        for (int i = 0; i < candidate_count; i++)
        {
            if (locked[i][j])
            {
                alguien_le_gana = true;
                break;
            }
        }

        if (!alguien_le_gana)
        {
            printf("%s\n", candidates[j]);
            return;
        }
    }
}
