#include <iostream>
#include <vector>

class taxiManager {
public:
    taxiManager();
    ~taxiManager();

    // --- FUNZIONI BASE ---
    
    // Aggiunge un taxi con il guadagno dato e ID = (ID massimo presente + 1), oppure 0 se la flotta è vuota.
    // Al termine la flotta è ordinata per guadagno crescente e, a parità di guadagno, per ID crescente.
    void add_taxi(double guadagno);

    // Rimuove il taxi con il guadagno minore (se la flotta è vuota non fa nulla)
    void preleva_minore();


    // Aumenta di 'bonus' il guadagno dei k taxi con il guadagno più basso.
    // Se k > numero di taxi li aumenta tutti; se k <= 0 non fa nulla. Al termine la flotta resta ordinata.
    void aumenta_tuttik(double bonus, const int k);

    // --- FUNZIONI EXTRA (SFIDA) ---

    // Trova i taxi id1 e id2, somma il guadagno di id2 su id1 ed elimina id2 (Senza BREAK!).
    // Se uno dei due non esiste o id1 == id2 non fa nulla. Al termine la flotta resta ordinata.
    void fondi_taxi(int id1, int id2);

    // Calcola la media dei guadagni dei primi 'n' taxi della flotta (cioè gli n meno redditizi).
    // Se n > numero di taxi fa la media di tutti; se la flotta è vuota o n <= 0 ritorna 0.0.
    double calcola_media_primi(int n) const;

    // Metodi di monitoraggio
    void print() const;
    int get_size() const;

private:
    struct taxi {
        double guadagno;
        int id;
    };
    std::vector<taxi> fleet;

    //metodi helper qui
    void sort_id();
    void sort_guadagno();
    void sort();

};

taxiManager::taxiManager(){}
taxiManager::~taxiManager(){}

void taxiManager::sort_id(){
    for(int i = 0; i < (int)fleet.size() - 1; i++){
        for(int j = 1; j < fleet.size(); j++){
            if(fleet[j - 1].id > fleet[j].id){
                taxi tmp = fleet[j - 1];
                fleet[j - 1] = fleet[j];
                fleet[j] = tmp;
            }
        }
    }
}

void taxiManager::sort_guadagno(){
    for(int i = 0; i < (int)fleet.size() - 1; i++){
        for(int j = 1; j < fleet.size(); j++){
            if(fleet[j - 1].guadagno > fleet[j].guadagno){
                taxi tmp = fleet[j - 1];
                fleet[j - 1] = fleet[j];
                fleet[j] = tmp;
            }
        }
    }  
}

void taxiManager::sort(){
    for(int i = 0; i < (int)fleet.size() - 1; i++){
        for(int j = 1; j < fleet.size(); j++){
            if((fleet[j - 1].guadagno > fleet[j].guadagno) || (fleet[j - 1].guadagno == fleet[j].guadagno && fleet[j - 1].id > fleet[j].id)){
                taxi tmp = fleet[j - 1];
                fleet[j - 1] = fleet[j];
                fleet[j] = tmp;
            }
        }
    }
}

void taxiManager::add_taxi(double guadagno){
    //calcolo id univoco
    int new_id = -1;
    if(fleet.empty()){
        new_id = 0;
    }else{
        sort_id();
        taxi last = fleet.back();
        new_id = last.id + 1;
    }

    taxi t;
    t.id = new_id;
    t.guadagno = guadagno;

    fleet.push_back(t);
    sort(); //posiziona il nuovo taxi (crescente per guadagno, poi ID)
}

void taxiManager::preleva_minore(){
    if(fleet.empty()) return;

    sort_guadagno();
    fleet.erase(fleet.begin());
}

void taxiManager::aumenta_tuttik(double bonus, const int k){
    if(fleet.empty()) return;

    sort(); //i k taxi con guadagno più basso sono in testa

    for(int i = 0; i < k && i < (int)fleet.size(); i++){
        fleet[i].guadagno += bonus;
    }

    sort(); //il bonus può cambiare l'ordine
}

void taxiManager::fondi_taxi(int id1, int id2){
    if(id1 == id2) return; //altrimenti raddoppierebbe e cancellerebbe lo stesso taxi

    int first = -1; 
    int second = -1;

    for(int i = 0; i < fleet.size(); i++){
        if(fleet[i].id == id2){
            second = i;
        }
    }

    for(int i = 0; i < fleet.size(); i++){
        if(fleet[i].id == id1){
            first = i;
        }
    }

    if (first == -1 || second == -1) {
        return; 
    }

    fleet[first].guadagno += fleet[second].guadagno;

    taxi t = fleet[second];
    fleet[second] = fleet[fleet.size() - 1];
    fleet[fleet.size() - 1] = t;

    fleet.pop_back();
    sort(); //lo scambio con l'ultimo rompe l'ordinamento
}

double taxiManager::calcola_media_primi(int n) const{
    if (fleet.empty() || n <= 0) return 0.0;

    double somma = 0;
    int elementi_reali = 0;
    int dimensione = fleet.size();

    // CORREZIONE 2 & 4: Sommo tutto qui dentro...
    for(int i = 0; i < n && i < dimensione; i++){
        somma += fleet[i].guadagno;
        elementi_reali++;
    }

    // ...e divido solo alla fine, una volta sola!
    return somma / elementi_reali;
}

void taxiManager::print() const{
    for(int i = 0; i < fleet.size(); i++){
        std::cout<<"id: "<<fleet[i].id<<" Guadagno: " << fleet[i].guadagno<<std::endl;
    }
}

int taxiManager::get_size()const{
    return fleet.size();
}


