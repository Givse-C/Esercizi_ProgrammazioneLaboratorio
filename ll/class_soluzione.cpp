#include "class.hpp"
#include <iostream>
#include <utility> // per std::move

ll::ll(){
    head = nullptr;
}

ll::ll(const ll& other){
    head = nullptr; //missed, serve per assicurarsi di avere una cosa vuota
    node* curr = this->head;
    node* pc = other.head;

    while(pc != nullptr){
        node* tmp = new node{pc->info, nullptr};

        if(curr == nullptr){
            curr = tmp;
            head = tmp;
        }else{
            curr->next = tmp;
            curr = curr->next; //Se lo metto fuori ritorna sempre in if perchè segue tmp
        }
        pc = pc->next;
    }
}

ll::ll(ll&& other){
    this->head = other.head;
    other.head = nullptr;

}

ll::~ll(){
    node* tmp = head;
    while(tmp != nullptr){
        node* curr = tmp;
        tmp = tmp->next;
        delete curr;
    }
}

void ll::prepend(int e){
    node* pc = new node{e, head}; //head hhere
    head = pc;
}

void ll::append(int e){
    node* pc = new node{e, nullptr};
    node* curr = this->head;

    if(head == nullptr){
        head = pc; //head non curr
        return;
    }

    while(curr->next != nullptr){
        curr = curr->next;
    }

    curr->next = pc;
}

void ll::insert(int e){
    node* tmp = new node{e, nullptr};

    if(head == nullptr || head->info >= tmp->info){
        tmp->next = head;   //tmp->next = head->next
        head = tmp;         //head->next = tmp;
        return;
    }

    node* pc = head;
    while(pc->next != nullptr && pc->next->info < e){  //pc->info < pc->next->info
        pc = pc->next;
    }
    tmp->next = pc->next;
    pc->next = tmp;

    //così inserisce pure in fondo
}

void ll::insert_after(int e, int const num){
    /*node* tmp = new node{e, nullptr};

    if(head == nullptr){
        tmp->next = head;
        head = tmp;
        return;
    }
    
    node* pc = head;
    while(pc->next != nullptr && pc->info != num){
        pc = pc->next;
    }
    //place found
    tmp->next = pc->next;
    pc->next = tmp;*/

    node* pc = head;
    while(pc != nullptr && pc->info != num){
        pc = pc->next;
    }

    if(pc == nullptr){
        return;
    }

    //place found
    node* tmp = new node{e, pc->next};
    pc->next = tmp;
}

void ll::remove_after(int e){
    if(head == nullptr || head->next == nullptr) return;

    node* pc = head;
    while(pc != nullptr && pc->info != e){
        pc = pc->next;
    }

    if(pc == nullptr || pc->next == nullptr) //pc->next->next == nullptr
        return;

    node* tmp = pc->next;
    pc->next = tmp->next;
    delete tmp;
}

void ll::remove_first_occ(int e){
    if(head == nullptr) return;

    if(head->info == e){
        node* tmp = head;
        head = head->next;
        delete tmp;
        return;
    }

    node* pc = head;
    while(pc->next != nullptr && pc->next->info != e){  //pc != nullptr
        pc = pc->next;
    }

    if(pc == nullptr || pc->next == nullptr) return;

    node* tmp = pc->next;
    pc->next = tmp->next;
    delete tmp;
}

void ll::remove_last_occ(int e){
    if(head == nullptr) return;

    node* prev = nullptr;   //prev to curr
    node* curr = nullptr;   //to delete

    if(head->info == e) {
        curr = head;
        prev = nullptr;
    }

    node* pc = head;
    while(pc->next != nullptr){
        if(pc->next->info == e){
            prev = pc;
            curr = pc->next;
        }
        pc = pc->next;
    }

    if(curr == nullptr) return;

    if(prev == nullptr){
        head = head->next;
        delete curr;
    }else{
        prev->next = curr->next;
        delete curr; 
    }
}
bool ll::present(int e){
    if (head == nullptr) return false;

    node* pc = head;
    while(pc != nullptr){
        if(pc->info == e) return true;
        pc = pc->next;
    }
    return false;
}

void ll::remove_all_occ(int e){
    if(head == nullptr){
        return;
    }

    if(!present(e)){
        return;
    }

    node* prev = nullptr;
    node* pc = head;

    while(pc->next != nullptr){
        node* curr = nullptr;
        if(pc->next->info == e){
            prev = pc;
            curr = pc->next;
            prev->next = curr->next;
            delete curr;
        }else{
            pc = pc->next;
        }  
    }

    if(head->info == e){
        node* tmp = head;
        head = head->next;
        delete tmp;
    }
}

void ll::print() const{
    node* pc = this->head;
    while(pc != nullptr){
        std::cout<< pc->info<<" - ";
        pc = pc->next;
    }
    std::cout<<std::endl;
}

void ll::flip(){
    node* pc = head;
    node* prev = nullptr;
    node* next_node = nullptr;

    while(pc != nullptr){
        //salviamo li resto della lista
        next_node = pc->next;

        //inversione next
        pc->next = prev;
        
        //avanzamanto
        prev = pc;
        pc = next_node;
    }
    head = prev;
}
void ll::flip_rec_helper(node* pc){
    if(pc == nullptr || pc->next == nullptr){
        head = pc;
        return; 
    }  
    node* curr = pc->next;

    flip_rec_helper(pc->next);

    curr->next = pc;

    pc->next = nullptr;
}

void ll::flip_rec(){
    flip_rec_helper(head);
}

void ll::sort(){
    if(head == nullptr || head->next == nullptr){
        return;
    }

    node* pc = head;
    while(pc->next != nullptr){
        node* curr = pc->next;
        while(curr != nullptr){
            if(curr->info < pc->info){
                int a = pc->info;
                pc->info = curr->info;
                curr->info = a;
            }
            curr = curr->next;
        }
        pc = pc->next;

    }
}

int ll::sum(){
    if(head == nullptr) return 0;
    if(head->next == nullptr) return head->info;

    node* pc = head;
    int sum = 0;
    while(pc != nullptr){
        sum+=pc->info;
        pc = pc->next;
    }
    return sum;
}

int ll::sum_rec_helper(node*& pc){
    if(pc== nullptr){
        return 0;
    }
    return pc->info + sum_rec_helper(pc->next);
}

int ll::sum_rec(){
   return sum_rec_helper(head);
}

bool ll::equals(const ll& other){
    // 1. Controllo base sulle lunghezze
    int len_this = 0, len_other = 0;
    
    node* p1 = this->head;
    while(p1 != nullptr) { 
        len_this++; 
        p1 = p1->next; 
    }
    
    node* p2 = other.head;
    while(p2 != nullptr) { 
        len_other++; 
        p2 = p2->next; 
    }
    
    // Se le lunghezze sono diverse, non possono avere gli stessi elementi
    if(len_this != len_other) {
        return false;
    }

    node* pc = this->head;
    while(pc != nullptr){

        int count_this = 0;
        int count_other = 0;

        //contiamo quante volte pc->info appare in this
        node* curr_this = this->head;
        while(curr_this != nullptr){
            if(curr_this->info == pc->info){
                count_this++;
            }
            curr_this = curr_this->next;
        }

        //contiao quante volte appare in other
        node* curr_other = other.head;
        while(curr_other != nullptr){
            if(curr_other->info == pc->info){
                count_other++;
            }
            curr_other = curr_other->next;
        }

        //confronta le occorrenze
        if(count_other != count_this)
            return false;
        
        //prossimo valore
        pc = pc->next;
    }
    return true;
}

ll& ll::operator=(const ll& other){
    if(this != &other){
        //svuota tutto
        while(this->head != nullptr){
            node* tmp = this->head;
            this->head = this->head->next;
            delete tmp;
        }

        //deep-copy all
        if(other.head == nullptr){
            return *this;
        }

        node* pc = this->head;
        node* curr = other.head;

        while(curr != nullptr){
            node* tmp = new node{curr->info, nullptr};
            if(this->head == nullptr){
                this->head = tmp;   //niente next qui
                pc = this->head;
            }else{
                pc->next = tmp;
                pc = tmp;
            }

            curr = curr->next;
        }
    }
    return *this;
}

bool ll::operator==(const ll& other) const{
    if(this == &other){
        return true;
    }

    node* pc = this->head;
    node* curr = other.head;

    while(pc != nullptr && curr != nullptr){
        if(pc->info != curr->info){
            return false;
        }
        pc = pc->next;
        curr = curr->next;
    }

    if((pc == nullptr && curr != nullptr) || (curr == nullptr && pc != nullptr)){
        return false;
    }
    
    return true;

}

bool ll::operator!=(const ll& other) const{
    return !(*this == other);
}

ll ll::operator+(const ll& other) const{

    ll lista;
    node* pc = this->head;
    node* curr = other.head;

    while(pc != nullptr){
        lista.append(pc->info);

        pc = pc->next;
    }

    while(curr != nullptr){
        lista.append(curr->info);

        curr = curr->next;
    }

    return lista;
}

void ll::duplicate_odd_helper(node* pc){
    if(pc == nullptr) return;

    if(!(pc->info % 2 == 0)){
        node* tmp = new node{pc->info, pc->next};
        pc->next = tmp;

        duplicate_odd_helper(pc->next->next); //salta quello appena inserito
    }else{
        duplicate_odd_helper(pc->next);
    }
}

void ll::duplicate_odd(){
    duplicate_odd_helper(head);
}

void ll::remove_up_to_sum_helper(node*& pc, int sum){
    if(pc == nullptr){
        return;
    }

    if(sum - pc->info <= 0){
        return;
    }

    //salviamo il valore
    int val = pc->info;

    //rimozione testa
    node* tmp = pc;
    pc = pc->next;
    delete tmp;

    remove_up_to_sum_helper(pc, sum - val);
}

void ll::remove_up_to_sum(int const sum){
    remove_up_to_sum_helper(head, sum);
}

int ll::primiKpari(int k){
    if(head == nullptr) return 0;

    //cotrollo grandezza
    node* pc = head;
    int count = 0;
    int pos = 0;
    while(pc != nullptr && pos < k){
        if(pc->info % 2 == 0)
            count++;
        
        pos++;
        pc = pc->next;
    }

    return count;
}

int ll::countfrom0(int& count) const{
    //count nummbers that occurs after last 0

    node* pc = head;
    count = 0;

    while(pc != nullptr){
        if(pc->info == 0){
            count = 0;
        }else{
            count++;
        }
            
        pc = pc->next;
    }
    
    return count;

}

void ll::swap_pairs(){
    if(head == nullptr || head->next == nullptr){
        return;
    }

    node* prev = nullptr;
    node* pc = head;
    
    while(pc != nullptr && pc->next != nullptr){
        node* second = pc->next;
        pc->next = second->next;
        second->next = pc;

        if(prev == nullptr){
            head = second;
        }else{
            prev->next = second;
        }
        prev = pc;
        pc = pc->next;
    }

}

//sposta gli ultimi k elementi in testa
//[A]->[B]->[C]->[D]->[E]->[F]
void ll::rotate(int k){

    if(head == nullptr || k <= 0){
        return;
    }

    //conta lunghezza
    int len = 0;
    node* pc = head;
    node* tail = nullptr;

    while(pc != nullptr){
        if(pc->next == nullptr){
            tail = pc;
        }
        len++;
        pc = pc->next;
    }

    //esci se non ci sono elementi sufficienti
    if(len <= k){
        return;
    }

    //Trovare  le 2 parti della lista
    pc = head;  

    //esegui il numero di salti per arrivare ai k-esimi elementi finali
    for(int i = 0; i < len - k - 1; i++){
        pc = pc->next;  // pc = ultimo nodo [C]
    }

    //STATO: (head) [A]->[B]->[C]->(pc) [D]->[E]->[F] (tail)

    //NUOVA TESTA [D]
    //STATO: (head) [A]->[B]->[C]->(pc)| (new_head) [D]->[E]->[F] (tail)
    node* new_head = pc->next;

    //La coda originale punta alla testa originale [F->A]
    //STATO: (head) [A]->[B]->[C]->(pc)| (new_head) [D]->[E]->[F]->[A]
    tail->next = head;

    //Segnaliamo la nuova testa [D]
    //STATO: (head) [D]->[E]->[F]->[A]->[B]->[C]->(pc)->[D]
    head = new_head;

    //[C->nullptr]
    //STATO: (head) [D]->[E]->[F]->[A]->[B]->[C]->(pc = nullptr)
    pc->next = nullptr;

}

/*
int main() {
    // 1. Test costruttore di default
    ll lista1;

    // 2. Test prepend
    lista1.prepend(10);
    lista1.prepend(20);
    lista1.prepend(30); 
    // Aspettato concettualmente: 30 -> 20 -> 10

    // 3. Test append
    lista1.append(40);
    lista1.append(50); 
    // Aspettato concettualmente: 30 -> 20 -> 10 -> 40 -> 50

    // 4. Test costruttore di copia
    ll lista2(lista1);

    // Modifica per verificare che lista2 sia isolata (deep copy)
    lista2.append(60);
    
    // 5. Test move constructor
    ll lista3(std::move(lista1));
    // lista1 ora dovrebbe essere vuota, lista3 ha preso i suoi dati

    // 6. Test print
    lista3.print();

    ll lista4;
    std::cout << "Test insert su lista nuova e vuota (inserisco 5, 15, 1):" << std::endl;
    lista4.insert(5);
    lista4.insert(15);
    lista4.insert(1);
    lista4.insert_after(0, 15);
    lista4.print();

    std::cout<<"test remove"<<std::endl;
    lista4.remove_first_occ(1);
    lista4.print();
    
    std::cout<<"---------------------------------------------------"<<std::endl;
    std::cout<<"Test remove all"<<std::endl;
    ll lista5;
    lista5.insert(5);
    lista5.insert(5);
    lista5.insert(5);
    lista5.insert(5);
    lista5.insert(5);
    lista5.insert(5);
    lista5.print();

    lista5.remove_all_occ(5);
    lista5.print();

    std::cout<<"---------------------------------------------------"<<std::endl;
    std::cout<<"Test flip"<<std::endl;
    lista3.print();
    lista3.flip();
    lista3.print();

    lista3.flip_rec();
    lista3.print();

    std::cout<<"---------------------------------------------------"<<std::endl;
    std::cout<<"Test sum"<<std::endl;    

    int sum3 = lista3.sum();
    int sum2 = lista2.sum_rec();

    std::cout<<"somme: "<<sum3<<" - "<< sum2<<std::endl;

    std::cout<<"---------------------------------------------------"<<std::endl;
    std::cout<<"Test sort"<<std::endl;

    lista2.print();
    lista2.sort();
    lista2.print();
    
    std::cout << "---------------------------------------------------" << std::endl;
    std::cout << "Test operator=, ==, != ed equals" << std::endl;
    ll listaA;
    listaA.append(1); listaA.append(2); listaA.append(3);
    
    ll listaB;
    listaB = listaA; // Test operatore di assegnamento (Deep Copy)
    
    std::cout << "ListaA: "; listaA.print();
    std::cout << "ListaB: "; listaB.print();
    std::cout << "ListaA == ListaB? " << (listaA == listaB ? "Si" : "No") << std::endl;
    
    listaB.append(4);
    std::cout << "Dopo aggiunta a B, ListaA != ListaB? " << (listaA != listaB ? "Si" : "No") << std::endl;

    std::cout << "---------------------------------------------------" << std::endl;
    std::cout << "Test operator+ (Concatenazione)" << std::endl;
    ll listaC = listaA + listaB;
    std::cout << "ListaC (A + B): "; listaC.print();

    std::cout << "---------------------------------------------------" << std::endl;
    std::cout << "Test duplicate_odd" << std::endl;
    ll listaDispari;
    listaDispari.append(1); listaDispari.append(2); listaDispari.append(3);
    std::cout << "Prima: "; listaDispari.print();
    listaDispari.duplicate_odd();
    std::cout << "Dopo (atteso 1 - 1 - 2 - 3 - 3): "; listaDispari.print();

    std::cout << "---------------------------------------------------" << std::endl;
    std::cout << "Test remove_up_to_sum" << std::endl;
    ll listaSum;
    listaSum.append(10); listaSum.append(20); listaSum.append(30);
    std::cout << "Prima (Target 25): "; listaSum.print();
    listaSum.remove_up_to_sum(25);
    std::cout << "Dopo (atteso 20 - 30): "; listaSum.print();

    std::cout << "---------------------------------------------------" << std::endl;
    std::cout << "Test primiKpari" << std::endl;
    ll listaPari;
    listaPari.append(2); listaPari.append(4); listaPari.append(5); listaPari.append(6);
    std::cout << "Lista: "; listaPari.print();
    std::cout << "Primi 3 elementi, quanti pari? (atteso 2): " << listaPari.primiKpari(3) << std::endl;

    std::cout << "---------------------------------------------------" << std::endl;
    std::cout << "Test countfrom0" << std::endl;
    ll listaZeri;
    listaZeri.append(1); listaZeri.append(0); listaZeri.append(2); listaZeri.append(3);
    int count_zero = 0;
    listaZeri.countfrom0(count_zero);
    std::cout << "Lista: "; listaZeri.print();
    std::cout << "Elementi dopo l'ultimo 0 (atteso 2): " << count_zero << std::endl;

    std::cout << "---------------------------------------------------" << std::endl;
    std::cout << "Test swap_pairs" << std::endl;
    ll listaSwap;
    listaSwap.append(1); listaSwap.append(2); listaSwap.append(3); listaSwap.append(4); listaSwap.append(5);
    std::cout << "Prima: "; listaSwap.print();
    listaSwap.swap_pairs();
    std::cout << "Dopo (atteso 2 - 1 - 4 - 3 - 5): "; listaSwap.print();

    std::cout << "---------------------------------------------------" << std::endl;
    std::cout << "Test rotate" << std::endl;
    ll listaRot;
    listaRot.append(10); listaRot.append(20); listaRot.append(30); listaRot.append(40); listaRot.append(50);
    std::cout << "Prima (k=2): "; listaRot.print();
    listaRot.rotate(2);
    std::cout << "Dopo (atteso 40 - 50 - 10 - 20 - 30): "; listaRot.print();

    std::cout<<"END OF PROGRAMM HEREEEE"<<std::endl;
    return 0;
    
}
*/