/*
 * ================================================================
 * ARITHMETIC CHALLENGE GAME
 * KPR Institute of Engineering and Technology, Coimbatore
 * Course : U25RCSG01 - C Programming | Team Mini-Project
 * Team   : Vanguard X
 * ================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TOTAL_QUESTIONS 10   /* questions in one round */
#define NAME_SIZE 50         /* maximum characters in a name */

/* ---------- Structure: one player's session details ---------- */
struct Player
{
    char name[NAME_SIZE];
    int rounds;       /* rounds completed */
    int totalScore;   /* marks across all rounds */
    int bestScore;    /* highest score in any round */
};

/* ---------- Structure: one arithmetic question ---------- */
struct Question
{
    int a;         /* first operand */
    int b;         /* second operand */
    char op;       /* + - x / */
    int correct;   /* correct answer */
    int given;     /* player's answer */
};

/* ---------- Function prototypes ---------- */
void showBanner(void);
void clearInputBuffer(void);
void readName(char name[], int size);
int  readInteger(void);
int  readChoice(int min, int max);
int  randomRange(int low, int high);
void generateQuestion(struct Question *q, int level, int opChoice);
int  askQuestion(int qNo, struct Question *q);
void showPerformance(char name[], int level, int score);
void showRevisionList(struct Question qs[]);
int  askPlayAgain(void);
void updateSession(struct Player *p, int score);
void showSessionSummary(struct Player p);

int main(void)
{
    struct Player player = {"", 0, 0, 0};
    struct Question questions[TOTAL_QUESTIONS];
    int level, opChoice, score, i;
    int playAgain = 1;

    srand((unsigned int) time(NULL));      /* seed once */

    showBanner();
    readName(player.name, NAME_SIZE);
    printf("\nWelcome, %s! Let's test your arithmetic skills.\n", player.name);

    while (playAgain == 1)                 /* game loop: one round each */
    {
        printf("\nSelect difficulty level:\n");
        printf("  1. Easy   (numbers up to 10)\n");
        printf("  2. Medium (numbers up to 50)\n");
        printf("  3. Hard   (numbers up to 100)\n");
        printf("Enter level (1-3): ");
        level = readChoice(1, 3);

        printf("\nSelect operation:\n");
        printf("  1. Addition (+)        2. Subtraction (-)\n");
        printf("  3. Multiplication (x)  4. Division (/)\n");
        printf("  5. Mixed\n");
        printf("Enter choice (1-5): ");
        opChoice = readChoice(1, 5);

        score = 0;
        printf("\n------------- ROUND START -------------\n");

        for (i = 0; i < TOTAL_QUESTIONS; i++)      /* question loop */
        {
            generateQuestion(&questions[i], level, opChoice);
            score = score + askQuestion(i + 1, &questions[i]);
        }

        showPerformance(player.name, level, score);
        showRevisionList(questions);
        updateSession(&player, score);

        playAgain = askPlayAgain();
    }

    showSessionSummary(player);
    return 0;
}

/* Prints the title banner and the rules of the game */
void showBanner(void)
{
    printf("==========================================\n");
    printf("       ARITHMETIC CHALLENGE GAME\n");
    printf("==========================================\n");
    printf("  Answer %d questions. 1 mark for each\n", TOTAL_QUESTIONS);
    printf("  correct answer. Good luck!\n");
    printf("==========================================\n");
}

/* Removes leftover characters up to the end of the current line */
void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* discard character */
    }
}

/* Reads the player's name; asks again if it is empty or only spaces */
void readName(char name[], int size)
{
    int length, i, letters;
    while (1)
    {
        letters = 0;
        printf("Enter your name: ");
        if (fgets(name, size, stdin) == NULL)      /* input ended */
        {
            strcpy(name, "Player");
            return;
        }

        length = (int) strlen(name);
        if (length > 0 && name[length - 1] == '\n')
        {
            name[length - 1] = '\0';
            length = length - 1;
        }
        else
        {
            clearInputBuffer();                    /* name was too long */
        }

        for (i = 0; i < length; i++)
        {
            if (name[i] != ' ' && name[i] != '\t')
                letters = letters + 1;
        }
        if (letters > 0)
            return;
        printf("Name cannot be empty. Please try again.\n");
    }
}

/* Reads one whole number typed alone on a line.
   Letters, decimals (7.5) or extra text (12abc) are rejected. */
int readInteger(void)
{
    int value, result;
    char next;

    while (1)
    {
        result = scanf("%d%c", &value, &next);

        if (result == 2 && next == '\n')
            return value;
        if (result == 1)                           /* number at end of input */
            return value;
        if (result == EOF)
        {
            printf("\nNo more input. Exiting.\n");
            exit(0);
        }
        if (result == 0 || next != '\n')
            clearInputBuffer();
        printf("Invalid input! Please enter a whole number: ");
    }
}

/* Reads a whole number and repeats until it lies between min and max */
int readChoice(int min, int max)
{
    int value = readInteger();
    while (value < min || value > max)
    {
        printf("Out of range! Choose between %d and %d: ", min, max);
        value = readInteger();
    }
    return value;
}

/* Returns a random whole number from low to high (both included) */
int randomRange(int low, int high)
{
    return low + rand() % (high - low + 1);
}

/* Builds one random question for the chosen level and operation */
void generateQuestion(struct Question *q, int level, int opChoice)
{
    int maxNum, maxMul, quotient;
    int op = opChoice;

    switch (level)                                 /* difficulty settings */
    {
        case 1:  maxNum = 10;  maxMul = 10; break;
        case 2:  maxNum = 50;  maxMul = 12; break;
        default: maxNum = 100; maxMul = 20; break;
    }

    if (op == 5)                                   /* mixed: pick any of 1-4 */
        op = randomRange(1, 4);

    switch (op)
    {
        case 1:                                    /* addition */
            q->a = randomRange(1, maxNum);
            q->b = randomRange(1, maxNum);
            q->op = '+';
            q->correct = q->a + q->b;
            break;
        case 2:                                    /* subtraction, never negative */
            q->a = randomRange(1, maxNum);
            q->b = randomRange(1, maxNum);
            if (q->b > q->a)
            {
                int temp = q->a;
                q->a = q->b;
                q->b = temp;
            }
            q->op = '-';
            q->correct = q->a - q->b;
            break;
        case 3:                                    /* multiplication */
            q->a = randomRange(2, maxMul);
            q->b = randomRange(2, maxMul);
            q->op = 'x';
            q->correct = q->a * q->b;
            break;
        default:                                   /* division, exact answers only */
            q->b = randomRange(2, maxMul);
            quotient = randomRange(1, maxMul);
            q->a = q->b * quotient;
            q->op = '/';
            q->correct = quotient;
            break;
    }
    q->given = 0;
}

/* Asks one question, stores the reply, returns 1 if correct else 0 */
int askQuestion(int qNo, struct Question *q)
{
    printf("Q%-2d: %d %c %d = ", qNo, q->a, q->op, q->b);
    q->given = readInteger();

    if (q->given == q->correct)
    {
        printf("      Correct! +1 mark\n");
        return 1;
    }
    printf("      Wrong! Correct answer is %d\n", q->correct);
    return 0;
}

/* Displays the final score, percentage and a performance remark */
void showPerformance(char name[], int level, int score)
{
    float percentage = (score * 100.0f) / TOTAL_QUESTIONS;
    const char *levelName;

    if (level == 1)
        levelName = "Easy";
    else if (level == 2)
        levelName = "Medium";
    else
        levelName = "Hard";

    printf("\n================ RESULT ================\n");
    printf("  Player     : %s\n", name);
    printf("  Level      : %s\n", levelName);
    printf("  Score      : %d / %d\n", score, TOTAL_QUESTIONS);
    printf("  Percentage : %.1f%%\n", percentage);

    if (score == TOTAL_QUESTIONS)
        printf("  Performance: EXCELLENT! Perfect score!\n");
    else if (score >= 8)
        printf("  Performance: VERY GOOD!\n");
    else if (score >= 5)
        printf("  Performance: GOOD. Keep practising.\n");
    else
        printf("  Performance: NEEDS IMPROVEMENT. Try again.\n");
    printf("========================================\n");
}

/* Lists every question answered wrongly, with the right answer */
void showRevisionList(struct Question qs[])
{
    int i, wrong = 0;

    for (i = 0; i < TOTAL_QUESTIONS; i++)
    {
        if (qs[i].given != qs[i].correct)
        {
            if (wrong == 0)
                printf("  Questions to revise:\n");
            printf("    %d %c %d = %d (you answered %d)\n",
                   qs[i].a, qs[i].op, qs[i].b, qs[i].correct, qs[i].given);
            wrong = wrong + 1;
        }
    }
    if (wrong == 0)
        printf("  No mistakes in this round. Well done!\n");
}

/* Asks whether to play again; accepts only y/Y or n/N */
int askPlayAgain(void)
{
    char choice;
    while (1)
    {
        printf("\nDo you want to play again? (y/n): ");
        if (scanf(" %c", &choice) != 1)
            return 0;                              /* end of input: stop */
        clearInputBuffer();

        if (choice == 'y' || choice == 'Y')
            return 1;
