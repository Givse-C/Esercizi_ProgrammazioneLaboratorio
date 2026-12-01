#include <iostream>

class SensorRegistry {
private:
    struct Node {
        int info;    // Il codice 'n' del sensore (0-255)
        Node* next;
        //Node(int val) : info(val), next(nullptr) {}
    };

    Node* head; // Testa della lista delle letture

public:
    // Costruttore standard
    SensorRegistry() : head(nullptr) {}

    // Distruttore (fondamentale all'esame per non lasciare memoria appesa!)
    ~SensorRegistry();

    // 1. METODO INSERIMENTO: Inserisce in fondo alla lista solo se n è valido (0-255)
    void log_event_append(int n);

    // 2. METODO CONTEGGIO: Conta quante volte ci sono due letture consecutive
    // di tipo Movimento (n % 4 == 2) con intensità > 40 (n / 4 > 40)
    int count_consecutive_alerts();
};

SensorRegistry::~SensorRegistry(){
    Node* pc = head;
    while(pc != nullptr){
        Node* tmp = pc;
        pc = pc->next;
        delete tmp;
    }
    head = nullptr;
}

void SensorRegistry::log_event_append(int n){
    if(n < 0 || n > 255){
        return;
    }
        
    Node* tmp = new Node{n, nullptr};

    if(head == nullptr){
        head = tmp;
        return;
    }

    Node* pc = head;
    while(pc->next != nullptr){
        pc = pc->next;
    }
    pc->next = tmp;
}


int SensorRegistry::count_consecutive_alerts(){
    int counter = 0;
    Node* pc = head;

    while(pc != nullptr && pc->next != nullptr){
        int type = pc->info % 4;
        int intensity = pc->info / 4;

        int type_next = pc->next->info % 4;
        int intensity_next = pc->next->info / 4;

        if(type == 2 && intensity > 40 && type_next == 2 && intensity_next > 40)
            counter++;

        pc = pc->next;
    }
    return counter;
}
