#include "codexion.h"

int	main(int argc, char **argv)
{
    t_params parameters;
    if (parse_args(argc, argv, &parameters) < 0){
        fprintf(stderr, "Invalid parameter!\n");
        return -1;
    }
    printf("%d\n", parameters.no_of_coders);
    printf("%d\n", parameters.time_to_burnout);
    printf("%d\n", parameters.time_to_compile);
    printf("%d\n", parameters.time_to_debug);
    printf("%d\n", parameters.time_to_refactor);
    printf("%d\n", parameters.no_of_compiles);
    printf("%d\n", parameters.dongle_cooldown);
    printf("%d\n", parameters.scheduler);
    return (0);
}