#include <stdlib.h>
# include "codexion.h"

int init_dongles(t_sim *sim){
    int no_of_coders = sim->parameters.no_of_coders;
    for (int i =0; i < no_of_coders; i++)
    {
        if (pthread_mutex_init(&sim->dongles[i].mutex, NULL) != 0)
	        return (-1);
        if (pthread_cond_init(&sim->dongles[i].cond, NULL) != 0)
            return (-1);
        
        sim->dongles[i].is_taken = 0;
        sim->dongles[i].available_at = 0;
        sim->dongles[i].queue.size = 0;
    }
    
    return 0;
}

int init_sim(t_sim *sim){
    sim->stop = 0;
    sim->dongles = NULL;
    sim->coders = NULL;
    sim->dongles = malloc(sizeof(t_dongle) * sim->parameters.no_of_coders);
    if (!sim->dongles) return (-1);
    sim->coders = malloc(sizeof(t_coder) * sim->parameters.no_of_coders);
    if (!sim->coders) return (-1);

    if (pthread_mutex_init(&sim->log_mutex, NULL) != 0)
        return (-1);
    if (pthread_mutex_init(&sim->state_mutex, NULL) != 0)
        return (-1);
    init_coders(sim);
    return (init_dongles(sim));
}

void init_coders(t_sim *sim)
{
    for (int i =0; i < sim->parameters.no_of_coders; i++)
    {
        sim->coders[i].id = i+1;
        sim->coders[i].compile_count = 0;
        sim->coders[i].sim = sim;
        sim->coders[i].left = &sim->dongles[i];
        sim->coders[i].right = &sim->dongles[(i+1) % sim->parameters.no_of_coders];
    }

}