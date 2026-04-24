#include <iostream>
#include <fstream>
#include <vector>
#include <thread>
#include <mutex>

std::mutex mtx; 

void salvar_log_seguro(int id, int linhas, std::ofstream& arquivo) {

    // Inicio da Secao Critica
    std::lock_guard<std::mutex> trava(mtx);

    for (int i = 0; i <= linhas; ++i) {

        arquivo << "Thread ID: " << id << " - Registro de operacao Artemis II n: " << i << "\n";

        // A trava e liberada automaticamente ao fim do escopo do loop
    }
}

int main() {
    const int num_threads = 20;
    const int linhas_por_thread = 50;
    std::vector<std::thread> threads;

    std::ofstream arquivo("log_artemis_seguro.txt");

    if (!arquivo.is_open()) return 1;

    std::cout << "Iniciando gravacao segura com Mutex..." << std::endl;

    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back(salvar_log_seguro, i, linhas_por_thread, std::ref(arquivo));
    }

    for (auto& t : threads) {
        t.join();
    }

    arquivo.close();
    std::cout << "As linhas foram gravadas no arquivo." << std::endl;

    return 0;
}