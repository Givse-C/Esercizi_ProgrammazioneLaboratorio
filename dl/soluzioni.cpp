#include "class_dl.hpp"
#include <iostream>

dl::dl(){
    head = tail = nullptr;
}

dl::dl(const dl& other){
    
    node* pc = this->head = nullptr;
    node* curr = other.head;
    this->tail = nullptr;

    while(curr != nullptr){
        node* new_node = new node{curr->info, nullptr, nullptr};
        if(this->head == nullptr){
            head = tail = new_node;    
            pc = new_node;
        }else{
            pc->next = new_node;
            new_node->prev = pc;

            pc = new_node;
        }
        
        this->tail = new_node;
        
        curr = curr->next;
    }
    
}

dl::dl(dl&& other){
    this->head = other.head;
    this->tail = other.tail;

    other.head = other.tail = nullptr;
}

dl::~dl(){
    while(head != nullptr){
        node* pc = head;
        head = head->next;
        delete pc;
    }
}

void dl::prepend(int e){
    node* new_node = new node{e, nullptr, nullptr};

    if(head == nullptr){
        head = tail = new_node;
    }else{
        new_node->next = head;
        head->prev = new_node;

        head = new_node;
    }
}

void dl::append(int e){
    node* new_node = new node{e, nullptr, nullptr};

    if(head == nullptr){
        tail = head = new_node;
    }else{
        new_node->prev = tail;
        tail->next = new_node;
        
        tail = new_node;
    }
}

void dl::insert(int e){
    node* new_node = new node{e, nullptr, nullptr};

    //vuota
    if(head == nullptr){
        head = tail = new_node;
        return;
    }
    
    //inserimento in testa
    if(e < head->info){
        new_node->next = head;
        head->prev = new_node;

        head = new_node;
        return;
    }

    //inserimento standard
    node* pc = head->next;

    while(pc != nullptr && pc->info <= e){
        pc = pc->next;
    }

    if(pc == nullptr){
        new_node->prev = tail;
        tail->next = new_node;

        tail = new_node; 
        return;
    }

    new_node->next = pc;
    new_node->prev = pc->prev;
 
    pc->prev->next = new_node;
    pc->prev = new_node;
  
}

void dl::insert_after(int e, int const num){

    node* pc = head;
    while(pc != nullptr && pc->info != num){    //pc->info == e <wrong condition>
        pc = pc->next;
    }

    //se non esiste num non inserire, creo new_node quando serve altrimenti memory leak qui
    if(pc == nullptr){
        return;
    }

    //inserimento in cosa
    if(pc->info == num && pc->next == nullptr){ //pc->info == e <wrong condition>
        node* new_node = new node{e, nullptr, nullptr};
        new_node->prev = tail;
        tail->next = new_node;

        tail = new_node;
        return;     //missing
    }

    node* new_node = new node{e, nullptr, nullptr}; 
    new_node->prev = pc;
    new_node->next = pc->next;

    pc->next->prev = new_node;
    pc->next = new_node;

}

void dl::remove(int e){
    //empty list
    if(head == nullptr){
        return;
    }

    //rimozione in testa
    if(head->info == e){
        node* tmp = head;
        head = head->next;

        if(head == nullptr){    //la lista aveva un solo nodo
            tail = nullptr;
        }else{
            head->prev = nullptr;
        }

        delete tmp;
        return;

    }

    node* pc = head;
    while(pc != nullptr && pc->info != e){
        pc = pc->next;
    }

    if(pc == nullptr){
        return; //no found
    }

    //rimozione in coda
    if(pc == tail){
        tail = tail->prev;
        tail->next = nullptr;
        delete pc;
        return;
    }

    pc->prev->next = pc->next;
    pc->next->prev = pc->prev;
    delete pc;
}

void dl::remove_after(int e){
    if(head == nullptr || head->next == nullptr){
        return;
    }

    node* pc = head;
    while(pc != nullptr && pc->info != e){
        pc = pc->next;
    }

    if(pc == nullptr){
        return;
    }

    if(pc == tail){
        return;
    }

    if(pc->next == tail){
        pc = pc->next;
        tail = tail->prev;
        tail->next = nullptr;
        delete pc;
        return;
    }

    pc = pc->next;
    pc->prev->next = pc->next;
    pc->next->prev = pc->prev;
    delete pc;
}

void dl::remove_last_occ(int e){
    if(head == nullptr){
        return;
    }

    if(head->next == nullptr && head->info == e){
        node* tmp = head;
        head = tail = nullptr;
        delete tmp;
        return;
    }

    node* pc = head;
    node* last = nullptr;

    while(pc != nullptr){
        if(pc->info == e){
            last = pc;
        }
        pc = pc->next;
    }

    if(last == nullptr){
        return;
    }

    if(last == head){
        head = head->next;
        head->prev = nullptr;

        delete last;
        return;
    }

    if(last == tail){
        tail = tail->prev;
        tail->next = nullptr;
        
        delete last;
        return;
    }

    last->prev->next = last->next;
    last->next->prev = last->prev;

    delete last;
}

void dl::remove_all_occ(int e){
    if(head == nullptr){
        return;
    }

    while(head != nullptr && head->info == e){
        node* tmp = head;
        head = head->next;

        if(head == nullptr){
            head = tail = nullptr;
        }else{
            head->prev = nullptr;
        }
        
        delete tmp;
   
    }

    node* pc = head;
    while(pc != nullptr){
        if(pc->info == e){
            node* tmp = pc;

            if(pc == tail){
                tail = tail->prev;
                tail->next = nullptr;

                pc = tail;
                delete tmp;
                return;
            }else{
                pc->next->prev = pc->prev;
                pc->prev->next = pc->next;

                pc = pc->prev;
                delete tmp;
            }

        }

        pc = pc->next;

    }

}

void dl::print() const{
    node* pc = head;
    while(pc != nullptr){
        std::cout<<pc->info<<" - ";
        pc = pc->next;
    }
    std::cout<<std::endl;
}

bool dl::present(int e){
    node* pc = head;
    while(pc != nullptr){
        if(pc->info == e){
            return true;
        }

        pc = pc->next;
    }
    return false;
}

int dl::sum(){
    int sum = 0;
    node* pc = head;

    while(pc != nullptr){
        sum+=pc->info;

        pc = pc->next;
    }

    return sum;

}

void dl::sort(){
    if(head == nullptr || head->next == nullptr){
        return;
    }
    node* pc = head;

    while(pc != nullptr){
        node* min = pc;
        node* curr = pc->next;

        while(curr != nullptr){
            if(curr->info < min->info){
                min = curr;
            }

            curr = curr->next;
        }

        if(min != pc){
            int temp = pc->info;
            pc->info = min->info;
            min->info = temp;
        }

        pc = pc->next;

    }

}

//sort spostando i puntatori
void dl::sort_pointers(){
    if(head == nullptr || head->next == nullptr){
        return;
    }

    node* pc = head;

    while(pc != nullptr){
        node* min = pc;
        node* curr = pc->next;

        while(curr != nullptr){
            if(curr->info < min->info){
                min = curr;
            }
            curr = curr->next;
        }

        if(min == pc){
            pc = pc->next;
        }else{
            if(min == tail){
                tail = tail->prev;
                tail->next = nullptr;
            }else{
                min->prev->next = min->next;
                min->next->prev = min->prev;
            }

            if(pc == head){
                pc->prev = min;
                min->prev = nullptr;
                min->next = pc;

                head = min;

            }else{
                min->next = pc;
                min->prev = pc->prev;

                pc->prev->next = min;
                pc->prev = min;
            }

        }

    }

}

bool dl::equals(const dl& other) {
    node* pc = this->head;
    size_t this_len = 0;

    while(pc != nullptr){
        this_len++;
        pc = pc->next;
    }

    node* curr = other.head;
    size_t other_len = 0;

    while(curr != nullptr){
        other_len++;

        curr = curr->next;
    }

    if(this_len != other_len){
        return false;
    }

    node* ptr = this->head;

    while(ptr != nullptr){
        int count_this_occ = 0;
        int count_other_occ = 0;

        node* pc = this->head;
        while(pc != nullptr){
            if(pc->info == ptr->info){
                count_this_occ++;
            }
            pc = pc->next;
        }
        
        node* curr = other.head;
        while(curr != nullptr){
            if(curr->info == ptr->info){
                count_other_occ++;
            }
            curr = curr->next;
        }

        if(count_this_occ != count_other_occ){
            return false;
        }

        ptr = ptr->next;

    }
    return true;
}

dl& dl::operator=(const dl& other){
    if(this != &other){

        while(head != nullptr){
            node* tmp = head;
            head = head->next;
            delete tmp;
        }

        node* pc = this->head;
        node* curr = other.head;

        while(curr != nullptr){
            node* tmp = new node{curr->info, nullptr, nullptr};

            if(head == nullptr){
                head = tail = tmp;
                pc = tmp;
            }else{
                pc->next = tmp;
                tmp->prev = pc;
                pc = pc->next;

            }
            curr = curr->next;
        }
        tail = pc;

    }
    return *this;
}

bool dl::operator==(const dl& other)const{
    if(this == &other) return true;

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
        return  false;
    }

    return true;
}

bool dl::operator!=(const dl& other)const{
    return !(*this == other);
}

dl dl::operator+(const dl& other){
    dl lista;
    node* pc = this->head;
    node* curr = other.head;
    node* ptr = lista.head;

    while(pc != nullptr){
        node* tmp = new node{pc->info, nullptr, nullptr};

        if(ptr == nullptr){
            lista.head = lista.tail = tmp;
            ptr = tmp;
        }else{
            ptr->next = tmp;
            tmp->prev = ptr;

            ptr = ptr->next;
        }

        pc = pc->next;
    }

    while(curr != nullptr){
        node* tmp = new node{curr->info, nullptr, nullptr};

        if(ptr == nullptr){
            lista.head = lista.tail = tmp;
            ptr = tmp;
        }else{
            ptr->next = tmp;
            tmp->prev = ptr;

            ptr = ptr->next;

        }
        curr = curr->next;
        
    }

    lista.tail = ptr;

    return lista;
}

void dl::remove_up_to_sum(int const sum){
    if(head == nullptr){
        return;
    }

    node* pc = this->head;
    int curr_sum = 0;

    while(pc != nullptr){
        if(curr_sum + pc->info < sum){
            curr_sum+=pc->info;

            node* prox = pc->next;
            if(pc == head){
                head = head->next;
                
                if(head == nullptr){
                    tail = nullptr;
                }else{
                    head->prev = nullptr;
                }

                delete pc;

            }else if(pc == tail){
                tail = tail->prev;
                tail->next = nullptr;

                delete pc;

            }else{
                pc->next->prev = pc->prev;
                pc->prev->next = pc->next;

                delete pc;
            }

            pc = prox;

        }else{
            break; //appena un elemento farebbe raggiungere/superare sum ci si ferma
        }

    }

}

void dl::duplicate_odd(){
    if(head == nullptr){
        return;
    }

    node* pc = head;

    while(pc != nullptr){
        
        if(pc->info % 2 != 0 && pc != tail){
            node* tmp = new node{pc->info, nullptr, nullptr};
            tmp->prev = pc;
            tmp->next = pc->next;

            pc->next->prev = tmp;
            pc->next = tmp;

            pc = pc->next->next;
        }else if(pc->info % 2 != 0 && pc == tail){
            node* tmp = new node{pc->info, nullptr, nullptr};
            tmp->prev = tail;
            tail->next = tmp;

            tail = tmp;
            pc = nullptr;
        }else{
            pc = pc->next;
        }    
    }
}

void dl::swap_pairs(){
    node* pc = head;
    while ((pc != nullptr && pc->next != nullptr)){
        node* curr = pc->next;

        int tmp = pc->info;
        pc->info = curr->info;
        curr->info = tmp;

        pc = pc->next->next;
    }
    
}

void dl::rotate(int k){
    if(head == nullptr || k <= 0){
        return;
    }

    int len = 0;

    for(node* pc = head; pc != nullptr; pc = pc->next){
        len++;
    }

    if(len > k){
        node* pc = head;
        for(int i = 0; i < len - k - 1; i++){ 
            pc = pc->next;
        }

        //separazione
        node* new_head = pc->next;
        new_head->prev = nullptr;
        head->prev = tail;

        tail->next = head;
        pc->next = nullptr;

        head = new_head;
        tail = pc;

    }
}

int dl::countfrom0(int& count) const{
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

int dl::primiKpari(int k){
    node* pc = head;
    int i = 0;
    int count = 0;
    while(pc != nullptr && i < k){
        if(pc->info % 2 == 0){
            count++;
        }

        i++;
        pc = pc->next;
    }
    return count;
}

int main() {
    std::cout << "=== TEST COSTRUTTORI E INSERIMENTO BASE ===" << std::endl;
    dl lista1;
    
    lista1.append(20);
    lista1.append(30);
    lista1.prepend(10);
    // Atteso: 10 - 20 - 30
    std::cout << "Dopo prepend(10), append(20), append(30): ";
    lista1.print();

    lista1.insert(25);
    lista1.insert_after(35, 30);
    // Atteso: 10 - 20 - 25 - 30 - 35
    std::cout << "Dopo insert(25) e insert_after(35, dopo il 30): ";
    lista1.print();

    std::cout << "\n=== TEST COSTRUTTORI DI COPIA E SPOSTAMENTO ===" << std::endl;
    dl lista2(lista1);
    std::cout << "Copia (lista2): ";
    lista2.print();
    
    dl lista3(std::move(lista1));
    std::cout << "Move (lista3 ha rubato lista1): ";
    lista3.print();
    std::cout << "Lista1 ora dovrebbe essere vuota: ";
    lista1.print();

    std::cout << "\n=== TEST RIMOZIONE ===" << std::endl;
    dl listaRem;
    listaRem.append(1); listaRem.append(2); listaRem.append(3); listaRem.append(2); listaRem.append(4); listaRem.append(7);
    std::cout << "Originale: "; listaRem.print();
    
    dl listaRem2(listaRem);
    dl listaRem3(listaRem);

    listaRem.remove(7);
    listaRem.remove(1);
    //listaRem.remove(3);
    listaRem.remove(2);
    std::cout << "remove(7 - 1 - 2): "; listaRem.print(); // atteso: 3 - 2 - 4
    std::cout<<"********************************************************"<<std::endl;
    
    std::cout<<"Originaleeee: "; listaRem2.print();
    listaRem2.remove_last_occ(2);
    listaRem2.remove_last_occ(1);
    listaRem2.remove_last_occ(7);
    std::cout << "remove_last_occ(1 - 2 - 7): "; listaRem2.print(); // atteso: 2 - 3 - 4

    
    std::cout<<"********************************************************"<<std::endl;
    listaRem3.append(2); listaRem3.append(2); listaRem3.append(2); listaRem3.append(3);
    listaRem3.prepend(1);
    std::cout << "originaleeeeeee: "; listaRem3.print(); // 1 - 1 - 2 - 3 - 2 - 4 - 7 - 2 - 2 - 2 - 3
    listaRem3.remove_all_occ(1);
    listaRem3.remove_all_occ(3);
    listaRem3.remove_all_occ(2);
    std::cout << "remove_all_occ(1, 3, 2): "; listaRem3.print(); // atteso: 4 - 7

    std::cout << "\n=== TEST UTILITY E ORDINAMENTO ===" << std::endl;
    dl listaOrd;
    listaOrd.append(50); listaOrd.append(10); listaOrd.append(40); listaOrd.append(20);
    std::cout << "Prima del sort: "; listaOrd.print();
    listaOrd.sort();
    std::cout << "Dopo il sort: "; listaOrd.print(); // 10 - 20 - 40 - 50
    
    std::cout << "Somma totale: " << listaOrd.sum() << std::endl;

    std::cout << "\n=== TEST OPERATORI ===" << std::endl;
    dl listaA; listaA.append(1); listaA.append(2);
    dl listaB; listaB.append(3); listaB.append(4);
    
    dl listaC = listaA + listaB;
    std::cout << "ListaC (A + B): "; listaC.print(); // 1 - 2 - 3 - 4
    
    dl listaD; listaD = listaC;
    std::cout << "ListaD (= ListaC): "; listaD.print();
    std::cout << "ListaC == ListaD? " << (listaC == listaD ? "Si" : "No") << std::endl;

    std::cout << "\n=== TEST METODI BASTARDI ===" << std::endl;
    
    // 1. Duplicate Odd
    dl listaOdd;
    listaOdd.append(1); listaOdd.append(2); listaOdd.append(3);
    listaOdd.duplicate_odd();
    std::cout << "Duplicate_odd (atteso 1-1-2-3-3): "; listaOdd.print();

    // 2. Remove up to sum
    dl listaSum;
    listaSum.append(10); listaSum.append(20); listaSum.append(30);
    listaSum.remove_up_to_sum(25);
    std::cout << "Remove up to sum 25 (atteso 20-30): "; listaSum.print();

    // 3. Primi K pari
    dl listaPari;
    listaPari.append(2); listaPari.append(4); listaPari.append(5); listaPari.append(6);
    std::cout << "primiKpari(3) (atteso 2): " << listaPari.primiKpari(3) << std::endl;

    // 4. Count from 0
    dl listaZero;
    listaZero.append(1); listaZero.append(0); listaZero.append(2); listaZero.append(3);
    int c = 0;
    listaZero.countfrom0(c);
    std::cout << "countfrom0 (atteso 2): " << c << std::endl;

    // 5. Swap Pairs
    dl listaSwap;
    listaSwap.append(1); listaSwap.append(2); listaSwap.append(3); listaSwap.append(4); listaSwap.append(5);
    listaSwap.swap_pairs();
    std::cout << "Swap pairs (atteso 2-1-4-3-5): "; listaSwap.print();

    // 6. Rotate
    dl listaRot;
    listaRot.append(10); listaRot.append(20); listaRot.append(30); listaRot.append(40); listaRot.append(50);
    listaRot.rotate(2);
    std::cout << "Rotate(2) (atteso 40-50-10-20-30): "; listaRot.print();

    std::cout << "\n=== FINE DEI TEST ===" << std::endl;
    return 0;
}