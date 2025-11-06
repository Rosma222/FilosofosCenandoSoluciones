// Solución Naive al problema de los Filosofos cenando en C++
//cada invitado toma el palillo de su izq y espera a que el de su der quede libre
//Puede causar interbloqueo si todos toman el izq. al mismo tiempo.

#include <thread>
#include <mutex>
#include <chrono>
#include <iostream>
#include <vector>

class Philosopher {
private:
    std::mutex& left_fork_;
    std::mutex& right_fork_;
    const int id_;
    
    void eat() {
        std::cout << "Filosofo " << id_ << " comiendo...\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
    
    void think() {
        std::cout << "Filosofo " << id_ << " pensando...\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    
public:
    Philosopher(std::mutex& left_fork, std::mutex& right_fork, int id)
        : left_fork_(left_fork), right_fork_(right_fork), id_(id) {}
    
    void operator()(bool& simulation) {
        while(simulation) {
            // Adquirir tenedores (solución naive - puede causar deadlock)
            std::cout << "Filosofo " << id_ << " intentando tomar tenedor izquierdo\n";
            left_fork_.lock();
            std::cout << "Filosofo " << id_ << " toma tenedor izquierdo\n";
            
            std::cout << "Filosofo " << id_ << " intentando tomar tenedor derecho\n";
            right_fork_.lock();
            std::cout << "Filosofo " << id_ << " toma tenedor derecho\n";
            
            eat();
            
            // Liberar tenedores
            right_fork_.unlock();
            left_fork_.unlock();
            
            think();
        }
    }
};

int main() {
    const int NUM_PHILOSOPHERS = 5;
    std::vector<std::mutex> forks(NUM_PHILOSOPHERS);
    bool simulation = true;
    std::vector<std::thread> philosophers;
    
    std::cout << "Iniciando cena de Filosofos (solución naive)...\n";
    std::cout << "ADVERTENCIA: Esta solución puede causar deadlock!\n\n";
    
    // Crear Filosofos
    for(int i = 0; i < NUM_PHILOSOPHERS; ++i) {
        std::mutex& left_fork = forks[i];
        std::mutex& right_fork = forks[(i + 1) % NUM_PHILOSOPHERS];
        philosophers.emplace_back(Philosopher(left_fork, right_fork, i), std::ref(simulation));
    }
    
    // Dejar correr la simulación por un tiempo
    std::this_thread::sleep_for(std::chrono::seconds(10));
    
    std::cout << "\nTerminando simulación...\n";
    simulation = false;
    
    // Esperar a que todos los hilos terminen
    for(auto& philo : philosophers) {
        philo.join();
    }
    
    std::cout << "Simulación terminada.\n";
    return 0;
}

