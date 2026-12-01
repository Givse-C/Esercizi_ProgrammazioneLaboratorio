#include <iostream>
#include <vector>

class stack{
    private:
        struct node{
            std::vector<int> v;
            node* next;
        };
        
        node* head;

    public:
        stack();
        stack(const stack& other);
        ~stack();
        stack& operator=(const stack& other);

        //metodi primitivi
        void push(std::vector<int>& vec);
        void pop();
        std::vector<int> get_top();

        //metodi extra 
        std::vector<int> get_bottom();
        void sort();


};

stack::stack(){
    head = nullptr;
}

stack::stack(const stack& other){
    this->head = nullptr;

    node* curr = other.head;
    node* pc = this->head;

    while(curr != nullptr){
        node* tmp = new node{curr->v, nullptr};

        if(this->head == nullptr){
            pc = this->head = tmp;
        }else{
            pc->next = tmp;
            pc = tmp;
        }

        curr = curr->next;
    }
    
}

stack::~stack(){
    while(this->head != nullptr){
        node* tmp = head;
        head = head->next;
        delete tmp;
    }
}

stack& stack::operator=(const stack& other){
    if(this != &other){
        while(this->head != nullptr){
            node* tmp = this->head;
            head = head->next;
            delete tmp;
        }

        node* pc = this->head;
        node* curr = other.head;

        while(curr != nullptr){
            node* tmp = new node{curr->v, nullptr};

            if(this->head == nullptr){
                pc = this->head = tmp;
            }else{
                pc->next = tmp;
                pc = tmp;
            }

            curr = curr->next;
        }
    }

    return *this;
}

//nello stack si aggiunge in testa e si rimuove in testa
void stack::push(std::vector<int>& vec){
    node* tmp = new node{vec, nullptr};

    tmp->next = head;
    head = tmp;

}

void stack::pop(){
    if(head == nullptr) return;

    node* tmp = head;
    head = head->next;
    delete tmp;
}

std::vector<int> stack::get_top(){
    if(head == nullptr) return{};

    return head->v;
}

std::vector<int> stack::get_bottom(){
    if(head == nullptr) return{};

    node* pc = head;

    while(pc->next != nullptr){
        pc = pc->next;
    }

    return pc->v;
}

int sum(std::vector<int>& vec){
    if(vec.empty()) return 0;
    int sum = 0;
    for(int i = 0; i < vec.size(); i++){
        sum+=vec[i];
    }

    return sum;
}

//ordinamento in base alla somma degli elemmenti del vettore
void stack::sort(){
    if(head == nullptr || head->next == nullptr) return;

    node* pc = head;
    node* prev = nullptr;
    node* node_next = nullptr;

    while(pc != nullptr){
        node* min = pc;
        node* prev_min = nullptr;

        node* prev_curr = pc;
        node* curr = pc->next;

        //cercare nodo minimo
        while(curr != nullptr){
            if(sum(curr->v) < sum(min->v)){
                min = curr;
                prev_min = prev_curr;
            }

            prev_curr = curr;
            curr = curr->next;
        }

        //scollega
        if(prev_min != nullptr){
            prev_min->next = min->next;
        }else{
            pc = pc->next;
        }

        min->next = nullptr;
        
        //riattacca
        if(prev == nullptr){
            prev = min;
            node_next = min;
        }else{
            node_next->next = min;
            node_next = min;
        }

    }

    head = prev;

}