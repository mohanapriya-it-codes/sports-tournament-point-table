
#include <stdio.h>
#include <string.h>

#define MAX 10

// Common structure used by all modules
struct Team
{
    char name[30];
    int played;
    int wins;
    int losses;
    int draws;
    int points;
};


// Function declarations
void registerTeams(struct Team t[], int *n);
void displayTeams(struct Team t[], int n);
void recordMatches(struct Team t[], int n);
void updatePoints(struct Team t[], int a, int b, int result);
void sortTeams(struct Team t[], int n);
void displayTable(struct Team t[], int n);


// ==================================================
// MODULE 1 - MOHANAPRIYA
// TEAM REGISTRATION MODULE
// ==================================================

void registerTeams(struct Team t[], int *n)
{
    int i;

    printf("\nEnter number of teams (max %d): ", MAX);
    scanf("%d", n);

    if(*n < 2 || *n > MAX)
    {
        printf("Invalid number of teams!\n");
        *n = 0;
        return;
    }

    for(i = 0; i < *n; i++)
    {
        printf("\nEnter team %d name: ", i + 1);
        scanf(" %29[^\n]", t[i].name);

        t[i].played = 0;
        t[i].wins = 0;
        t[i].losses = 0;
        t[i].draws = 0;
        t[i].points = 0;
    }

    printf("\nTeam registration completed successfully!\n");

    printf("\nRegistered Teams:\n");

    for(i = 0; i < *n; i++)
    {
        printf("%d. %s\n", i + 1, t[i].name);
    }
}


// ==================================================
// MODULE 2 - MONIKKA
// MATCH MANAGEMENT MODULE
// ==================================================

void displayTeams(struct Team t[], int n)
{
    int i;

    printf("\nRegistered Teams:\n");

    for(i = 0; i < n; i++)
    {
        printf("%d. %s\n", i + 1, t[i].name);
    }
}

void recordMatches(struct Team t[], int n)
{
    int i, matches;
    int a, b, result;

    printf("\nEnter number of matches: ");
    scanf("%d", &matches);

    if(matches < 0)
    {
        printf("Invalid number of matches!\n");
        return;
    }

    for(i = 0; i < matches; i++)
    {
        displayTeams(t, n);

        printf("\nMatch %d\n", i + 1);

        printf("Enter first team number: ");
        scanf("%d", &a);

        printf("Enter second team number: ");
        scanf("%d", &b);

        if(a < 1 || a > n || b < 1 || b > n || a == b)
        {
            printf("Invalid team selection!\n");
            i--;
            continue;
        }

        printf("\n1. Team %s wins\n", t[a-1].name);
        printf("2. Team %s wins\n", t[b-1].name);
        printf("3. Draw\n");

        printf("Enter result: ");
        scanf("%d", &result);

        if(result < 1 || result > 3)
        {
            printf("Invalid match result!\n");
            i--;
            continue;
        }

        // Calling Module 3
        updatePoints(t, a, b, result);

        printf("\nMatch result recorded successfully!\n");
    }
}


// ==================================================
// MODULE 3 - NEERAJ
// POINTS MANAGEMENT MODULE
// ==================================================

void updatePoints(struct Team t[], int a, int b, int result)
{
    a--;
    b--;

    if(result == 1)
    {
        t[a].played++;
        t[b].played++;

        t[a].wins++;
        t[b].losses++;

        t[a].points += 3;
    }
    else if(result == 2)
    {
        t[a].played++;
        t[b].played++;

        t[b].wins++;
        t[a].losses++;

        t[b].points += 3;
    }
    else if(result == 3)
    {
        t[a].played++;
        t[b].played++;

        t[a].draws++;
        t[b].draws++;

        t[a].points++;
        t[b].points++;
    }
    else
    {
        printf("Invalid match result!\n");
    }
}


// ==================================================
// MODULE 4 - SHAKTHI
// STANDINGS AND RANKING MODULE
// ==================================================

void sortTeams(struct Team t[], int n)
{
    int i, j;
    struct Team temp;

    for(i = 0; i < n - 1; i++)
    {
        for(j = 0; j < n - i - 1; j++)
        {
            if(t[j].points < t[j+1].points ||
              (t[j].points == t[j+1].points &&
               t[j].wins < t[j+1].wins))
            {
                temp = t[j];
                t[j] = t[j+1];
                t[j+1] = temp;
            }
        }
    }
}

void displayTable(struct Team t[], int n)
{
    int i;

    sortTeams(t, n);

    printf("\n========== FINAL POINTS TABLE ==========\n");

    printf("\nRank\tTeam\t\tPlayed\tWins\tLosses\tDraws\tPoints\n");

    for(i = 0; i < n; i++)
    {
        printf("%d\t%-15s\t%d\t%d\t%d\t%d\t%d\n",
               i + 1,
               t[i].name,
               t[i].played,
               t[i].wins,
               t[i].losses,
               t[i].draws,
               t[i].points);
    }

    printf("\nStandings and ranking displayed successfully!\n");
}


// ==================================================
// MAIN FUNCTION
// INTEGRATION OF ALL FOUR MODULES
// ==================================================

int main()
{
    struct Team t[MAX];
    int n = 0;

    printf("========================================\n");
    printf("     SPORTS TOURNAMENT POINT TABLE\n");
    printf("========================================\n");

    // Module 1: Team Registration
    registerTeams(t, &n);

    if(n == 0)
    {
        return 0;
    }

    // Module 2: Match Management
    recordMatches(t, n);

    // Module 3 is called inside recordMatches()
    // to calculate points and update statistics.

    // Module 4: Standings and Ranking
    displayTable(t, n);

    return 0;
}
