#pragma once
#include <iostream>
#include <utility>

class dl{
    private:
        struct node{
            int info;
            node* next;
            node* prev;
        };

        node* head;
        node* tail;
        
        //private helpers here
        void flip_rec_helper(node *pc);
        int sum_rec_helper(node*& pc);
        void duplicate_odd_helper(node* pc);
        void remove_up_to_sum_helper(node*& pc, int const sum);
    
    public:
        //costruttori
        dl();
        dl(const dl& other);
        dl(dl&& other);
        ~dl();

        //metodi inserimento
        void prepend(int e);
        void append(int e);
        void insert(int e);
        void insert_after(int e, int const num);

        //bastardi
        // Rimuove gli elementi partendo dalla TESTA finché la somma degli elementi rimossi resta
        // strettamente minore di sum. Si ferma al primo elemento che farebbe raggiungere o superare sum
        // (quell'elemento e tutti i successivi restano). Es: 10-20-30, sum=25 -> 20-30
        void remove_up_to_sum(int const sum);
        // Inserisce subito dopo ogni elemento dispari una sua copia. Es: 1-2-3 -> 1-1-2-3-3
        void duplicate_odd();
        // Conta quanti numeri pari ci sono tra i primi k elementi della lista.
        // Se la lista ha meno di k elementi li considera tutti. Es: 2-4-5-6, k=3 -> 2
        int primiKpari(int k);
        // Conta gli elementi che seguono l'ULTIMO 0 della lista, salva il risultato in count e lo ritorna.
        // Se la lista non contiene 0 conta tutti gli elementi. Es: 1-0-2-3 -> 2
        int countfrom0(int& count) const;
        // Scambia gli elementi a coppie (1° con 2°, 3° con 4°, ...). Se sono dispari l'ultimo resta al suo posto.
        // Es: 1-2-3-4-5 -> 2-1-4-3-5
        void swap_pairs();
        // Sposta gli ultimi k elementi in testa, mantenendone l'ordine.
        // Se k <= 0 o k >= lunghezza la lista resta invariata. Es: 10-20-30-40-50, k=2 -> 40-50-10-20-30
        void rotate(int k);
        
        void remove(int e);     //remove first occurence
        void remove_after(int e);
        void remove_last_occ(int e);
        void remove_all_occ(int e);
        
        void print() const;
        bool present(int e);
        void sort();
        void sort_pointers();
        int sum();
        bool equals(const dl& other);

        //operator
        dl& operator=(const dl& other);
        bool operator==(const dl& other) const; 
        bool operator!=(const dl& other) const;
        dl operator+(const dl& other);       
};