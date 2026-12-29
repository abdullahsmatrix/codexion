#include "codexion.h"

void free_sim(t_sim *sim)
{
    free(sim->dongles);
    free(sim->coders);
}

void destroy_sim(t_sim *sim)
{
    int no_of_coders = sim->parameters.no_of_coders;
    for (int i = 0; i < no_of_coders; i++)
    {
        pthread_mutex_destroy(&sim->dongles[i].mutex);
        pthread_cond_destroy(&sim->dongles[i].cond);
    }
    pthread_mutex_destroy(&sim->log_mutex);
    pthread_mutex_destroy(&sim->state_mutex);
    free_sim(sim);
}