#include <iostream>
#include <sstream>
#include <string>
#include <iomanip>
#include <limits>
#include <unistd.h>
using namespace std;

// true si los datos vienen del teclado; false si vienen de un archivo
// (./memoria < prueba1.txt). Con archivo se imprime lo que se lee.
bool entradaEsTeclado = true;

// ------------------------------------------------------------
// Listas base
// ------------------------------------------------------------

// Nodo de lista simple
class IntSLLNode {
public:
    int info;
    IntSLLNode* next;

    IntSLLNode(int val) {
        info = val;
        next = NULL;
    }
};

// Lista simple: guarda la cadena de referencia y los frames
class IntSLList {
public:
    IntSLLNode* head;
    IntSLLNode* tail;

    IntSLList() {
        head = NULL;
        tail = NULL;
    }

    ~IntSLList() {
        clear();
    }

    void addToTail(int val) {
        IntSLLNode* n = new IntSLLNode(val);

        if (head == NULL) {
            head = n;
            tail = n;
        } else {
            tail->next = n;
            tail = n;
        }
    }

    // Devuelve el valor en la posicion pos (empieza en 0)
    int get(int pos) {
        IntSLLNode* cur = head;

        for (int i = 0; i < pos; i++) {
            cur = cur->next;
        }

        return cur->info;
    }

    // Cambia el valor en la posicion pos
    void set(int pos, int val) {
        IntSLLNode* cur = head;

        for (int i = 0; i < pos; i++) {
            cur = cur->next;
        }

        cur->info = val;
    }

    // Devuelve la posicion de val o -1 si no esta
    int find(int val) {
        IntSLLNode* cur = head;
        int pos = 0;

        while (cur != NULL) {
            if (cur->info == val) {
                return pos;
            }

            cur = cur->next;
            pos++;
        }

        return -1;
    }

    int size() {
        int count = 0;
        IntSLLNode* cur = head;

        while (cur != NULL) {
            count++;
            cur = cur->next;
        }

        return count;
    }

    // Crea una copia de la lista (para guardar como estaban los frames)
    IntSLList* copy() {
        IntSLList* nl = new IntSLList();
        IntSLLNode* cur = head;

        while (cur != NULL) {
            nl->addToTail(cur->info);
            cur = cur->next;
        }

        return nl;
    }

    void clear() {
        while (head != NULL) {
            IntSLLNode* tmp = head;
            head = head->next;
            delete tmp;
        }
        tail = NULL;
    }
};

// Nodo de lista doble
class IntDLLNode {
public:
    int info;
    IntDLLNode* next;
    IntDLLNode* prev;

    IntDLLNode(int val) {
        info = val;
        next = NULL;
        prev = NULL;
    }
};

// Lista doble: en LRU guarda las paginas de la menos usada (head)
// a la mas usada recientemente (tail)
class IntDLList {
public:
    IntDLLNode* head;
    IntDLLNode* tail;

    IntDLList() {
        head = NULL;
        tail = NULL;
    }

    ~IntDLList() {
        clear();
    }

    bool isEmpty() {
        return head == NULL;
    }

    void addToDLLTail(int val) {
        IntDLLNode* n = new IntDLLNode(val);

        if (tail == NULL) {
            head = n;
            tail = n;
        } else {
            n->prev = tail;
            tail->next = n;
            tail = n;
        }
    }

    int deleteFromDLLHead() {
        int val = head->info;
        IntDLLNode* tmp = head;

        if (head == tail) {
            head = NULL;
            tail = NULL;
        } else {
            head = head->next;
            head->prev = NULL;
        }

        delete tmp;
        return val;
    }

    // Borra el nodo que tiene val
    void deleteNode(int val) {
        IntDLLNode* cur = head;

        while (cur != NULL && cur->info != val) {
            cur = cur->next;
        }

        if (cur == NULL) {
            return;
        }

        if (cur->prev != NULL) {
            cur->prev->next = cur->next;
        } else {
            head = cur->next;
        }

        if (cur->next != NULL) {
            cur->next->prev = cur->prev;
        } else {
            tail = cur->prev;
        }

        delete cur;
    }

    // Mueve val al final: ahora es la pagina usada mas reciente
    void moveToTail(int val) {
        deleteNode(val);
        addToDLLTail(val);
    }

    void clear() {
        while (!isEmpty()) {
            deleteFromDLLHead();
        }
    }
};

// Lista circular doble: guarda las paginas en el orden en que
// entraron a memoria. Solo guarda tail; el primero es tail->next.
class circDLList {
public:
    IntDLLNode* tail;

    circDLList() {
        tail = NULL;
    }

    ~circDLList() {
        clear();
    }

    bool isEmpty() {
        return tail == NULL;
    }

    // El primero en entrar
    IntDLLNode* getHead() {
        if (tail == NULL) {
            return NULL;
        }
        return tail->next;
    }

    void addToTail(int val) {
        IntDLLNode* n = new IntDLLNode(val);

        if (tail == NULL) {
            n->next = n;
            n->prev = n;
        } else {
            n->next = tail->next;
            n->prev = tail;
            tail->next->prev = n;
            tail->next = n;
        }

        tail = n;
    }

    // Saca al primero que entro (la victima en FIFO)
    int deleteFromHead() {
        IntDLLNode* first = tail->next;
        int val = first->info;

        if (first == tail) {
            tail = NULL;
        } else {
            tail->next = first->next;
            first->next->prev = tail;
        }

        delete first;
        return val;
    }

    // Borra el nodo que tiene val
    void deleteNode(int val) {
        if (tail == NULL) {
            return;
        }

        IntDLLNode* cur = tail->next;

        do {
            if (cur->info == val) {
                if (cur->next == cur) {
                    tail = NULL;
                } else {
                    cur->prev->next = cur->next;
                    cur->next->prev = cur->prev;
                    if (cur == tail) {
                        tail = cur->prev;
                    }
                }
                delete cur;
                return;
            }
            cur = cur->next;
        } while (cur != tail->next);
    }

    void clear() {
        while (!isEmpty()) {
            deleteFromHead();
        }
    }
};

// ------------------------------------------------------------
// Resultados de la simulacion
// ------------------------------------------------------------

// Guarda cada paso de la simulacion
class Step {
public:
    int ref;
    bool fault;
    IntSLList* frames;
    Step* next;

    Step(int pg, bool err, IntSLList* fr) {
        ref = pg;
        fault = err;
        frames = fr->copy();
        next = NULL;
    }

    ~Step() {
        delete frames;
    }
};

// Lista de pasos (una columna de la tabla por paso)
class StepList {
public:
    Step* head;
    Step* tail;

    StepList() {
        head = NULL;
        tail = NULL;
    }

    ~StepList() {
        while (head != NULL) {
            Step* tmp = head;
            head = head->next;
            delete tmp;
        }
    }

    void add(int pg, bool err, IntSLList* fr) {
        Step* n = new Step(pg, err, fr);

        if (head == NULL) {
            head = n;
            tail = n;
        } else {
            tail->next = n;
            tail = n;
        }
    }
};

// ------------------------------------------------------------
// Funciones de la simulacion
// ------------------------------------------------------------

// Cuantos pasos faltan para que se vuelva a usar una pagina
int nextUse(IntSLLNode* cur, int pg) {
    int dist = 1;

    while (cur != NULL) {
        if (cur->info == pg) {
            return dist;
        }

        cur = cur->next;
        dist++;
    }

    // No se vuelve a usar
    return 999999;
}

// Imprime la tabla de un algoritmo
void printTable(string alg, StepList* res, int nf, int faults) {

    const int W = 4;

    cout << "\nALGORITMO " << alg << endl;

    cout << left << setw(18) << "Referencias" << right;

    Step* cur = res->head;

    while (cur != NULL) {
        cout << setw(W) << cur->ref;
        cur = cur->next;
    }

    cout << endl;

    for (int i = 0; i < nf; i++) {

        cout << left << setw(18) << ("Frame " + to_string(i + 1)) << right;

        cur = res->head;

        while (cur != NULL) {
            int pg = cur->frames->get(i);

            // Frame vacio
            if (pg == -1) {
                cout << setw(W) << " ";
            } else {
                cout << setw(W) << pg;
            }

            cur = cur->next;
        }

        cout << endl;
    }

    cout << left << setw(18) << "Fallos de pagina" << right;

    cur = res->head;

    while (cur != NULL) {
        if (cur->fault) {
            cout << setw(W) << "X";
        } else {
            cout << setw(W) << "-";
        }

        cur = cur->next;
    }

    cout << "\nTotal de fallos de pagina: " << faults << endl;
}

// Simula FIFO (1), LRU (2) y Optimo (3)
void simulate(IntSLList* refs, int nf, int alg) {

    IntSLList fr;        // contenido de cada frame (-1 = vacio)
    circDLList orden;    // orden en que entraron las paginas
    IntDLList recientes; // LRU: de la menos usada a la mas usada

    // Crea los frames vacios
    for (int i = 0; i < nf; i++) {
        fr.addToTail(-1);
    }

    StepList res;

    int faults = 0;

    IntSLLNode* cur = refs->head;

    while (cur != NULL) {

        int pg = cur->info;

        int pos = fr.find(pg);
        bool err = false;

        if (pos != -1) {

            // Ya esta la pagina: en LRU pasa a ser la mas reciente
            if (alg == 2) {
                recientes.moveToTail(pg);
            }

        } else {

            // Fallo de pagina
            err = true;
            faults++;

            // Busca un frame vacio
            int target = fr.find(-1);

            // Si no hay frame vacio, escoge la pagina victima
            if (target == -1) {

                int victima;

                // FIFO: la primera que entro
                if (alg == 1) {
                    victima = orden.deleteFromHead();
                }

                // LRU: la que lleva mas tiempo sin usarse
                else if (alg == 2) {
                    victima = recientes.deleteFromDLLHead();
                }

                // Optimo: la que se va a usar mas tarde (o nunca).
                // Se recorre en orden de llegada, asi en un empate
                // gana la que entro primero.
                else {
                    IntSLLNode* fut = cur->next;
                    IntDLLNode* nodo = orden.getHead();
                    int far = -1;
                    victima = nodo->info;

                    do {
                        int dist = nextUse(fut, nodo->info);

                        if (dist > far) {
                            far = dist;
                            victima = nodo->info;
                        }

                        nodo = nodo->next;
                    } while (nodo != orden.getHead());

                    orden.deleteNode(victima);
                }

                target = fr.find(victima);
            }

            // Guarda la pagina nueva en el frame
            fr.set(target, pg);

            if (alg == 2) {
                recientes.addToDLLTail(pg);
            } else {
                orden.addToTail(pg);
            }
        }

        // Guarda el paso para la tabla
        res.add(pg, err, &fr);

        cur = cur->next;
    }

    if (alg == 1) {
        printTable("FIFO", &res, nf, faults);
    } else if (alg == 2) {
        printTable("LRU", &res, nf, faults);
    } else {
        printTable("OPTIMO", &res, nf, faults);
    }
}

// ------------------------------------------------------------
// Entrada de datos
// ------------------------------------------------------------

// Lee un numero entre min y max; repite si es invalido
int leerNumero(string msg, int min, int max) {
    int val;

    while (true) {
        cout << msg;

        bool leido = (bool)(cin >> val);

        if (leido && !entradaEsTeclado) {
            cout << val << endl;
        }

        if (leido && val >= min && val <= max) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }

        if (cin.eof()) {
            cout << "\nPrograma terminado.\n";
            exit(0);
        }

        cout << "Valor invalido. Debe ser un numero entre "
             << min << " y " << max << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Lee la cadena de referencia en una misma linea
void leerCadena(IntSLList* refs) {
    string line;

    while (true) {
        refs->clear();

        cout << "\nIngrese la cadena de referencia (5 a 25 paginas, separadas por espacios):\n";

        if (!getline(cin, line)) {
            cout << "\nPrograma terminado.\n";
            exit(0);
        }

        if (!entradaEsTeclado) {
            cout << line << endl;
        }

        stringstream input(line);
        string tok;
        bool ok = true;

        // Cada pagina debe ser un numero entero de 0 en adelante
        while (input >> tok) {
            stringstream num(tok);
            int pg;
            char extra;

            if (!(num >> pg) || (num >> extra) || pg < 0) {
                ok = false;
                break;
            }

            refs->addToTail(pg);
        }

        if (!ok) {
            cout << "Error: las paginas deben ser numeros enteros de 0 en adelante.\n";
        } else if (refs->size() < 5 || refs->size() > 25) {
            cout << "Error: la cadena debe tener entre 5 y 25 paginas (tiene "
                 << refs->size() << ").\n";
        } else {
            return;
        }
    }
}

// Muestra los datos actuales
void mostrarDatos(IntSLList* refs, int nf) {
    cout << "Cadena: ";

    IntSLLNode* cur = refs->head;

    while (cur != NULL) {
        cout << cur->info << " ";
        cur = cur->next;
    }

    cout << " | Frames: " << nf << endl;
}

int main() {

    IntSLList refs;
    int nf;

    entradaEsTeclado = isatty(STDIN_FILENO);

    cout << "Simulador de memoria virtual\n";
    cout << "Algoritmos de reemplazo de paginas: FIFO, LRU y Optimo\n";

    leerCadena(&refs);
    nf = leerNumero("Ingrese el numero de frames (1 al 7): ", 1, 7);

    int op;

    do {

        cout << "\n";
        mostrarDatos(&refs, nf);
        cout << "MENU\n";
        cout << "1. Ingresar nueva cadena y frames\n";
        cout << "2. Ejecutar FIFO\n";
        cout << "3. Ejecutar LRU\n";
        cout << "4. Ejecutar OPTIMO\n";
        cout << "5. Ejecutar TODOS\n";
        cout << "6. Salir\n";

        op = leerNumero("Seleccione una opcion: ", 1, 6);

        switch (op) {

            case 1:
                leerCadena(&refs);
                nf = leerNumero("Ingrese el numero de frames (1 al 7): ", 1, 7);
                break;

            case 2:
                simulate(&refs, nf, 1);
                break;

            case 3:
                simulate(&refs, nf, 2);
                break;

            case 4:
                simulate(&refs, nf, 3);
                break;

            case 5:
                simulate(&refs, nf, 1);
                simulate(&refs, nf, 2);
                simulate(&refs, nf, 3);
                break;

            case 6:
                cout << "\nPrograma terminado.\n";
                break;
        }

    } while (op != 6);

    return 0;
}
