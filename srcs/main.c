#include "codexion.h"

int	main(int argc, char **argv)
{
    t_sim sim;
    if (parse_args(argc, argv, &sim.parameters) < 0){
        fprintf(stderr, "Invalid parameter!\n");
        return -1;
    }
    
    if (init_sim(&sim) < 0)
    {
        fprintf(stderr, "Simulation initialization failed!\n");
        free_sim(&sim);
        return (1);
    }

    ///simulation initialized and we would run it from here...


    destroy_sim(&sim);
    return (0);
}