#include <iostream>
#include <fstream>
#include <vector>
#include <thread>
#include <string>

void salvar_log_caotico(int id, int linhas) {

    std::ofstream arquivo("log_artemis_caos.txt", std::ios::app);

    for (int i = 0; i <= linhas; ++i) {
        // Várias threads tentam enviar dados ao mesmo tempo (sem um lock)
        arquivo << "Thread ID: " << id << " - Registro de operacao Artemis II n: " << i << "\n";
    }
    arquivo.close();
}

int main() {
    const int num_threads = 20;
    const int linhas_por_thread = 50;
    std::vector<std::thread> threads;

    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back(salvar_log_caotico, i, linhas_por_thread);
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "Verifique a bagunca no arquivo." << std::endl;
    return 0;
}