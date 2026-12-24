#include <limits.h>
#include <string.h>
#include <unistd.h>

typedef enum e_sched { FIFO, EDF }
t_sched;


typedef struct s_params
{
    int n_coders;
    int t_burnout;
    int t_compile;
    int t_debug;
    int t_refactor;
    int n_compiles;
    int cooldown;
    t_sched sched;
}   t_params;

int parse_uint(const char *s, int *out)
{
    int n;
    int digit;

    if (!s || !*s || !out)
        return (-1);
    n = 0;
    while (*s)
    {
        if (*s < '0' || *s > '9')
            return (-1);
        digit = *s - '0';
        if (n > (INT_MAX - digit) / 10)
            return (-1);
        n = n * 10 + digit;
        s++;
    }
    *out = n;
    return (0);
}

int parse_args(int argc, char **argv, t_params *p)
{
    if (argc != 9 || !argv || !p)
        return (-1);
    if (parse_uint(argv[1], &p->n_coders) == -1
        || parse_uint(argv[2], &p->t_burnout) == -1
        || parse_uint(argv[3], &p->t_compile) == -1
        || parse_uint(argv[4], &p->t_debug) == -1
        || parse_uint(argv[5], &p->t_refactor) == -1
        || parse_uint(argv[6], &p->n_compiles) == -1
        || parse_uint(argv[7], &p->cooldown) == -1)
        return (-1);
    if (p->n_coders < 1)
        return (-1);
    if (strcmp(argv[8], "fifo") == 0)
        p->sched = FIFO;
    else if (strcmp(argv[8], "edf") == 0)
        p->sched = EDF;
    else
        return (-1);
    return (0);
}
