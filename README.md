# Philosophers

## English
The classic dining philosophers problem: philosophers sit around a table and share forks; each one must eat before dying of hunger. Each philosopher is a thread, and each fork is protected by a mutex.

**Skills:** C, multithreading (`pthread`), mutexes, race conditions, deadlock prevention, precise timing.

## Français
Le problème classique du dîner des philosophes : des philosophes autour d'une table se partagent des fourchettes, et chacun doit manger avant de mourir de faim. Chaque philosophe est un thread et chaque fourchette est protégée par un mutex.

**Compétences :** C, multithreading (`pthread`), mutex, data races, prévention des interblocages, gestion précise du temps.

```bash
make
./philo 5 800 200 200      # philosophers, time to die, eat, sleep (ms)
```
