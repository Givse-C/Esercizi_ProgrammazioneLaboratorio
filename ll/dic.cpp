#include<iostream>
#include<string>

using namespace std;

class Dict{
  public:
    Dict();
    ~Dict();

    int& at(string pos);
    void print() const;
    bool operator<=(const Dict& d) const;
    bool operator==(const Dict& d) const;
    Dict& operator+=(const Dict& d);

  private:
    struct Cella{
      string key;
      int val;
      Cella* next;
    };

    typedef Cella* pCella;

    pCella head;

    bool presente(string l);
};

//Default constructor. Do not change
Dict::Dict() {
  head = nullptr;
}

//Destructor. Do not change
Dict::~Dict() {
  pCella pc;
  while (head) {
    pc = head;
    head = head->next;
    delete pc;
  }
}

//Print elements. Do not change
void Dict:: print() const {
  cout<<"OUTPUT"<<endl;
  pCella pc = head;

  while (pc) {
    cout<<pc->key<<":"<<pc->val<<endl;
    pc = pc->next;
  }
  cout<<"---"<<endl;
}

// return true if pos is present
bool Dict::presente(string l) {
    bool res = false;
    if (head != nullptr) {
        pCella pc = head;
        while(res == false && pc != nullptr) {
            if(pc->key == l) {
                res = true;
            } else {
                pc = pc->next;
            }
        }
    }
    return res;
}

// Exercise 1
// Implement: the method 'at' returns a reference to the 'value'
// field of the node whose key is equal to 'pos', if it exists;
// otherwise, it creates a new node at the end of the list
// with 'pos' as the key and 0 as the value,
// and returns a reference to the 'value' field of this new node.

int& Dict::at(string pos) {
    if(presente(pos) == true){
        Cella* pc = head;

        while(pc->key != pos){
            pc = pc->next;
        }
        return pc->val;
    }else{
        Cella* tmp = new Cella{pos, 0, nullptr};

        if(head == nullptr){
            head = tmp;
            return tmp->val;
        }
        Cella* pc = head;
        
        while(pc->next != nullptr){
            pc = pc->next;   
        }

        pc->next = tmp;
        
        return tmp->val;
    }
}

// Exercise 2
// Returns true if *this is a subset of the elements in d,
// that is, all key-value pairs in *this are also present
// in Dict d (even if in a different order)
bool Dict::operator<=(const Dict& d) const {
    if(this == &d) return true;

    int len_this = 0;
    Cella* pc = this->head;
    while(pc != nullptr){
        len_this++;
        pc = pc->next;
    }

    int len_d = 0;
    Cella* curr = d.head;
    while(curr!= nullptr){
        len_d++;
        curr = curr->next;
    }   

    if(len_this > len_d) return false;  //come == fino a qui ma cambia la condizione

    int count_d = 0;
    int count_this = 0;

    Cella* ptr = this->head;
    while(ptr != nullptr){
        pc = this->head;
        count_this = 0;
        while(pc != nullptr){
            if((pc->val == ptr->val) && (pc->key == ptr->key)){
                count_this++;
            }

            pc = pc->next;
        }

        curr = d.head;
        count_d = 0;
        while(curr != nullptr){
            if((curr->val == ptr->val) && (curr->key == ptr->key)){
                count_d++;
            }

            curr = curr->next;
        }

        //anche qui come ==

        if(count_d < count_this) 
            return false;

        ptr = ptr->next;
        
    }

    return true;
}

// Exercise 2
// Returns true if *this has the same elements as d,
// even if in a different order
bool Dict::operator==(const Dict& d) const {
    if(this == &d) return true;
    
    int len_this = 0;
    Cella* pc = this->head;

    while(pc != nullptr){
        len_this++;
        pc = pc->next;
    }

    int len_d = 0;
    Cella* curr = d.head;
    while(curr != nullptr){
        len_d++;
        curr = curr->next;
    }

    if(len_d != len_this) return false;

    int this_occ = 0;
    int d_occ = 0;

    Cella* ptr = this->head;

    while(ptr != nullptr){
        pc = this->head;
        this_occ = 0;

        while(pc != nullptr){
            if((pc->val == ptr->val) && (pc->key == ptr->key)){
                this_occ++;
            }
            pc = pc->next;
        }

        curr = d.head;
        d_occ = 0;
        while(curr != nullptr){
            if((curr->val == ptr->val) && (curr->key == ptr->key)){
                d_occ++;
            }
            curr = curr->next;
        }

        if(this_occ != d_occ) return false;

        ptr = ptr->next;
    }

    return true;
    
}

// Exercise 3
// Adds all elements from the parameter d whose key is not
// already present in *this.
// In other words, for each element in d, if its key is already
// present in *this, it is ignored; if it is not present,
// it is added to the end of the list. 
// At the end, *this is returned.
Dict& Dict::operator+=(const Dict& d) {
    Cella* curr = d.head;

    while(curr != nullptr){
        if(this->presente(curr->key) == false){
            Cella* tmp = new Cella{curr->key, curr->val, nullptr};

            if(this->head == nullptr){
                head = tmp;
            }else{
                Cella* pc = this->head;
                while(pc->next != nullptr){
                    pc = pc->next;
                }

                pc->next = tmp;
            }

        }
        curr = curr->next;
    }
    return *this;
}