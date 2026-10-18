/*
Meno a priezvisko: Artemii Gurin

POKYNY:
(1)  Implementujte funkcie tak, aby splnali popis pri ich deklaraciach.
(2)  Cela implementacia musi byt v tomto jednom subore.
(3)  Odovzdajte len tento zdrojovy subor (s vypracovanymi rieseniami).
(4)  Program musi byt kompilovatelny.
(5)  Globalne a staticke premenne su zakazane.
(6)  V ziadnom pripade nemente deklaracie funkcii, ktore mate za ulohu naprogramovat
     (nemente nazvy, navratove hodnoty, ani typ a pocet parametrov v zadanych funkciach).
     Nemente implementacie zadanych datovych typov, ani implementacie hotovych pomocnych funkcii
     (ak nie je v zadani ulohy uvedene inak).
(7)  V pripade potreby mozete kod doplnit o dalsie pomocne funkcie alebo datove typy.
(8)  Vase riesenie otestujte (vo funkcii 'main' a pomocou doplnenych pomocnych funkcii alebo datovych typov).
     Testovaci kod ale nebude hodnoteny.
(9)  Funkcia 'main' musi byt v zdrojovom kode posledna.
*/

#include <iostream>
#include <cstring>

using namespace std;

//-------------------------------------------------------------------------------------------------
// DATOVE TYPY
//-------------------------------------------------------------------------------------------------

// Uzol zretazeneho zoznamu
struct Node {
    int data; // hodnota uzla
    Node* next; // smernik na dalsi uzol zoznamu
};

// Zretazeny zoznam
struct List {
    Node* first; // smernik na prvy uzol zoznamu
};

//-------------------------------------------------------------------------------------------------
// 1. ULOHA (0.8 bodu)
//-------------------------------------------------------------------------------------------------
/*
    Funkcia usporiada pole 'data' od najvacsieho prvku po najmensi prvok.
    Pouzite algoritmus insertion sort.

    PARAMETRE:
        [in, out] data - pole, ktore funkcia usporiada
        [in] length    - pocet prvkov pola

    VSTUPNE PODMIENKY:
        'length' moze mat lubovolnu hodnotu
        'data' ukazuje na platne pole

    PRIKLADY:
        (1, 3, 2) -> (3, 2, 1)
        (1, 2, 2, 1) -> (2, 2, 1, 1)
        (5) -> (5)
        () -> ()
*/
void insertionSort(int *data, const size_t length) {
    for (int i = 0; i < length; i++) {
        int k = data[i];
        int j = i - 1;

        while (j >= 0 && data[j] < k) {
            data[j + 1] = data[j];
            j--;
        }
        data[j + 1] = k;
    }
}

//-------------------------------------------------------------------------------------------------
// 2. ULOHA (0.8 bodu)
//-------------------------------------------------------------------------------------------------
/*
    Funkcia usporiada textove retazce v poli 'data' od najvacsieho prvku po najmensi (lexikograficky).
    Preusporiadajte smerniky v poli.
    Pouzite algoritmus insertion sort.

    PARAMETRE:
        [in, out] data - pole, ktore funkcia usporiada.
                Pole obsahuje smerniky na textove retazce.
                Kazdy textovy retazec je ukonceny '\0'.
                Posledny smernik ma hodnotu 'nullptr'. Podla toho urcite pocet prvkov pola (pocet textovych retazcov).

    VSTUPNE PODMIENKY:
        'data' obsahuje minimalne jeden smernik.
        Posledny smernik ma hodnotu 'nullptr'.

    PRIKLADY:
        ("Juraj", "Peter", "Andrej", nullptr) -> ("Peter", "Juraj", "Andrej", nullptr)
        ("Juraj", "Anabela", "Peter", "Andrej", nullptr) -> ("Peter", "Juraj", "Andrej", "Anabela", nullptr)
        ("Andrej", "Juraj", "Andrej", nullptr) -> ("Juraj", "Andrej", "Andrej", nullptr)
        ("Andrej", nullptr) -> ("Andrej", nullptr)
        (nullptr) -> (nullptr)

    POZNAMKY:
        Pri testovani mozete jednoducho pole vytvorit nasledovnym sposobom:
        const char *mena[] = {"Juraj", "Peter", "Andrej", nullptr};

        Na porovnanie obsahu textovych retazcov vyuzite prislusnu funkciu zo standardnej kniznice.
*/
void insertionSort(const char *data[]) {
    for (int i = 0; data[i] != nullptr; i++) {
        const char *k = data[i];
        int j = i - 1;

        while (j >= 0 && strcmp(data[j], k) < 0) {
            data[j + 1] = data[j];
            j--;
        }
        data[j + 1] = k;
    }
}

//-------------------------------------------------------------------------------------------------
// 3. ULOHA (0.8 bodu)
//-------------------------------------------------------------------------------------------------
/*
    Funkcia usporiada zretazeny zoznam 'list' od najvacsieho prvku po najmensi.
    Preusporiadajte uzly v zozname (nekopirujte hodnoty v uzloch).
    Pouzite algoritmus insertion sort.

    PARAMETRE:
        [in, out] list - zretazeny zoznam, ktory funkcia usporiada

    VSTUPNE PODMIENKY:
        'list' obsahuje lubovolny pocet uzlov (moze byt prazdny)
        'list' nie je 'nullptr'

    PRIKLADY:
        vstup: 2->1->3,        vystup: 3->2->1
        vstup: 1->2->2->1,     vystup: 2->2->1->1
        vstup: prazdny zoznam, vystup: prazdny zoznam
*/
void insertionSort(List * list) {
    if (list->first == nullptr) {
        return;
    }

    Node* sorted = nullptr;
    Node* current = list->first;

    while (current != nullptr) {
        Node* next = current->next;

        if (sorted == nullptr || sorted->data <= current->data) {
            current->next = sorted;
            sorted = current;
        } else {
            Node* temp = sorted;
            while (temp->next != nullptr && temp->next->data > current->data) {
                temp = temp->next;
            }
            current->next = temp->next;
            temp->next = current;
        }


        current = next;
    }

    list->first = sorted;
}

//-------------------------------------------------------------------------------------------------
// 4. ULOHA (0.8 bodu)
//-------------------------------------------------------------------------------------------------
/*
    Funkcia vykona algoritmus merge (cast algoritmu merge sort), ktory ma linearnu vypoctovu zlozitost.
    Kombinuje dve susedne, usporiadane casti v poli 'input', do jednej usporiadanej casti v poli 'output'.
    Usporiadanie je od najvacsieho prvku po najmensi prvok!

    PARAMETRE:
        [out] output - vystupne pole, ktoreho cast output[low]...output[high-1] bude po vykonani funkcie usporiadana
        [in]  input  - vstupne pole, ktoreho casti input[low]...input[middle-1] a input[middle]...input[high-1]
                         musia byt pri volani funkcie usporiadane od najvacsieho prvku po najmensi
        [in]  low    - index 1. prvku lavej usporiadanej casti pola 'input'
        [in]  middle - index 1. prvku pravej usporiadanej casti pola 'input'
        [in]  high   - index za poslednym prvkom pravej usporiadanej casti pola 'input'

    VYSTUPNE PODMIENKY:
        Obsah 'input' je nezmeneny.
        output[low] ... output[high-1] obsahuje usporiadane prvky z input[low] ... input[high-1].
        Prvky s indexami mensimi ako 'low' sa nemenia (ani v jednom poli).
        Prvky s indexami vacsimi alebo rovnymi ako 'high' sa nemenia (ani v jednom poli).

    PRIKLAD:
        low: 4                                          low            middle           high
        middle: 8                                        |               |               |
        hight: 12                                        V               V               V
        input:                         (10, 10, 10, 10,  7,  5,  2,  0,  8,  4,  2,  1, 10, 10, 10, 10)
        output pred vykonanim funkcie: (20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20)
        output po vykonani funkcie:    (20, 20, 20, 20,  8,  7,  5,  4,  2,  2,  1,  0, 20, 20, 20, 20)
*/
void mergeNeighbours(int *output, const int *input, const size_t low, const size_t middle, const size_t high) {
    int i = low;
    int j = middle;
    int k = low;

    while (i < middle && j < high) {
        if (input[i] >= input[j]) {
            output[k] = input[i];
            i++;
        } else {
            output[k] = input[j];
            j++;
        }
        k++;
    }

    while (i < middle) {
        output[k] = input[i];
        i++;
        k++;
    }

    while (j < high) {
        output[k] = input[j];
        j++;
        k++;
    }
}

//-------------------------------------------------------------------------------------------------
// 5. ULOHA (0.8 bodu)
//-------------------------------------------------------------------------------------------------
/*
    Funkcia usporiada prvky v poli 'data' od najvacsieho prvku po najmensi.
    Pouzite algoritmus merge sort.
    Vytvorte jedno pomocne pole. Pre alokaciu a dealokaciu pomocneho pola pouzite new[] a delete[].

    PARAMETRE:
        [in, out] data - pole, ktore funkcia usporiada
        [in] length    - pocet prvkov pola

    VSTUPNE PODMIENKY:
        'data' ukazuje na platne pole

    PRIKLADY:
        (1, 3, 2) -> (3, 2, 1)
        (1, 2, 2, 1) -> (2, 2, 1, 1)
        (5) -> (5)
        () -> ()

    POZNAMKA:
        Ak pouzijete pristup top-down, tak
        - v tejto funkcii zabezpecte vytvorenie a kopirovanie dat do pomocneho pola,
        - vytvorte a zavolajte rekurzivnu funkciu, v ktorej implementujete hlavnu cast algoritmu merge sort.
*/

void helpfunk(int *data, int *temp, int low, int high) {
    if (high - low <= 1) {
        return;
    }

    int mid = (low + high) / 2;

    helpfunk(temp, data, low, mid);
    helpfunk(temp, data, mid, high);
    mergeNeighbours(data, temp, low, mid, high);
}
void mergeSort(int *data, const size_t length) {
    if (length <= 1) {
        return;
    }

    int* temp = new int[length];

    for (int i = 0; i < length; i++) {
        temp[i] = data[i];
    }

    helpfunk(data, temp, 0, length);

    delete[] temp;
}

//-------------------------------------------------------------------------------------------------
// TESTOVANIE
//-------------------------------------------------------------------------------------------------

// tu mozete doplnit pomocne funkcie a struktury

int main() {
    //uloha 1
    // int arr[] = {1, 2, 3, 4, 5, 6, 7, 8};
    // insertionSort(arr, 8);
    // for (int i = 0; i < 8; i++) {
    //     cout << arr[i] << " ";
    // }
    // cout << endl;

    //uloha 2
    // const char *mena[] = {"Juraj", "Anabela", "Peter", "Andrej", nullptr};
    // insertionSort(mena);
    // for (int i = 0; mena[i] != nullptr; i++) {
    //     cout << mena[i] << " ";
    // }
    // cout << endl;
    
    //uloha 3
    // vstup: 2->1->3,        vystup: 3->2->1
    // vstup: 1->2->2->1,     vystup: 2->2->1->1
    // vstup: prazdny zoznam, vystup: prazdny zoznam
    // List *list = new List();
    // Node *node1 = new Node{1, nullptr};
    // Node *node2 = new Node{2, node1};
    // Node *node3 = new Node{2, node2};
    // Node *node4 = new Node{1, node3};
    // Node *node5 = new Node{4, node4};
    // Node *node6 = new Node{3, node5};
    // Node *node7 = new Node{6, node6};
    // Node *node8 = new Node{7, node7};
    // list->first = node4;

    // insertionSort(list);
    // for (Node *current = list->first; current != nullptr; current = current->next) {
    //     cout << current->data << " ";
    // }
    // cout << endl; 
    
    //uloha 4
    // int input[] = {10, 10, 10, 10, 7, 5, 2, 0, 8, 4, 2, 1, 10, 10, 10, 10};
    // int output[] = {20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20};
    // mergeNeighbours(output, input, 4, 8, 12);
    // for (int i = 0; i < 16; i++) {
    //     cout << output[i] << " ";
    // }
    // cout << endl;    

    //uloha 5
    // int arr[] = {5, 2, 8, 1, 9, 3};
    // mergeSort(arr, 6);
    // for (int i = 0; i < 6; i++) {
    //     cout << arr[i] << " ";
    // }
    // cout << endl;

    return 0;
}
