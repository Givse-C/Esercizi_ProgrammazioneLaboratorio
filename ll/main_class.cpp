#include "class.hpp"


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