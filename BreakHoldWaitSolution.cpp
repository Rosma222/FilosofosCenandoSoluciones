#include <thread>
#include <mutex>
#include <chrono>
#include <iostream>
#include <vector>

void philosopher(int id, std::mutex& left_fork, std::mutex& right_fork, bool& running) {
    while(running) {
        // Intentar tomar ambos tenedores atómicamente
        std::cout << "Filosofo " << id << " intentando tomar tenedores\n";
        
        {
            // Bloque para controlar el scope de los locks
            std::unique_lock<std::mutex> left_lock(left_fork, std::defer_lock);
            std::unique_lock<std::mutex> right_lock(right_fork, std::defer_lock);
            std::lock(left_lock, right_lock);
            
            std::cout << "Filosofo " << id << " comiendo\n";
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
        
        std::cout << "Filosofo " << id << " pensando\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}

int main() {
    const int N = 5; // Número de Filosofos
    std::vector<std::mutex> forks(N);
    bool running = true;
    std::vector<std::thread> philosophers;
    
    std::cout << "=== Solución: Romper Hold-and-Wait ===\n";
    
    // Crear los Filosofos
    for(int i = 0; i < N; ++i) {
        philosophers.emplace_back(philosopher, i, 
                                std::ref(forks[i]), 
                                std::ref(forks[(i + 1) % N]), 
                                std::ref(running));
    }
    
    // Ejecutar por 15 segundos
    std::this_thread::sleep_for(std::chrono::seconds(15));
    running = false;
    
    // Esperar a que terminen todos los hilos
    for(auto& p : philosophers) {
        p.join();
    }
    
    std::cout << "Simulación terminada\n";
    return 0;
}