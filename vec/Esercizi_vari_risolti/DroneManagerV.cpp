#include <iostream>
#include <vector>

class DroneManager {
public:
    DroneManager();
    ~DroneManager();

    // --- FUNZIONI BASE ---
    
    // 1. Aggiunge un drone con la carica iniziale specificata.
    // Assegna l'ID progressivo (partendo da 0) e ordina la flotta.
    void aggiungi_drone(int batteria_iniziale);

    // 2. Preleva il drone in posizione 0 (quello con meno batteria) per metterlo in manutenzione.
    // Se la flotta è vuota, non fa nulla.
    void preleva_scarico();

    // 3. Cerca un drone tramite il suo ID e imposta la sua batteria al nuovo valore.
    // Ricorda: SENZA usare break! Al termine riordina la flotta.
    void aggiorna_batteria(int id_cercato, int nuova_batteria);

    // 4. Simula il consumo energetico: riduce la batteria di TUTTI i droni della percentuale indicata.
    // La batteria non può scendere sotto lo 0%. Al termine riordina.
    void consuma_energia_tutti(int consumo);

    // --- FUNZIONI EXTRA ---

    // 5. Cerca id_donatore e id_ricevente. Trasferisce tutta la carica rimasta dal donatore
    // al ricevente (la batteria del ricevente non può comunque superare il 100%).
    // Il drone donatore, rimasto a 0%, viene rimosso dalla flotta.
    // Se uno dei due ID non esiste o sono uguali, stampa un messaggio d'errore. SENZA BREAK!
    void trasferisci_carica(int id_donatore, int id_ricevente);

    // 6. Calcola la carica media dei droni nelle ultime 'n' posizioni della flotta (quelli più carichi).
    // Se n > dimensione della flotta, calcola la media di tutti i droni presenti senza crashare o fare return bruschi.
    // Se la flotta è vuota, restituisce 0.0.
    double media_carica_ultimi(int n) const;

    // Metodi di monitoraggio già implementati
    void print() const {
        if(flotta.empty()) { std::cout << "Flotta vuota." << std::endl; return; }
        for (const auto& d : flotta) {
            std::cout << "Drone ID: " << d.id << " [Batt: " << d.batteria << "%] | ";
        }
        std::cout << std::endl;
    }

private:
    struct drone {
        unsigned int batteria;
        unsigned int id;
    };
    std::vector<drone> flotta;
    unsigned int drone_id = 0;

    int find_id(int id) const; //ritorna la posizione del drone con quell'id, -1 se non esiste

    // Sviluppa qui la tua funzione di ordinamento (Sorting)
    void sorter() {
        for(int i = 0; i < flotta.size(); i++){
            for(int j = 1; j < flotta.size(); j++){
                if(flotta.at(j - 1).batteria > flotta.at(j).batteria || (
                flotta.at(j - 1).batteria == flotta.at(j).batteria && flotta.at(j - 1).id > flotta.at(j).id)){
                    drone tmp = flotta.at(j);
                    flotta.at(j) = flotta.at(j - 1);
                    flotta.at(j - 1) = tmp;
                }
            }
        }
    }
};

// ---- IMPLEMENTA QUI SOTTO I METODI ----

// Costruttore e Distruttore
DroneManager::DroneManager() {}
DroneManager::~DroneManager() {}

void DroneManager::aggiungi_drone(int batteria_iniziale){
    drone d;
    d.batteria = batteria_iniziale;

    d.id = drone_id;
    drone_id++;

    flotta.push_back(d);
    sorter();
}

void DroneManager::preleva_scarico(){
    if(!flotta.empty()){
        drone tmp = flotta.at(0);
        flotta.at(0) = flotta.at(flotta.size() - 1);
        flotta.at(flotta.size() - 1) = tmp;

        flotta.pop_back();
        sorter();
    }

}

void DroneManager::aggiorna_batteria(int id_cercato, int nuova_batteria){
    for(int i = 0; i < flotta.size(); i++){
        if(flotta.at(i).id == id_cercato){
            flotta.at(i).batteria = nuova_batteria;
        }
    }
    sorter();
}

void DroneManager::consuma_energia_tutti(int consumo){
    if(flotta.empty())
        return;

    for(int i = 0; i < flotta.size(); i++){
        if(flotta.at(i).batteria > (unsigned int)consumo)
            flotta.at(i).batteria -= consumo;
        else
            flotta.at(i).batteria = 0;  //non si scende sotto lo 0%
    }

    sorter();
}

int DroneManager::find_id(int id) const{
    int pos = -1;
    for(int i  = 0; i < (int)flotta.size(); i++){
        if(flotta.at(i).id == (unsigned int)id)
            pos = i;
    }
    return pos;
}

void DroneManager::trasferisci_carica(int id_donatore, int id_ricevente){
    if(id_donatore == id_ricevente){
        std::cout << "Errore: donatore e ricevente coincidono." << std::endl;
        return;
    }

    int pos_don = find_id(id_donatore);
    int pos_ric = find_id(id_ricevente);

    if(pos_don == -1 || pos_ric == -1){
        std::cout << "Errore: ID non trovato." << std::endl;
        return;
    }
    
    flotta.at(pos_ric).batteria += flotta.at(pos_don).batteria;
    if(flotta.at(pos_ric).batteria > 100)
        flotta.at(pos_ric).batteria = 100;

    drone tmp = flotta.at(flotta.size()-1);
    flotta.at(flotta.size()-1) = flotta.at(pos_don);
    flotta.at(pos_don) = tmp;

    flotta.pop_back();
    sorter();
}

double DroneManager::media_carica_ultimi(int n) const{
    if(flotta.empty()) return 0.0;

    if(n <= 0) return 0.0;

    int sum = 0;
    double avg = 0;
    if(n > (int)flotta.size()){
        for(int i = 0; i < flotta.size(); i++){
            sum+=flotta.at(i).batteria;
        }
        avg = (double)sum / flotta.size();
    }
    else{
        //gli ultimi n droni partono dalla posizione size - n
        for(int i = flotta.size() - n; i < flotta.size(); i++){
            sum += flotta.at(i).batteria;
        }
        avg = (double)sum / n;
    }
    return avg;
}



// ---- FINE IMPLEMENTAZIONE ----

// Main di Test
int main() {
    DroneManager manager;

    std::cout << "--- TEST 1: Inserimento Ordinato ---" << std::endl;
    manager.aggiungi_drone(80); // ID 0
    manager.aggiungi_drone(30); // ID 1
    manager.aggiungi_drone(50); // ID 2
    manager.aggiungi_drone(30); // ID 3 (Stessa batt di ID 1, va dopo per ID)
    manager.print();
    // Atteso: ID: 1 [30%], ID: 3 [30%], ID: 2 [50%], ID: 0 [80%]
    std::cout << std::endl;

    std::cout << "--- TEST 2: Preleva Scarico ---" << std::endl;
    manager.preleva_scarico();
    manager.print();
    // Atteso: ID: 3 [30%], ID: 2 [50%], ID: 0 [80%]
    std::cout << std::endl;

    std::cout << "--- TEST 3: Aggiorna Batteria (Senza break) ---" << std::endl;
    std::cout << "Ricarico il drone ID 3 al 90%..." << std::endl;
    manager.aggiorna_batteria(3, 90);
    manager.print();
    // Atteso: ID: 2 [50%], ID: 0 [80%], ID: 3 [90%]
    std::cout << std::endl;

    std::cout << "--- TEST 4: Trasferimento Carica ed Eliminazione ---" << std::endl;
    std::cout << "Trasferisco carica da ID 0 (80%) a ID 2 (50%)..." << std::endl;
    // ID 2 va al 100% (cap massimo). ID 0 va a 0% e viene eliminato.
    manager.trasferisci_carica(0, 2);
    manager.print();
    // Atteso: ID: 2 [100%], ID: 3 [90%] (ordinati per batteria)
    std::cout << std::endl;

    std::cout << "--- TEST 5: Media degli Ultimi 'n' ---" << std::endl;
    // Flotta attuale ordinata: ID 3 [90%], ID 2 [100%]
    std::cout << "Media energetica dei 3 droni più carichi (ne abbiamo solo 2): " 
              << manager.media_carica_ultimi(3) << "%" << std::endl;
    // Atteso: (90 + 100) / 2 = 95%
    std::cout << std::endl;

    std::cout << "--- TEST 6: Consuma Energia Tutti ---" << std::endl;
    std::cout << "Consumo del 40% per tutti i droni..." << std::endl;
    manager.consuma_energia_tutti(40);
    manager.print();
    // Atteso: ID: 3 [50%], ID: 2 [60%]
    std::cout << std::endl;

    return 0;
}