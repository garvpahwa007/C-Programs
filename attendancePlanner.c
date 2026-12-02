#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CLASSES 1000000L

/* Read and validate a whole number, retrying invalid input. */
static int read_number(
    const char *prompt,
    long minimum,
    long maximum,
    long *value)
{
    char line[128];

    for (;;)
    {
        char *end;
        long number;

        printf("%s", prompt);
        fflush(stdout);

        if (fgets(line, sizeof line, stdin) == NULL)
        {
            puts("\nInput closed. No plan generated.");
            return 0;
        }

        /* Discard oversized input so it cannot affect the next prompt. */
        if (strchr(line, '\n') == NULL && !feof(stdin))
        {
            int ch;

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                /* Discard the rest of the line. */
            }

            puts("Input is too long. Please enter a whole number.");
            continue;
        }

        errno = 0;
        number = strtol(line, &end, 10);

        if (end == line)
        {
            puts("Please enter a whole number.");
            continue;
        }

        /* Allow whitespace after the number. */
        while (isspace((unsigned char)*end))
        {
            end++;
        }

        if (errno == ERANGE ||
            *end != '\0' ||
            number < minimum ||
            number > maximum)
        {
            printf(
                "Please enter a whole number from %ld to %ld.\n",
                minimum,
                maximum);
            continue;
        }

        *value = number;
        return 1;
    }
}

int main(void)
{
    long total;
    long attended;
    long target;
    long long margin;

    puts("STUDENT ATTENDANCE PLANNER");
    puts("Plan ahead without guessing your attendance percentage.\n");

    if (!read_number(
            "Classes held (0-1000000): ",
            0,
            MAX_CLASSES,
            &total) ||
        !read_number(
            "Classes attended: ",
            0,
            total,
            &attended) ||
        !read_number(
            "Target percentage (1-100): ",
            1,
            100,
            &target))
    {
        return EXIT_FAILURE;
    }

    if (total == 0)
    {
        puts("\nCurrent attendance: N/A (no classes held yet).");
        puts("Start by attending your first class to meet your target.");
        return EXIT_SUCCESS;
    }

    printf(
        "\nCurrent attendance: %ld/%ld (%.2f%%)\n",
        attended,
        total,
        100.0 * (double)attended / (double)total);
    printf("Target: %ld%%\n", target);

    /*
     * Use exact integer arithmetic for decisions.
     * The displayed percentage is rounded, so it is not used here.
     */
    margin = 100LL * attended - (long long)target * total;

    if (margin >= 0)
    {
        long long can_miss = margin / target;

        puts("You are meeting your target.");
        printf(
            "You can miss %lld upcoming class(es) in a row "
            "and stay at or above your target.\n",
            can_miss);
    }
    else if (target == 100)
    {
        puts("A 100% target cannot be reached after missing a class.");
        puts(
            "Attend future classes to get closer, "
            "or choose a lower target.");
    }
    else
    {
        long long gain_per_class = 100 - target;

        /* Integer ceiling division gives the minimum classes needed. */
        long long needed =
            (-margin + gain_per_class - 1) / gain_per_class;

        printf(
            "Attend the next %lld class(es) in a row "
            "to reach your target.\n",
            needed);
    }

    puts("\nEstimate only: assumes every future class counts equally.");

    return EXIT_SUCCESS;
}