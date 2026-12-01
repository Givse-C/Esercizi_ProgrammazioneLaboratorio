#include <iostream>
#include<vector>
#include <string>
#include <cctype>
#include <cstdlib>


/*Write a function that reverses the elements of a vector of integers
IN PLACE (i.e., without creating a new vector).*/

void inverter(std::vector<int>& v){
    int start = 0;
    int end = v.size() - 1;

    if(v.empty()){
        std::cout<<"empty vector"<<std::endl;
        return;
    }

    while(start < end){
        int tmp = v.at(start);
        v.at(start) = v.at(end);
        v.at(end) = tmp;

        start++;
        end--;
    }
}

/*Write a function that, given a vector of integers, returns a NEW vector
containing only the even elements, preserving their order*/

std::vector<int> Evens_only(const std::vector<int>& v) { // Passaggio efficiente
    std::vector<int> vec; // Il nostro nuovo vettore
    
    for(int i = 0; i < v.size(); i++) {
        if(v.at(i) % 2 == 0) {
            vec.push_back(v.at(i));
        }
    }
    
    return vec; // Restituiamo il risultato al chiamante
}

/*Write a function that, given a vector of integers, returns a NEW vector
with all duplicate elements removed. The first occurrence of each element
must be preserved, and the relative order of elements must not change.*/

std::vector<int>OnlyOnce(const std::vector<int>& v){
    if(v.empty()) return v;

    std::vector<int> vec;
    
    vec.push_back(v.at(0)); //copia sempre il primo

    for(int i = 1; i < v.size(); i++){
        bool flag = false;
        for(int j = 0; j < vec.size(); j++){
            if(v.at(i) == vec.at(j))
                flag = true;
        }
        
        if(!flag)
            vec.push_back(v.at(i));
    }
    return vec;
}

/*Write a function that, given two vectors of integers that are each already
sorted in ascending order, returns a NEW vector containing all elements
of both vectors, also sorted in ascending order.*/

std::vector<int> MergeSort(const std::vector<int>& v, const std::vector<int>& vec){
    std::vector<int> res;
    int i = 0;
    int j = 0;

    if(v.empty())
        return vec;

    if(vec.empty())
        return v;

    while(i < v.size() && j < vec.size()){
        if(v.at(i) <= vec.at(j)){
            res.push_back(v.at(i));
            i++;
        }
        else{
            res.push_back(vec.at(j));
            j++;
        }       
    }
    
    while(j < vec.size()){
        res.push_back(vec.at(j));
        j++;
    }

    while(i < v.size()){
        res.push_back(v.at(i));
        i++;
    }
    
    return res;
}

/*Scrivi una funzione che riceve un std::vector<int> e restituisce la posizione 
(l'indice) del valore più grande. Se il massimo compare più volte, restituisci la prima posizione in cui lo trovi.*/
int getPos(const std::vector<int>& v){
    int pos = 0;
    int max = v.at(0);

    for(int i = 0; i < v.size(); i++){
        if(max < v.at(i)){
            pos = i;
            max = v.at(i);  //salvare il valore
        }
    }
    return pos;
}

/*Scrivi una funzione che riceve un std::vector<int> e un intero target. 
Deve restituire true se il target esiste nel vettore, false altrimenti.*/

bool in_here(const std::vector<int>& v, int target){
    bool flag = false;

    for(int i = 0; i < v.size(); i++){
        if(v.at(i) == target)
            flag = true;
    }
    return flag;
}

/*Write a function that, given a string, returns the number of vowels
(a, e, i, o, u — both lowercase and uppercase) it contains.*/
int count_vowels(std::string s){
    int count = 0;
    for(int i = 0; i < s.length(); i++){
        if(s.at(i) == 'A' || s.at(i) == 'E' || s.at(i) == 'I' || s.at(i) == 'O' || s.at(i) == 'U' || s.at(i) == 'a' || s.at(i) == 'e'
            || s.at(i) == 'i'|| s.at(i) == 'o' || s.at(i) == 'u')

            count++;
    }
    return count;
}

/*Scrivi una funzione che inverte il case di ogni lettera di una stringa, modificandola
in place: le maiuscole diventano minuscole e le minuscole diventano maiuscole.
I caratteri che non sono lettere restano invariati. Es: "Ciao Mondo!" -> "cIAO mONDO!"*/

void invert_case(std::string& s){
    int a = 'a' - 'A';
    for(int i = 0; i < s.length(); i++){
        if(s.at(i) >= 'A' && s.at(i) <= 'Z'){
            s.at(i) += a;
        }
        else if(s.at(i) >= 'a' && s.at(i) <= 'z'){
            s.at(i) -= a;           
        }
    }
}

/*Write a function that, given a string, returns the number of words it
contains. Words are separated by spaces. You can assume there are no
leading, trailing, or consecutive spaces.*/

int count_words(const std::string& s){
    if(s.empty()) return 0;

    int count = 1;

    for(int i = 0; i < s.length(); i++){
        if(s.at(i) == ' ')
            count++;
    }
    return count;
}

/*Write a function that, given a string, returns true if the string is a
palindrome and false otherwise. The check must be case-insensitive, so
"Racecar" and "racecar" are both palindromes.*/

bool palindrom(const std::string& s){
    bool flag = true;

    int begin = 0; 
    int end = s.length() - 1;
    int a = 'a' - 'A';


    while(begin < end){
        char c1 = s.at(begin);
        char c2 = s.at(end);

        if(c1 >= 'A' && c1 <= 'Z'){
            c1 += a;
        }
        if(c2 >= 'A' && c2 <= 'Z'){
            c2 += a;
        }

        if(c1 != c2){
            flag = false;
        }

        begin++;
        end--;
    }
    return flag;
}

/*Scrivi una funzione che riceve una stringa e la trasforma tutta in maiuscolo modificandola in place.*/

void yeeeelll(std::string& s){
    int a = 'a' - 'A';
    
    for(int i = 0; i < s.length(); i++){
        if(s.at(i) >= 'a' && s.at(i) <= 'z'){
            s.at(i) -= a;   
        }
    }
}

//Trasforma ogni 'e' in 'E' e ogni 'E' in 'e'.
void swap_E(std::string& s) {
    int a = 'a' - 'A';

    for(int i = 0; i < s.length(); i++){
        if(s.at(i) == 'E')
            s.at(i) += a;
        else if(s.at(i) == 'e')
            s.at(i) -= a;
    }
}

/*Write a function that, given a string and an integer shift, returns a NEW
string where every letter has been shifted forward by that many positions
in the alphabet. Non-letter characters must be left unchanged.
The shift wraps around: shifting 'z' by 1 gives 'a'.
The case of each letter must be preserved.*/

std::string decifrata(std::string s, int shift){
    std::string res;

    for(int i = 0; i < s.length(); i++){
        if(isalpha(s.at(i))){
            char base;
            
            if(isupper(s.at(i)))
                base = 'A';
            else    
                base = 'a';

            //calcolo nuovo carattere
            char nuovo = base + (s.at(i) - base + shift) % 26;
            res += nuovo;
        }
        else
            res += s.at(i);
    }
    return res;
}

/*Scrivi una funzione che riceve una stringa e un carattere. 
La funzione deve restituire una nuova stringa dove ogni occorrenza di quel carattere è sostituita da un asterisco *.*/

std::string censore(std::string& s, char c){
    std::string s2;
    for(int i = 0; i < s.length(); i++){
        if(s.at(i) == c)
            s2.push_back('*');
        else
            s2.push_back(s.at(i));
    }
    return s2;
}

void bubble(std::vector<int>& v){
    for(int i = v.size() - 1; i > 0; i--){
        for(int j = 0; j < i; j++){
            if(v.at(j + 1) < v.at(j)){
                int tmp = v.at(j);
                v.at(j) = v.at(j + 1);
                v.at(j + 1) = tmp;
            }
        }
    }
}

//ES PARZIALI
/*Dato un vettore di interi ed un target trovare la coppia di elementi la cui somma è più vicina a target*/
int closest2sum(const std::vector<int>& v, int target){
    int best_sum = v.at(0) + v.at(1);
    int best_distance = abs(target - best_sum);

    for(int i = 0; i < v.size(); i++){
        for(int j = i + 1; j < v.size(); j++){
            int curr_sum = v.at(i) + v.at(j);
            int curr_dist = abs(curr_sum - target);

            if(curr_dist < best_distance){
                best_sum = curr_sum;
                best_distance = curr_dist;
            }
            else if(curr_dist == best_distance){
                if(curr_sum > best_sum)
                    best_sum = curr_sum;
            }
        }
    }
    return best_sum;
}

void collapse_nuns(std::string& s){
    if(s.empty())
        return;
    
    int j = 0;
    for(int i = 1; i < s.length(); i++){
        if(s.at(i) != s.at(j)){
            j+= 1;
            s.at(j) = s.at(i);
        }
    }
    s.resize(j + 1); //taglia i caratteri rimasti in coda
}

int main(){


    return 0;
}