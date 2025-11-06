#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <chrono>

const int N = 5;  // Número de filósofos

class FilosofosCenando {
private:
    enum Estado { PENSANDO, HAMBRIENTO, COMIENDO };
    std::vector<Estado> estados;
    std::vector<std::mutex> tenedores;
    std::mutex mutex_estado;
    
public:
    FilosofosCenando() : estados(N, PENSANDO), tenedores(N) {}
    
    void filosofo(int id) {
        while (true) {
            pensar(id);
            tomarTenedores(id);
            comer(id);
            soltarTenedores(id);
        }
    }
    
private:
    void pensar(int id) {
        std::cout << "Filósofo " << id << " está pensando\n";
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    
    void tomarTenedores(int id) {
        std::lock_guard<std::mutex> lock(mutex_estado);
        std::cout << "Filósofo " << id << " intenta tomar tenedores\n";
        
        estados[id] = HAMBRIENTO;
        
        // Intenta tomar ambos tenedores si los vecinos no están comiendo
        if (estados[(id + N - 1) % N] != COMIENDO && 
            estados[(id + 1) % N] != COMIENDO) {
            estados[id] = COMIENDO;
            tenedores[id].lock();
            tenedores[(id + 1) % N].lock();
        }
    }
    
    void comer(int id) {
        if (estados[id] == COMIENDO) {
            std::cout << "Filósofo " << id << " está comiendo\n";
            std::this_thread::sleep_for(std::chrono::seconds(2));
        }
    }
    
    void soltarTenedores(int id) {
        if (estados[id] == COMIENDO) {
            tenedores[id].unlock();
            tenedores[(id + 1) % N].unlock();
            estados[id] = PENSANDO;
        }
    }
};

int main() {
    FilosofosCenando mesa;
    std::vector<std::thread> filosofos;
    
    std::cout << "=== Simulación de Filósofos Cenando ===\n";
    
    // Crear los filósofos
    for (int i = 0; i < N; i++) {
        filosofos.emplace_back(&FilosofosCenando::filosofo, &mesa, i);
    }
    
    // Ejecutar por 30 segundos
    std::this_thread::sleep_for(std::chrono::seconds(30));
    
    return 0;
}