#pragma once
#include "../src/Vehicle.h"
#include <iostream>
#include <string>
#include <vector>

using std::string; using std::vector; using std::cout; using std::endl;

// Nodo que utilizara como dato un vehiculo
class NodoV {
public:
    Vehicle dato;   
    NodoV* izq;
    NodoV* der;
    NodoV(Vehicle v) : dato(v), izq(nullptr), der(nullptr) {}
};

// Funcion que comparara cual placa va antes por orden alfabetico
inline bool compararPlaca(const Vehicle& a, const Vehicle& b) {
    return a.getPlates() < b.getPlates();
}

// Arbol binario basado en los vehiculos, el cual se ordena por las placas
class BinarySearchTree {
private:
    NodoV* raiz;

    NodoV* insertarRec(NodoV* n, Vehicle v) {
        if (!n) return new NodoV(v);
        if (compararPlaca(v, n->dato)) n->izq = insertarRec(n->izq, v);
        else if (compararPlaca(n->dato, v)) n->der = insertarRec(n->der, v);
        else n->dato = v; // misma placa -> se reemplaza (ej: cambio de color/anio)
        return n;
    }

 
    NodoV* buscarRec(NodoV* n, const string& placa, bool& encontrado) {
        if (!n) { encontrado = false; return nullptr; }
        if (placa == n->dato.getPlate()) { encontrado = true; return n; }
        if (placa < n->dato.getPlate()) return buscarRec(n->izq, placa, encontrado);
        return buscarRec(n->der, placa, encontrado);
    }

    NodoV* quitarMin(NodoV* n, Vehicle& min) {
        if (!n->izq) { min = n->dato; NodoV* d = n->der; delete n; return d; }
        n->izq = quitarMin(n->izq, min);
        return n;
    }

    NodoV* eliminarRec(NodoV* n, const string& placa, bool& ok, Vehicle& elim) {
        if (!n) return nullptr;
        if (placa < n->dato.getPlate()) n->izq = eliminarRec(n->izq, placa, ok, elim);
        else if (placa > n->dato.getPlate()) n->der = eliminarRec(n->der, placa, ok, elim);
        else {
            ok = true; elim = n->dato;
            if (!n->izq) { NodoV* t = n->der; delete n; return t; }
            if (!n->der) { NodoV* t = n->izq; delete n; return t; }
            Vehicle s; n->der = quitarMin(n->der, s); n->dato = s;
        }
        return n;
    }


    void mayorAnioRec(NodoV* n, Vehicle& mayor, bool& existe) {
        if (!n) return;
        mayorAnioRec(n->izq, mayor, existe);
        if (!existe || n->dato.getYear() > mayor.getYear()) { mayor = n->dato; existe = true; }
        mayorAnioRec(n->der, mayor, existe);
    }


    void enO(NodoV* n, int p, int maxP) {
        if (!n || p > maxP) return;
        enO(n->izq, p + 1, maxP);
        cout << "  " << n->dato.toString() << "\n";
        enO(n->der, p + 1, maxP);
    }
    void preO(NodoV* n, int p, int maxP) {
        if (!n || p > maxP) return;
        cout << "  " << n->dato.toString() << "\n";
        preO(n->izq, p + 1, maxP);
        preO(n->der, p + 1, maxP);
    }
    void postO(NodoV* n, int p, int maxP) {
        if (!n || p > maxP) return;
        postO(n->izq, p + 1, maxP);
        postO(n->der, p + 1, maxP);
        cout << "  " << n->dato.toString() << "\n";
    }


    template <typename Accion>
    void aplicarRec(NodoV* n, Accion accion) {
        if (!n) return;
        aplicarRec(n->izq, accion);
        accion(n->dato);
        aplicarRec(n->der, accion);
    }
    template <typename Accion>
    void aplicarNivelRec(NodoV* n, int nivel, Accion accion) {
        if (!n) return;
        accion(n->dato, nivel);
        aplicarNivelRec(n->izq, nivel + 1, accion);
        aplicarNivelRec(n->der, nivel + 1, accion);
    }

    void limpiarRec(NodoV* n) {
        if (!n) return;
        limpiarRec(n->izq);
        limpiarRec(n->der);
        delete n;
    }

    int contarRec(NodoV* n) {
        if (!n) return 0;
        return 1 + contarRec(n->izq) + contarRec(n->der);
    }

public:
    BinarySearchTree() : raiz(nullptr) {}
    ~BinarySearchTree() { limpiarRec(raiz); }


    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;

    void insertar(Vehicle v) { raiz = insertarRec(raiz, v); }

    Vehicle buscarPorPlaca(string placa, bool& encontrado) {
        NodoV* n = buscarRec(raiz, placa, encontrado);
        return n ? n->dato : Vehicle();
    }

    bool eliminarPorPlaca(string placa, Vehicle& eliminado) {
        bool ok = false;
        raiz = eliminarRec(raiz, placa, ok, eliminado);
        return ok;
    }

    Vehicle obtenerVehiculoMasNuevo() {
        Vehicle mayor; bool existe = false;
        mayorAnioRec(raiz, mayor, existe);
        return mayor;
    }

    void reportePorPlaca(int profundidadMax = 999) { enO(raiz, 1, profundidadMax); }
    void reportePreOrden(int profundidadMax = 999) { preO(raiz, 1, profundidadMax); }
    void reportePostOrden(int profundidadMax = 999) { postO(raiz, 1, profundidadMax); }

    template <typename Accion> void aplicar(Accion a) { aplicarRec(raiz, a); }
    template <typename Accion> void aplicarConNivel(Accion a) { aplicarNivelRec(raiz, 1, a); }

    int getTotalVehiculos() { return contarRec(raiz); }

    void limpiar() { limpiarRec(raiz); raiz = nullptr; }

 
    vector<Vehicle> exportarOrdenado() {
        vector<Vehicle> resultado;
        aplicar([&](Vehicle v) { resultado.push_back(v); });
        return resultado;
    }
};