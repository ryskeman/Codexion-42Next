# CODEXION

## PARTE OBLIGATORIA:

- coders/
    - Makefile
        -NAME, all, clean, fclean, re
    -*.c
    -*.h


## ARGUMENTOS: 

- number_of_coders
- time_to_burnout
- time_to_compile
- time_to_debug
- time_to_refactor
- number_of_compiles_required
- dongle_cooldown
- scheduler


## FUNCIONES AUTORIZADAS:
- pthread_create, pthread_join, pthread_mutex_init,
pthread_mutex_lock, pthread_mutex_unlock, pthread_mutex_destroy,
pthread_cond_init,
pthread_cond_wait, pthread_cond_timedwait,
pthread_cond_broadcast,
pthread_cond_destroy, gettimeofday, usleep, write,
malloc, free,
printf, fprintf, strcmp, strlen, atoi, memset

*** NO LIBFT ***

## DESCRIPCION:

Personas que programan con hilos y mutexes(C).

## REGLAS:

- Cada programador(coder), se representa con un hilo (utilizando pthread_create)

- 1 dongle cada 2 coders (uno izquierda y otro derecha), si solo hay 1 coder debe haber 1 dongle.

- Proteccion de dongles duplicados con (pthread_mutex_t).
Puede utilizarse una variable de condición(pthread_cond_t)
para gestionar colas de espera

- Debe esperarse dongle_cooldown para volver a usar el dongle.

- El arbitraje justo es obligatorio (debe gestionarse prioridad según scheduler)
- FIFO -> solicitudes según orden de llegada.
- EDF -> solicitud a coder con deadline mas próximo. (last_compile_start + time_to_burnout)


- Nadie debe agotarse bajo el planificador edf.

- Debe existir un hilo monitor separado que detecte el agotamiento con precisión y detenga la simulación. El log de agotamiento debe imprimirse dentro de los 10 ms posteriores al momento real en que se produce.

- El registro debe estar serializado, de modo que nunca se mezclen dos mensajes en una misma línea (usa un mutex para proteger la salida).

- La simulación se detiene cuando alguien se agota o cuando todas las personas han compilado al menos number_of_compiles_required.

- FLAGS  -Wall -Wextra -Werror -pthread.

- Se debe implementar una cola de prioridad (heap) para la planificación FIFO/EDF.

- NO LEAKS


## PARAMETROS DE ENTRADA:

./codexion 4 800 200 200 100 5 50 edf
argv[0]: ./codexion
argv[1]: number_of_coders           (entero > 0)
argv[2]: time_to_burnout            (entero >= 0 o > 0)
argv[3]: time_to_compile            (entero >= 0)
argv[4]: time_to_debug              (entero >= 0)
argv[5]: time_to_refactor           (entero >= 0)
argv[6]: number_of_compiles_required (entero > 0)
argv[7]: dongle_cooldown            (entero >= 0)
argv[8]: scheduler                  ("fifo" o "edf")

