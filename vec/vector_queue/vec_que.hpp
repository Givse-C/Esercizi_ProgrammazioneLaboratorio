#include <vector>
#include <iostream>

class queue {
  public:
    // --- I Classici ---
    queue();
    queue(const queue& q);
    queue& operator=(const queue& q); // Buona pratica anche se il vector lo fa da sé
    ~queue();

    void enqueue(int n);
    void dequeue();
    int& head();
    const int& head() const;

    bool is_empty() const;
    int size() const;                 // Ritorna il numero di elementi
    void clear();                     // Svuota completamente la coda

    // --- I Metodi "Tosti" ---
    
    // Inverte l'ordine degli elementi nella coda
    void reverse();    
    void sort();
    void sort_v(); //sort che prima discende e poi ascende creano una V               

    // Fonde questa coda con un'altra "a cerniera" (un elemento di this, uno di other, ecc.)
    // Alla fine dell'operazione, "other" deve rimanere vuota.
    void merge_alternate(queue& other); 
    void merge_sort(queue& other);

    // Rimuove tutte le occorrenze di un valore specifico.
    // L'insidia: non puoi lasciare "buchi" nel vector!
    void remove_all_occ(int val);         

    // Controlla se la sequenza di numeri è palindroma.
    // Non deve alterare la coda originale alla fine dell'esecuzione.
    bool is_palindrome() const;       

    //controlla e conta quanti apici ci sono (1,5,2) = apice
    int count_apex() const;

    

  private:
    std::vector<int> v;
};