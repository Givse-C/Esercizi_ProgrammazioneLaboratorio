#include <iostream>
#include <vector>

class BookstoreManager {
public:
    BookstoreManager()  {}
    ~BookstoreManager() {}

    // 1. Inserimento ordinato (Decrescente per copie, Crescente per ID)
    void aggiungi_libro(int copie_iniziali);

    // 2. Modifica valore SENZA BREAK e riordina
    void registra_vendite(int id_cercato, int nuove_copie);

    // 3. Gestione k > size e riduzione con limite a 0
    void applica_reso_bestseller(int riduzione, int k);

    // 4. Fusione di due elementi, cancellazione di uno dei due SENZA BREAK
    void fondi_autori( int id_destinazione, int id_sorgente);

    // 5. Calcolo somma dei libri con copie vendute > n
    int somma_copie(int n) const;

    void print() const {
        if(catalogo.empty()) { std::cout << "Catalogo vuoto." << std::endl; return; }
        for (const auto& l : catalogo) {
            std::cout << "Libro ID: " << l.id << " [Copie: " << l.copie_vendute << "] | ";
        }
        std::cout << std::endl;
    }

private:
    struct Libro {
        unsigned int copie_vendute;
        unsigned int id;
    };
    std::vector<Libro> catalogo;
    unsigned int n_id = 0;
    

    // Funzione di ordinamento: decrescente per copie, crescente per ID a parità di copie
    void sorter(){
        if(catalogo.empty()) return;

        for(int i = 0; i < catalogo.size(); i++){
            for(int j = 1; j < catalogo.size(); j++){
                if(catalogo[j - 1].copie_vendute < catalogo[j].copie_vendute || 
                    (catalogo[j - 1].copie_vendute == catalogo[j].copie_vendute && catalogo[j - 1].id > catalogo[j].id)){
                        Libro tmp = catalogo[j];
                        catalogo[j] = catalogo[j-1];
                        catalogo[j-1] = tmp;
                    }
            }
        }
    }
};

// ---- IMPLEMENTA I METODI QUI SOTTO ----

void BookstoreManager::aggiungi_libro(int copie_iniziali) {
    Libro n_book;
    n_book.copie_vendute = copie_iniziali;

    n_book.id = n_id;
    n_id++;

    catalogo.push_back(n_book);

    sorter();
}

void BookstoreManager::registra_vendite(int id_cercato, int nuove_copie) {
    for(int i = 0; i < catalogo.size(); i++){
        if(catalogo[i].id == id_cercato){
            catalogo[i].copie_vendute += nuove_copie;   //aggiunge le nuove copie vendute
        }
    }
    sorter();
}

//[applica reso ai primi k libri in classifica (i bestseller) con id pari]
void BookstoreManager::applica_reso_bestseller(int riduzione, int k) {
    if(k <= 0 || riduzione <= 0) return;

    if(k > (int)catalogo.size()){
        for(int i = 0; i < catalogo.size(); i++){
            if(catalogo[i].id % 2 == 0){
                if((unsigned int)riduzione < catalogo[i].copie_vendute)
                    catalogo[i].copie_vendute -= riduzione;
                else    
                    catalogo[i].copie_vendute = 0;
            }
        }
    }else{
        int i = 0; //il catalogo è decrescente: i bestseller sono in testa
        while(k > 0 && i < (int)catalogo.size()){
            if(catalogo[i].id % 2 == 0){
                if((unsigned int)riduzione <= catalogo[i].copie_vendute)
                    catalogo[i].copie_vendute -= riduzione;
                else    
                    catalogo[i].copie_vendute = 0;

                k--;
            }
            
            i++;
        }
    }
    sorter(); //le riduzioni possono cambiare la classifica
}

void BookstoreManager::fondi_autori(int id_destinazione, int id_sorgente) {
    if(id_destinazione == id_sorgente) return;

    int pos_sorg = -1;
    int pos_dest = -1;

    
    for (int i = 0; i < catalogo.size(); i++) {
        if (catalogo[i].id == id_destinazione) {
            pos_dest = i;
        }
        if (catalogo[i].id == id_sorgente) {
            pos_sorg = i;
        }
    }

    if(pos_dest != -1 && pos_sorg != -1){
        catalogo[pos_dest].copie_vendute += catalogo[pos_sorg].copie_vendute;

        Libro tmp = catalogo[pos_sorg];
        catalogo[pos_sorg] = catalogo[catalogo.size() - 1];
        catalogo[catalogo.size() - 1] = tmp;

        catalogo.pop_back();

        sorter();
    }else{
        return;
    }

    
}

int BookstoreManager::somma_copie(int n) const {
    int sum = 0;
    for(int i = 0; i < catalogo.size(); i++){
        if((int)catalogo[i].copie_vendute > n){ //cast: confronto unsigned/int sbagliato con n negativo
            sum += catalogo[i].copie_vendute;
        }
    }
    
    return sum;
}

// ---- MAIN DI TEST ----
int main() {
    BookstoreManager libreria;

    std::cout << "--- TEST 1: Inserimento Ordinato (Decrescente) ---" << std::endl;
    libreria.aggiungi_libro(50);  // ID 0
    libreria.aggiungi_libro(120); // ID 1
    libreria.aggiungi_libro(80);  // ID 2
    libreria.aggiungi_libro(80);  // ID 3 (Pareggio copie con ID 2, deve stare DOPO perché ID 3 > ID 2)
    libreria.print();
    // Atteso: ID 1 [120], ID 2 [80], ID 3 [80], ID 0 [50]
    std::cout << std::endl;

    std::cout << "--- TEST 2: Registra Vendite (Senza break) ---" << std::endl;
    std::cout << "Vendute 60 copie del libro ID 0 (va a 110, sale in seconda posizione)..." << std::endl;
    libreria.registra_vendite(0, 60);
    libreria.print();
    std::cout << std::endl;

    std::cout << "--- TEST 3: Reso Bestseller con id pari (Sulle prime 2 posizioni) ---" << std::endl;
    std::cout << "Reso di 30 copie per i primi 2 libri con id pari in classifica..." << std::endl;
    libreria.applica_reso_bestseller(30, 2);
    libreria.print();
    std::cout << std::endl;

    std::cout << "--- TEST 4: Fusione Autori ed Eliminazione ---" << std::endl;
    std::cout << "Fondo ID 3 nell'ID 2..." << std::endl;
    libreria.fondi_autori(2, 3);
    libreria.print();
    std::cout << std::endl;

    std::cout << "--- TEST 5: Somma copie sopra soglia ---" << std::endl;
    std::cout << "Somma copie dei libri con piu' di 5 copie vendute: " 
              << libreria.somma_copie(5) << std::endl;
    std::cout << std::endl;

    return 0;
}