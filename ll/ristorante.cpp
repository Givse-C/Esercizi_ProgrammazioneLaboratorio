#include <exception>
#include<iostream>
#include<string>
#include<vector>

using namespace std;

class Ristorante{
    private:
        struct piatto {
            int id;
            string nome;
            float prezzo;
            int porzioni;
            piatto* next;
        };

        struct ordine {
            int numero_piatti;
            float prezzo_totale;
            vector<string> lista_piatti;
            ordine* next;
        };

        piatto* head_menu;
        ordine* head_ordini;

    public:
        Ristorante(); 
        Ristorante(const Ristorante& m);
        ~Ristorante();

        void stampa() const;
        void append_menu(int i, string n, float p, int por);
  
        // esercizio 1
        void aggiungi_ordine(vector<string>& piatti);
        // esercizio 2
        vector<string> calcola_top3_piatti();
        // esercizio 3
        Ristorante operator+(const Ristorante& m) const;

        int rimuovi_piatto_definitivo(const std::string nome_piatto);
};


// costruttore di default - non modificare
Ristorante::Ristorante() {
  head_menu = nullptr;
  head_ordini = nullptr;
}
// copy constructor - non modificare
Ristorante::Ristorante(const Ristorante& m){
  piatto* pc = m.head_menu;
  piatto* pch = head_menu = nullptr;
  while (pc) {
    piatto* nc = new piatto{pc->id, pc->nome, pc->prezzo, pc->porzioni};
    if (!pch) 
      head_menu = nc;
    else 
      pch->next = nc;
    pch = nc;
    pc = pc->next;
  }

  ordine* pc_ = m.head_ordini;
  ordine* pch_ = head_ordini = nullptr;
  while (pc_) {
    ordine* nc_ = new ordine{pc_->numero_piatti, pc_->prezzo_totale, pc_->lista_piatti};
    if (!pch_) 
      head_ordini = nc_;
    else 
      pch_->next = nc_;
    pch_ = nc_;
    pc_ = pc_->next;
  }
}
// distruttore - non modificare
Ristorante::~Ristorante() {
  piatto* pc = head_menu;
  while (pc) {
    head_menu = pc->next;
    delete pc;
    pc = head_menu;
  }

  ordine* pc_ = head_ordini;
  while (pc_) {
    head_ordini = pc_->next;
    delete pc_;
    pc_ = head_ordini;
  }
}
// funzione stampa ristorante - non modificare
void Ristorante::stampa() const{
  piatto* pc = head_menu;
  std::cout<<"menù\n";
  while(pc) {
    std::cout<<"("<<pc->nome<<","<<pc->prezzo<< ","<<pc->porzioni<< ")"<<std::endl;
    pc = pc->next;
  }

  ordine* pc_ = head_ordini;
  std::cout<<"lista ordini\n";
  while(pc_)
  {
    std::cout<<"("<<pc_->numero_piatti<<","<<pc_->prezzo_totale<< ",[";
    for(int i=0;i<pc_->lista_piatti.size();i++)
    {
      std::cout << pc_->lista_piatti[i];
      if(i < pc_->lista_piatti.size()-1){ std::cout << ","; }
    }
    std::cout << "])" << std::endl;
    pc_ = pc_->next;
  }
}
// appendi cella nella lista menù - non modificare
void Ristorante::append_menu(int i, string n, float p, int por)
{
    piatto* new_p = new piatto{i,n,p,por,nullptr};
    if( head_menu )
    {
        piatto* tmp = head_menu;
        while(tmp->next)
          tmp = tmp->next;
        tmp->next = new_p;
    }
    else{ head_menu = new_p; }

    return;
}
// funzione per leggere l'input - non modificare
void leggi_input(Ristorante& R) {
  // leggì menù
  int np;
  std::cin >> np;
  for (; np > 0; np--) {
    std::string nome;
    float prezzo;
    int porzioni, id;
    std::cin >> id >> nome >> prezzo >> porzioni;
    R.append_menu(id, nome, prezzo, porzioni);
  }
  
  // leggi ordini
  std::cin >> np;
  for (; np > 0; np--) {
    std::vector<std::string> lista_piatti;
    std::string piatto;
    int num;
    std::cin >> num;
    for (int i = 0; i < num; i++) {
      std::cin >> piatto;
      lista_piatti.push_back(piatto);
    }
    R.aggiungi_ordine(lista_piatti);
  }
}

// ==========================================
// SPAZIO PER LE TUE IMPLEMENTAZIONI
// ==========================================

// esercizio 1
int conta_richieste(const vector<string>& piatti, string nome_piatto){
    if(piatti.empty()) return 0;

    int count = 0;

    for(int i = 0; i < (int)piatti.size(); i++){
        if(piatti[i] == nome_piatto){
            count++;
        }
    }
    return count;
}


void Ristorante::aggiungi_ordine(vector<string>& piatti) {
    piatto* curr = head_menu;
    
    for(int i = 0; i < piatti.size(); i++){
        int count = 0;
        curr = head_menu;
        while(curr != nullptr){
            if(curr->nome == piatti[i]){
                count++;
            }

            curr = curr->next;
        }
        //se count = 0 non è presente
        if(count == 0) return;

        //controllo quantità. Ma come si fa? Non ho più un puntatore fisso all'elemento che cerco. Nuovo pezzo di codice sotto allora
    }

    curr = head_menu;
    float prezzo = 0.0;

    while(curr != nullptr){
        int count_occ = 0;
        
        for(int i = 0; i < piatti.size(); i++){
            if(curr->nome == piatti[i]){
                count_occ++;
                prezzo += curr->prezzo;
            }
        }

        if(count_occ > curr->porzioni){
            return;
        }

        curr = curr->next;

    }

    //Se sei qui tutto è andato a buon fine, il menù può soddisfare l'ordine.

    curr = head_menu;
    while(curr != nullptr){
        for(int i = 0; i < piatti.size(); i++){
            if(curr->nome == piatti[i]){
                curr->porzioni = curr->porzioni - 1;
            }
        }

        curr = curr->next;
    }

    if(head_menu == nullptr){
        return;
    }

    curr = head_menu;

    while(curr != nullptr && curr->next != nullptr){
        if(curr->next->porzioni <= 0){
            piatto* tmp = curr->next;

            curr->next = tmp->next;
            
            delete tmp;
        }else{
            curr = curr->next;
        }
        
    }

    //controllo la testa alla fine, così non posso avere valori da eliminare in nuova testa
    if(head_menu->porzioni <= 0){
        piatto* tmp = head_menu;
        head_menu = head_menu-> next;
        delete tmp;
    }

    ordine* new_ordine = new ordine;
    
    new_ordine->numero_piatti = piatti.size();
    new_ordine->lista_piatti = piatti;
    new_ordine->prezzo_totale = prezzo;
    new_ordine->next = nullptr;

    if(head_ordini == nullptr){
        head_ordini = new_ordine;
        return;
    }

    ordine* pc = head_ordini;
    while(pc->next != nullptr){
        pc = pc->next;
    }

    pc->next = new_ordine;
 
}

struct associazione{
  std::string nome;
  int occorrenza;
};

int here(std::vector<associazione>& vec, std::string s){
  if(vec.empty()) return -1;

  for(int i = 0; i < vec.size(); i++){
    if(vec[i].nome == s){
      return i;
    
    }
  }

  return -1;
}

// esercizio 2
vector<string> Ristorante::calcola_top3_piatti() {
  std::vector<associazione> vec;


  if(head_ordini == nullptr){
    return{};
  }

  //cerca elemento, se c'è aggiungi 1 alle occorrenze, se non c'è crealo
  ordine* pc = head_ordini;

  while(pc != nullptr){
    for(int i = 0; i < pc->lista_piatti.size(); i++){
      int index = here(vec, pc->lista_piatti[i]);

      if(index != -1){
        vec[index].occorrenza += 1;
      }else{
        associazione a;
        a.nome = pc->lista_piatti[i];
        a.occorrenza = 1;

        vec.push_back(a);
      }
      
    }

    pc = pc->next;

  }


  //riordinamento
  for(int i = 0; i < vec.size(); i++){
    int index_max = i;
    for(int j = i; j < vec.size(); j++){
      if(vec[index_max].occorrenza < vec[j].occorrenza){
        index_max = j;
      }
    }

    associazione tmp = vec[i];
    vec[i] = vec[index_max];
    vec[index_max] = tmp;
  }

  //prendo e ritorno i primi 3 in un vettore string
  std::vector<string> new_vector;
  std::string s;
  for(int i = 0; i < 3 && i < vec.size(); i++){
    s = vec[i].nome;

    new_vector.push_back(s);

  }
  return new_vector;
    
}

// esercizio 3
Ristorante Ristorante::operator+(const Ristorante& m) const {
  //Come da consegna inizializzo r_sum a this, e ignoro prezzo ed id
  Ristorante r_sum = *this;

  piatto* curr = m.head_menu;

  while(curr != nullptr){
    piatto* pc = r_sum.head_menu;
    bool found = false;

    while(pc != nullptr && !found){
      if(curr->nome == pc->nome){
        pc->porzioni += curr->porzioni;
        found = true;
      }

      pc = pc->next;
    }

    if(!found){
      piatto* tmp = new piatto;
      tmp->id = curr->id;          // inizializzati per evitare valori indefiniti
      tmp->prezzo = curr->prezzo;
      tmp->nome = curr->nome;
      tmp->porzioni = curr->porzioni;
      tmp->next = nullptr;

      if(r_sum.head_menu == nullptr){
        r_sum.head_menu = tmp;
      }else{
        pc = r_sum.head_menu;
        while(pc->next != nullptr){
          pc = pc->next;
        }

        pc->next = tmp;

      }

    }

    curr = curr->next;

  }

  //fase ordini
  ordine* curr_ord = m.head_ordini;


  while(curr_ord != nullptr){
    ordine* tmp = new ordine;
    tmp->lista_piatti = curr_ord->lista_piatti;
    tmp->numero_piatti = curr_ord->numero_piatti;
    tmp->prezzo_totale = curr_ord->prezzo_totale;
    tmp->next = nullptr;
    
    if(r_sum.head_ordini == nullptr){
      r_sum.head_ordini = tmp;
    }else{
      ordine* ptr = r_sum.head_ordini;

      while(ptr->next != nullptr){
        ptr = ptr->next;
      }

      ptr->next = tmp;
    }

    curr_ord = curr_ord->next;
  }

  return r_sum; 
}

int Ristorante::rimuovi_piatto_definitivo(string nome_piatto) {
    if (head_menu == nullptr && head_ordini == nullptr) {
        return 0;
    }

    // 1. Pulizia del Menù
    // Rimuove eventuali piatti uguali in testa (anche consecutivi)
    while (head_menu != nullptr && head_menu->nome == nome_piatto) {
        piatto* tmp = head_menu;
        head_menu = head_menu->next;
        delete tmp;
    }

    // Rimuove i piatti nel corpo e nella coda del menù
    piatto* pc = head_menu;
    while (pc != nullptr && pc->next != nullptr) {
        if (pc->next->nome == nome_piatto) {
            piatto* tmp = pc->next;
            pc->next = tmp->next;
            delete tmp;
        } else {
            pc = pc->next;
        }
    }

    // 2. Pulizia degli Ordini
    int count = 0;

    // Rimuove gli ordini in testa se contengono il piatto (anche teste consecutive)
    while (head_ordini != nullptr) {
        bool found_in_head = false;
        for (size_t i = 0; i < head_ordini->lista_piatti.size(); ++i) {
            if (head_ordini->lista_piatti[i] == nome_piatto) {
                found_in_head = true;
                break;
            }
        }
        if (found_in_head) {
            ordine* tmp = head_ordini;
            head_ordini = head_ordini->next;
            delete tmp;
            count++;
        } else {
            break;
        }
    }

    // Rimuove gli ordini nel corpo e nella coda della lista
    ordine* curr = head_ordini;
    while (curr != nullptr && curr->next != nullptr) {
        bool found_in_next = false;
        for (size_t i = 0; i < curr->next->lista_piatti.size(); ++i) {
            if (curr->next->lista_piatti[i] == nome_piatto) {
                found_in_next = true;
                break;
            }
        }
        if (found_in_next) {
            ordine* tmp = curr->next;
            curr->next = tmp->next;
            delete tmp;
            count++;
        } else {
            curr = curr->next;
        }
    }

    return count;
}

int main()
{
  Ristorante R;
  leggi_input(R);

  vector<string> top3 = R.calcola_top3_piatti();
  std::cout << "Top 3 piatti: ";
  if(top3.size() > 0){
    for(int i=0;i<top3.size()-1;i++)
        std::cout << top3[i] << ", ";
    std::cout << top3[top3.size()-1] << std::endl; 
  }
  
  return 0;
}