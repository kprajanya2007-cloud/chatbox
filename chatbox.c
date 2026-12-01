#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#define MAX 256

/* convert string to lowercase */
void to_lower(char *s) {
    for (; *s; s++) *s = (char)tolower((unsigned char)*s);
}

/* check whole word match (so "hi" does not match "this") */
int has_word(const char *text, const char *word) {
    size_t len = strlen(word);
    const char *p = text;
    while ((p = strstr(p, word)) != NULL) {
        int left_ok = (p == text) || !isalnum((unsigned char)p[-1]);
        int right_ok = !isalnum((unsigned char)p[len]);
        if (left_ok && right_ok) return 1;
        p++;
    }
    return 0;
}

/* try to solve maths like 12*5 or 10 / 4 */
int try_maths(const char *msg, double *result) {
    const char *p = msg;
    while (*p && !isdigit((unsigned char)*p)) p++;   /* skip to first digit */
    double a, b;
    char op;
    if (sscanf(p, "%lf %c %lf", &a, &op, &b) != 3) return 0;
    switch (op) {
        case '+': *result = a + b; return 1;
        case '-': *result = a - b; return 1;
        case '*': *result = a * b; return 1;
        case '/':
            if (b == 0) return -1;                   /* divide by zero */
            *result = a / b;
            return 1;
    }
    return 0;
}

int main(void) {
    char input[MAX], lower[MAX], name[64] = "";
    const char *jokes[] = {
        "Why do programmers prefer dark mode? Because light attracts bugs.",
        "Why was the computer cold? It left its Windows open.",
        "There are 10 types of people: those who know binary and those who don't."
    };
    int njokes = sizeof(jokes) / sizeof(jokes[0]);

    srand((unsigned)time(NULL));

    printf("=== Chatbox AI (C) ===\n");
    printf("Try: hello, time, date, joke, 12*5, my name is Ravi, bye\n\n");

    while (1) {
        printf("You: ");
        if (fgets(input, MAX, stdin) == NULL) break;
        input[strcspn(input, "\n")] = '\0';          /* remove newline */
        if (input[0] == '\0') continue;

        strcpy(lower, input);
        to_lower(lower);

        printf("Bot: ");

        /* maths */
        double res;
        int m = try_maths(input, &res);
        if (m == 1) {
            printf("Answer = %g\n\n", res);
            continue;
        } else if (m == -1) {
            printf("Cannot divide by zero.\n\n");
            continue;
        }

        if (has_word(lower, "bye") || has_word(lower, "exit") || has_word(lower, "quit")) {
            printf("Goodbye! Have a nice day.\n");
            break;
        }
        else if (strstr(lower, "my name is ")) {
            const char *start = input + (strstr(lower, "my name is ") - lower) + 11;
            snprintf(name, sizeof(name), "%s", start);
            printf("Nice to meet you, %s!\n", name);
        }
        else if (strstr(lower, "what is my name") || strstr(lower, "who am i")) {
            if (name[0]) printf("Your name is %s.\n", name);
            else printf("You haven't told me your name yet.\n");
        }
        else if (has_word(lower, "hello") || has_word(lower, "hi") || has_word(lower, "hey")) {
            if (name[0]) printf("Hello %s! How can I help you?\n", name);
            else printf("Hello! How can I help you?\n");
        }
        else if (strstr(lower, "how are you")) {
            printf("I'm fine, thank you! How are you?\n");
        }
        else if (strstr(lower, "your name") || strstr(lower, "who are you")) {
            printf("I am a chatbot written in C.\n");
        }
        else if (has_word(lower, "time")) {
            time_t t = time(NULL);
            char buf[64];
            strftime(buf, sizeof(buf), "%I:%M %p", localtime(&t));
            printf("The time is %s\n", buf);
        }
        else if (has_word(lower, "date") || has_word(lower, "today")) {
            time_t t = time(NULL);
            char buf[64];
            strftime(buf, sizeof(buf), "%A, %d %B %Y", localtime(&t));
            printf("Today is %s\n", buf);
        }
        else if (has_word(lower, "joke")) {
            printf("%s\n", jokes[rand() % njokes]);
        }
        else if (has_word(lower, "help")) {
            printf("I can: greet, tell time/date, tell jokes, solve maths (12*5), remember your name.\n");
        }
        else {
            printf("I don't understand yet. Type 'help' to see what I can do.\n");
        }
        printf("\n");
    }
    return 0;
}