//Solución de Stallings, evita interbloqueo usando hilos, mutex y semáforos.
//permite que máx 4 filósofos estén sentados al mismo tiempo. Esto se implementa con un semáforo 
//No hay interbloqueo ya que siempre hay al menos 1 tenedor libre.
//Inanición poco probale, puede ocurrir si un filósofo es repetidamente desplazado o no se le da turno.
//Rompe con la espera circular. Al haber un tenedor libre siempre, no puede formarse un ciclo de espera.

#include <iostream>
#include <thread>
#include <mutex>
#include <semaphore.h>
#include <vector>
#include <chrono>
#include <random>

const int NUM_FILOSOFOS = 5;
std::mutex tenedores[NUM_FILOSOFOS];
sem_t mesa; // Controla cuántos filósofos pueden sentarse

void filosofo(int id) {
    int izq = id;
    int der = (id + 1) % NUM_FILOSOFOS;

    while (true) {
        std::cout << "Filosofo " << id << " esta pensando.\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        sem_wait(&mesa); // Intenta sentarse (máx 4)
        // Tomar tenedores
        tenedores[izq].lock();
        std::cout << "Filosofo " << id << " tomo tenedor izquierdo.\n";
        tenedores[der].lock();
        std::cout << "Filosofo " << id << " tomo tenedor derecho.\n";
        // Comer
        std::cout << "Filosofo " << id << " esta comiendo.\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        // Soltar tenedores
        tenedores[der].unlock();
        tenedores[izq].unlock();
        sem_post(&mesa); // Se levanta de la mesa
    }
}

int main() {
    sem_init(&mesa, 0, NUM_FILOSOFOS - 1); // Máximo 4 filósofos
    std::vector<std::thread> filosofos;
    for (int i = 0; i < NUM_FILOSOFOS; ++i) {
        filosofos.emplace_back(filosofo, i);
    }

    for (auto& f : filosofos) {
        f.join();
    }

    sem_destroy(&mesa);
    return 0;
}