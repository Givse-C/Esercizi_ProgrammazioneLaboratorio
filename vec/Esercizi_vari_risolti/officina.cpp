#include <iostream>
#include <vector>
#include <string>

class Veicolo {
public:
    std::string targa;
    std::string modello;
    bool riparato;
    double costoRiparazione;

    Veicolo(std::string t, std::string m, double costo) 
        : targa(t), modello(m), riparato(false), costoRiparazione(costo) {}
};

class Officina {
private:
    std::vector<Veicolo> veicoliInRiparazione; // Mezzi attualmente in officina
    std::vector<std::string> registroInterventi; // Storico targhe riparate
    double costiRiparazione = 0;

public:
    // 1. Aggiunge un veicolo alla lista (Verifica che la targa non sia già presente!)
    void accettaVeicolo(const Veicolo& v);

    // 2. Segna un veicolo come riparato tramite targa:
    //    - Cambia lo stato 'riparato' in true
    //    - Aggiunge la targa al registroInterventi
    //    - Rimuove il veicolo da veicoliInRiparazione (Sfida: eliminazione da vector)
    bool eseguiRiparazione(std::string targaCercata);

    // 3. Calcola l'incasso totale basandosi solo sui veicoli nel registroInterventi
    //    (Ti servirà forse salvare anche il costo nel registro o ripensare la struttura)
    double calcolaIncassoTotale();

    // 4. Stampa i veicoli ancora in attesa
    void mostraStatoOfficina();
};

void Officina::accettaVeicolo(const Veicolo& v){
    bool esiste = false;
    for(int i = 0; i < veicoliInRiparazione.size(); i++){
        if(veicoliInRiparazione.at(i).targa == v.targa) esiste = true;
    }
    if (!esiste) {
        veicoliInRiparazione.push_back(v);
    }
}

bool Officina::eseguiRiparazione(std::string targaCercata){
    for(int i = 0; i < veicoliInRiparazione.size(); i++){
        if(veicoliInRiparazione.at(i).targa == targaCercata){
            veicoliInRiparazione.at(i).riparato = true;
            registroInterventi.push_back(targaCercata);
            costiRiparazione += veicoliInRiparazione.at(i).costoRiparazione;
            veicoliInRiparazione.erase(veicoliInRiparazione.begin()+i);
            return true;
        }
    }
    return false;

}

double Officina::calcolaIncassoTotale(){
    return costiRiparazione;
}

void Officina::mostraStatoOfficina(){
    for(int i = 0; i < veicoliInRiparazione.size(); i++){
        std::cout << "------ Veicolo "<< i+1 <<" ------"<<std::endl;
        std::cout << "targa: "<< veicoliInRiparazione.at(i).targa <<std::endl;
        std::cout << "modello: "<< veicoliInRiparazione.at(i).modello <<std::endl;
        std::cout << "costo: " << veicoliInRiparazione.at(i).costoRiparazione <<std::endl;
    }
}



int main() {
    Officina miaOfficina;

    // 1. Creazione di alcuni veicoli di test
    Veicolo v1("AA123BB", "Fiat Panda", 150.0);
    Veicolo v2("CC456DD", "Tesla Model 3", 500.0);
    Veicolo v3("EE789FF", "Ford Focus", 250.0);

    std::cout << "--- Fase 1: Accettazione Veicoli ---" << std::endl;
    miaOfficina.accettaVeicolo(v1);
    miaOfficina.accettaVeicolo(v2);
    miaOfficina.accettaVeicolo(v3);
    
    // Test duplicato: non dovrebbe aggiungere lo stesso veicolo due volte
    std::cout << "\nTentativo inserimento targa duplicata (AA123BB):" << std::endl;
    miaOfficina.accettaVeicolo(v1); 

    std::cout << "\n--- Stato Iniziale Officina ---" << std::endl;
    miaOfficina.mostraStatoOfficina();

    std::cout << "\n--- Fase 2: Esecuzione Riparazioni ---" << std::endl;
    // Ripariamo la Panda
    if (miaOfficina.eseguiRiparazione("AA123BB")) {
        std::cout << "Riparazione AA123BB completata con successo." << std::endl;
    } else {
        std::cout << "Errore: Veicolo AA123BB non trovato." << std::endl;
    }

    // Ripariamo la Ford
    miaOfficina.eseguiRiparazione("EE789FF");

    // Test riparazione veicolo inesistente
    std::cout << "Tentativo riparazione targa inesistente (ZZ000XX): " 
              << (miaOfficina.eseguiRiparazione("ZZ000XX") ? "OK" : "NON TROVATA") << std::endl;

    std::cout << "\n--- Stato Finale Officina (Veicoli rimanenti) ---" << std::endl;
    miaOfficina.mostraStatoOfficina();

    std::cout << "\n--- Fase 3: Resoconto Economico ---" << std::endl;
    // L'incasso deve considerare solo Panda (150) e Ford (250) = 400 totali
    std::cout << "Incasso totale interventi eseguiti: " 
              << miaOfficina.calcolaIncassoTotale() << " Euro" << std::endl;

    return 0;
}