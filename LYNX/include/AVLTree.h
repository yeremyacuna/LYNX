#pragma once
#include <vector>

using std::vector;

/* Compare tiene criterio de desempate unico (id, dni...), porque este arbol trata
claves iguales como "actualizar el dato", no como "insertar aparte"*/
// compare lambda 
// avl tree structure 

template <typename T, typename Compare = bool(*)(const T&, const T&)>
class AVLTree {
private:

    struct NodoAVL {
        T dato;
        NodoAVL* izquierda;
        NodoAVL* derecha;
        int altura;


        NodoAVL(const T& valor) : dato(valor), izquierda(nullptr), derecha(nullptr), altura(1) {}
    };

    NodoAVL* raiz;
    Compare menorQue;   // menorQue(a, b) == true si 'a' va antes que 'b'

    // helpers de altura y tambien factor balance

    int alturaDe(NodoAVL* nodo) const {
        if (nodo == nullptr) {
            return 0;
        }
        else {
            return nodo->altura;
        }
    }

    int factorBalance(NodoAVL* nodo) const {
        if (nodo == nullptr)
            return 0;
        return alturaDe(nodo->izquierda) - alturaDe(nodo->derecha);
    }

    void actualizarAltura(NodoAVL* nodo) {
        int izq = alturaDe(nodo->izquierda);
        int der = alturaDe(nodo->derecha);

        if (izq > der) {
            nodo->altura = 1 + izq;
        }
        else {
            nodo->altura = 1 + der;
        }
    }

    // Rotacion simple a la derecha (caso Izquierda-Izquierda)
    NodoAVL* rotarDerecha(NodoAVL* y) {
        NodoAVL* x = y->izquierda;
        NodoAVL* sub = x->derecha;

        x->derecha = y;
        y->izquierda = sub;

        actualizarAltura(y);
        actualizarAltura(x);

        return x; // x nueva raiz de este subarbol
    }

    // Rotacion simple a la izquierda (caso Derecha-Derecha)
    NodoAVL* rotarIzquierda(NodoAVL* x) {
        NodoAVL* y = x->derecha;
        NodoAVL* sub = y->izquierda;

        y->izquierda = x;
        x->derecha = sub;

        actualizarAltura(x);
        actualizarAltura(y);

        return y; // y nueva raiz de este subarbol
    }

    // revisa el factor de balance del nodo y aplica la rotacion que corresponda
    NodoAVL* balancear(NodoAVL* nodo) {
        actualizarAltura(nodo);
        int balance = factorBalance(nodo);

        // Caso Izquierda-Izquierda
        if (balance > 1 && factorBalance(nodo->izquierda) >= 0)
            return rotarDerecha(nodo);

        // Caso Izquierda-Derecha (rotacion doble)
        if (balance > 1 && factorBalance(nodo->izquierda) < 0) {
            nodo->izquierda = rotarIzquierda(nodo->izquierda);
            return rotarDerecha(nodo);
        }

        // Caso Derecha-Derecha
        if (balance < -1 && factorBalance(nodo->derecha) <= 0)
            return rotarIzquierda(nodo);

        // Caso Derecha-Izquierda (rotacion doble)
        if (balance < -1 && factorBalance(nodo->derecha) > 0) {
            nodo->derecha = rotarDerecha(nodo->derecha);
            return rotarIzquierda(nodo);
        }

        return nodo; // ya estaba balanceado, no se toca
    }

    NodoAVL* insertarNodo(NodoAVL* nodo, const T& valor) {
        if (nodo == nullptr) {
            return new NodoAVL(valor);
        }

        if (menorQue(valor, nodo->dato))
            nodo->izquierda = insertarNodo(nodo->izquierda, valor);
        else if (menorQue(nodo->dato, valor))
            nodo->derecha = insertarNodo(nodo->derecha, valor);
        else {
            nodo->dato = valor; // misma clave -> actualiza el dato y no crece el arbol
            return nodo;
        }

        return balancear(nodo);
    }


    // -----FUNCION NUEVA PARA ADMIIIN---------
    // recorre podando ramas que quedan FUERA del rango [minimo, maximo]
    void enRangoHelper(NodoAVL* nodo, const T& minimo, const T& maximo, vector<T>& resultado) const {
        if (nodo == nullptr) return;

        // si nodo actual > minimo, puede haber datos validos a la izquierda
        if (menorQue(minimo, nodo->dato))
            enRangoHelper(nodo->izquierda, minimo, maximo, resultado);

        // el nodo actual cae dentro del rango [minimo, maximo]
        if (!menorQue(nodo->dato, minimo) && !menorQue(maximo, nodo->dato))
            resultado.push_back(nodo->dato);

        // si nodo actual < maximo, puede haber datos validos a la derecha
        if (menorQue(nodo->dato, maximo))
            enRangoHelper(nodo->derecha, minimo, maximo, resultado);
    }

    void liberar(NodoAVL* nodo) {
        if (nodo == nullptr) return;
        liberar(nodo->izquierda);
        liberar(nodo->derecha);
        delete nodo;
    }

public:

    AVLTree(Compare cmp = [](const T& a, const T& b) { return a < b; })
        : raiz(nullptr), menorQue(cmp) {
    }

    ~AVLTree() { liberar(raiz); }

    // inserta (o actualiza si la clave ya existe) y rebalancea si hace falta
    void insertar(T valor) {
        raiz = insertarNodo(raiz, valor);
    }

    // devuelve solo los elementos cuya clave cae entre minimo y maximo (ambos incluidos)
    vector<T> buscarEnRango(const T& minimo, const T& maximo) const {
        vector<T> resultado;
        enRangoHelper(raiz, minimo, maximo, resultado);
        return resultado;
    }
};