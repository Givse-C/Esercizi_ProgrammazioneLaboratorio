#include "vec_que.hpp"

queue::queue(){}

queue::queue(const queue& q){
    this->v = q.v;  
}

queue& queue::operator=(const queue& q){
    if(this != &q){
        this->v = q.v;
    }
    return *this;
}

queue::~queue(){}

void queue::enqueue(int n){
    v.push_back(n);
}

void queue::dequeue(){
    if(v.empty()) return;
    v.erase(v.begin());
}

int& queue::head(){
    return *v.begin();
}

const int& queue::head() const{
    return *v.begin();
}

bool queue::is_empty()const{
    return v.empty();
}

int queue::size() const{
    return v.size();
}

void queue::clear(){
    v.clear();
}

void queue::reverse(){
    int start = 0;
    int end = v.size() - 1;

    while(start <= end){
        int tmp = v.at(start);
        v.at(start) = v.at(end);
        v.at(end) = tmp;

        start++;
        end--;
    }

}

void queue::sort(){
    // 1. Controllo anti-vuoto
    if(v.empty() || v.size() <= 1) return;

    for(int i = 0; i < v.size(); i++){
        // 2. j parte da 1 e va fino alla fine del vettore
        for(int j = 1; j < v.size(); j++){
            if(v.at(j) < v.at(j - 1)){ 
                // 3. Scambio corretto usando tmp
                int tmp = v.at(j);
                v.at(j) = v.at(j - 1);
                v.at(j-1) = tmp;
            }
        }
    }
}

void queue::sort_v(){
    if(v.empty() || v.size() <= 1) return;
    
    int meta = v.size() / 2;

    // PRIMA METÀ: Discesa (Decrescente)
    for(int i = 0; i < meta; i++){
        for(int j = 1; j < meta; j++){
            if(v.at(j) > v.at(j-1)){ 
                int tmp = v.at(j);
                v.at(j) = v.at(j - 1);
                v.at(j-1) = tmp;  
            }
        }
    }

    // SECONDA METÀ: Salita (Crescente)
    for(int i = meta; i < v.size(); i++){
        // j parte da meta + 1 per non invadere la prima metà!
        for(int j = meta + 1; j < v.size(); j++){
            if(v.at(j) < v.at(j - 1)){ 
                int tmp = v.at(j);
                v.at(j) = v.at(j - 1);
                v.at(j-1) = tmp;
            }
        }
    }
}

void queue::merge_alternate(queue& other){
    std::vector<int> vec;

    int i = 0;   
    int j = 0;

    while(i < this->v.size() && j < other.size()){
        vec.push_back(this->v[i]);

        vec.push_back(other.v[j]);

        i++;
        j++;
    }

    while(i < this->v.size()){
        vec.push_back(this->v[i]);
        i++;
    }

    while(j < other.v.size()){
        vec.push_back(other.v[j]);
        j++;
    }

    this->v = vec;
    other.clear();
}

void queue::merge_sort(queue& other){
    //oridno in principio i 2 singoli vettori
    for(int k = 0; k < this->v.size(); k++){
        for(int l = 1; l < this->v.size(); l++){
            if(this->v[l] < this->v[l - 1]){
                int tmp = this->v[l];
                this->v[l] = this->v[l - 1];
                this->v[l - 1] = tmp;
            }
        }

    }

    for(int k = 0; k < other.v.size(); k++){
        for(int l = 1; l < other.v.size(); l++){
            if(other.v[l] < other.v[l - 1]){
                int tmp = other.v[l];
                other.v[l] = other.v[l - 1];
                other.v[l - 1] = tmp;
            }
        }

    }

    std::vector<int> vec;

    int i = 0;
    int j = 0;

    while(i < this->size() && j < other.size()){
        if(this->v[i] <= other.v[j]){
            vec.push_back(this->v[i]);
            i++;
        }else{
            vec.push_back(other.v[j]);
            j++;
        }
    }

    while(i < this->size()){
        vec.push_back(this->v[i]);
        i++;
    }

    while(j < other.size()){
        vec.push_back(other.v[j]);
        j++;
    }

    this->v = vec;
    other.v.clear();
}

void queue::remove_all_occ(int val){
    int i = v.size() - 1;
    while(i >= 0){
        if(v[i] == val){
            v.erase(v.begin() + i);
        }
        i--;
    }
}

bool queue::is_palindrome() const{
    if(v.empty()){
        return true;
    }

    int start = 0;
    int end = v.size() - 1;

    while(start <= end){
        if(v[start] != v[end]){
            return false;
        }

        start++;
        end--;
    }

    return true;
}

int queue::count_apex() const{
    if(v.empty()){
        return 0;
    }

    if(v.size() <= 2){
        return 0;
    }

    int count = 0;

    for(int i = 1; i < v.size() - 1; i++){
        if(v[i] > v[i - 1] && v[i] > v[i + 1]){
            count++;
        }
    }

    return count;
}