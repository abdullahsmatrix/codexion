#include "codexion.h"

int is_stopped(t_sim *sim)
{
    int stop;
    pthread_mutex_lock(&sim->state_mutex);
    stop = sim->stop;
    pthread_mutex_unlock(&sim->state_mutex);
    return (stop);
}

void set_stop(t_sim *sim)
{
    pthread_mutex_lock(&sim->state_mutex);
    sim->stop = 1;
    pthread_mutex_unlock(&sim->state_mutex);   
}

void log_state(t_coder *coder, const char *message)
{
    long time;
    pthread_mutex_lock(&coder->sim->log_mutex);
    if(!is_stopped(coder->sim))
    {
        time = get_time_ms() - coder->sim->start_time;
        printf("%ld %d %s\n", time, coder->id, message);
    }
    pthread_mutex_unlock(&coder->sim->log_mutex);
}