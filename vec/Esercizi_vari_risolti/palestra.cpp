#include <iostream>
#include <vector>
#include <string>

class Socio {
public:
    int idSocio;
    std::string nome;
    int ingressiRimanenti;
    bool certificatoValido;

    // IL COSTRUTTORE: Senza questo, il main darà errore!
    Socio(int id, std::string n, int ingressi, bool certificato) 
        : idSocio(id), nome(n), ingressiRimanenti(ingressi), certificatoValido(certificato) {}
};

class Palestra {
private:
    std::vector<Socio> iscritti;
    double cassaTotale = 0.0;
    const double COSTO_RINNOVO = 50.0; // Prezzo per 10 nuovi ingressi

public:
    // Aggiunge un socio solo se l'idSocio non è già presente
    void iscriviSocio(Socio s);

    // 1. Cerca il socio per ID
    // 2. Controlla se ha certificatoValido == true e ingressiRimanenti > 0
    // 3. Se ok: decrementa ingressi e torna true. Altrimenti false.
    bool registraIngresso(int id);

    // 1. Cerca il socio per ID
    // 2. Aggiunge 10 ingressi al socio
    // 3. Somma COSTO_RINNOVO alla cassaTotale
    void rinnovaAbbonamento(int id);

    // Stampa tutti i soci che hanno 0 ingressi rimanenti
    void mostraSociInScadenza();

    // Restituisce il valore di cassaTotale
    double getIncasso();
};

void Palestra::iscriviSocio(Socio s){
    bool check = false;
    for(int i = 0; i < iscritti.size(); i++){
        if (iscritti.at(i).idSocio == s.idSocio) 
            check = true;
    }
    if(!check){
        iscritti.push_back(s);
    }
}

bool Palestra::registraIngresso(int id){
    for(int i = 0; i < iscritti.size(); i++){
        if (iscritti.at(i).idSocio == id){
            if(iscritti.at(i).ingressiRimanenti>0 && iscritti.at(i).certificatoValido){
                iscritti.at(i).ingressiRimanenti--;
                return true;
            }
            return false;
        }
    }
    return false;
}

void Palestra::rinnovaAbbonamento(int id){
    for (int i = 0; i < iscritti.size(); i++){
        if (iscritti.at(i).idSocio == id){
            iscritti.at(i).ingressiRimanenti+=10;
            cassaTotale += COSTO_RINNOVO;
        }
    }
}

void Palestra::mostraSociInScadenza(){
    for(int i = 0; i < iscritti.size(); i++){
        if (iscritti.at(i).ingressiRimanenti == 0){
            std::cout <<"ID: "<<iscritti.at(i).idSocio<<" nome: "<<iscritti.at(i).nome<<std::endl;
        }
    }
}

double Palestra::getIncasso(){
    return cassaTotale;
}

int main() {
    Palestra miaPalestra;

    // Creazione soci
    Socio s1(101, "Marco Rossi", 1, true);   // 1 solo ingresso
    Socio s2(102, "Anna Bianchi", 10, false); // Certificato scaduto
    Socio s3(103, "Luca Verdi", 0, true);    // 0 ingressi

    std::cout << "--- Fase 1: Iscrizione ---" << std::endl;
    miaPalestra.iscriviSocio(s1);
    miaPalestra.iscriviSocio(s2);
    miaPalestra.iscriviSocio(s3);

    std::cout << "\n--- Fase 2: Test Ingressi ---" << std::endl;
    
    // Test 1: Ingresso regolare
    if(miaPalestra.registraIngresso(101)) 
        std::cout << "Marco e' entrato. Ingressi rimanenti: 0" << std::endl;

    // Test 2: Certificato scaduto (deve fallire)
    if(!miaPalestra.registraIngresso(102))
        std::cout << "Anna non puo' entrare: certificato medico assente/scaduto!" << std::endl;

    // Test 3: Ingressi esauriti (deve fallire)
    if(!miaPalestra.registraIngresso(103))
        std::cout << "Luca non puo' entrare: abbonamento esaurito!" << std::endl;

    std::cout << "\n--- Fase 3: Rinnovi e Cassa ---" << std::endl;
    miaPalestra.rinnovaAbbonamento(103); // Rinnoviamo a Luca
    
    std::cout << "Incasso totale palestra: " << miaPalestra.getIncasso() << " Euro" << std::endl;

    std::cout << "\n--- Fase 4: Controllo Scadenze ---" << std::endl;
    // Dovrebbe mostrare Marco (che ha finito l'ultimo ingresso prima)
    miaPalestra.mostraSociInScadenza();

    return 0;
}