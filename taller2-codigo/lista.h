#ifndef __LISTA_H__
#define __LISTA_H__

#include <iostream>
using namespace std;

template <typename T>
class Lista {
    public:
    Lista();
    ~Lista();

    int longitud();
    T cursor();

    void agregarAtras(const T& elemento); // paso x referencia

    // Pre: 0 <= posicion < longitud()
    T iesimo(const int posicion);

    void borrarUltimo();
    void borrarIesimo(int pos);

    void avanzar(); // mueve el cursor al siguiente si existe

    void retroceder(); // cambia el elemento al que apunta el cursor a su anterior

    private:
        struct nodo {
            nodo(T un_elemento) : elemento(un_elemento), siguiente(nullptr) {}
            T elemento;
            nodo* siguiente;
            nodo* anterior; //para la parte 5
        };

        nodo* _primero;
        int _longitud;
        nodo* _cursor;
};

template <typename T>
Lista<T>::Lista() : _primero(nullptr), _longitud(0), _cursor(nullptr) {}

template <typename T>
int Lista<T>::longitud() {
    return _longitud;
}

template <typename T>
T Lista<T>::cursor() {
    return _cursor -> elemento; // elemento apuntado por el cursor
}

template <typename T>
void Lista<T>::agregarAtras(const T& elemento) {
    nodo * nuevo = new nodo(elemento);

    if (_primero == nullptr) {
          _primero = nuevo;
          _cursor = _primero; // parte 4
    } else {
        // avanzo hasta que `actual` sea el último nodo
        nodo* actual = _primero;
        while (actual->siguiente != nullptr) {
            actual = actual->siguiente;
        }

        actual->siguiente = nuevo; // conecta de izq a der
        nuevo ->anterior = actual; // conecta de der a izq (parte 5)
    }
    _longitud++;
}

template <typename T>
T Lista<T>::iesimo(int posicion) {
    // avanzo hasta que `actual` sea el iésimo nodo
    nodo* actual = _primero;
    int i = 0;
    while (i < posicion){
        actual = actual->siguiente;
        i++;
    }

    return actual->elemento;
}

/*PARTE 3
template <typename T>
void Lista<T>::borrarIesimo(int pos) {

    //borrar primero
    if (pos == 0) {
        nodo* curr = _primero;
        _primero = _primero->siguiente;
        delete curr;
        _longitud--;
        return;
    }

    // caso general
    nodo* anterior = nullptr;
    nodo* actual = _primero;

    for (int i = 0; i < pos; i++) {
        anterior = actual;
        actual = actual->siguiente;
    }

    anterior->siguiente = actual->siguiente;
    delete actual;
    _longitud--;
}

template <typename T>
void Lista<T>:: borrarUltimo(){
    if (_longitud > 0){
        borrarIesimo(_longitud - 1);
    }
}
*/



template <typename T>
void Lista<T>::borrarIesimo(int pos) {
    // ---- Caso: borrar el primero (pos == 0)
    if (pos == 0) {
        nodo* curr = _primero;
        nodo* sig  = curr->siguiente;

        // mover cursor según regla
        if (_cursor == curr) {
            if (sig != nullptr){
            _cursor = sig;     // hay siguiente
            }else{                
            _cursor = nullptr; // era el único
            }
        }

        _primero = sig;
        if (sig) sig->anterior = nullptr;          // cortar enlace atrás
        delete curr;
        _longitud--;
        return;
    }

    //caso general 
    nodo* anterior = _primero;
    for (int i = 0; i < pos - 1; ++i) {
        anterior = anterior->siguiente;
    }

    nodo* actual = anterior->siguiente;            // nodo para borrar
    nodo* sig    = actual->siguiente;

    // mover cursor si estaba en el borrado
    if (_cursor == actual) {
        if (sig != nullptr) _cursor = sig;         // hay siguiente
        else                _cursor = anterior;    // no hay siguiente -> al anterior
    }

    // reconectar y liberar
    anterior->siguiente = sig;
    if (sig) sig->anterior = anterior;             // mantener doble enlace
    delete actual;
    _longitud--;
}


template <typename T>
void Lista<T>:: borrarUltimo(){
    if (_longitud > 0){
        borrarIesimo(_longitud - 1);
    }
}

template <typename T>
void Lista<T>::avanzar() {
    // Solo avanza si existe un siguiente
    if (_cursor != nullptr && _cursor->siguiente != nullptr) {
        _cursor = _cursor->siguiente;
    }
}

template <typename T>
void Lista<T>:: retroceder(){
    if(_cursor == _primero){
        return;
    }
    if(_cursor -> anterior != nullptr && _cursor != nullptr){
        _cursor = _cursor -> anterior;
    }
    return;
}



template <typename T>
Lista<T>::~Lista() {
    nodo * actual = _primero;
    while (actual != nullptr) {
        nodo* sig = actual->siguiente;
        delete actual;
        actual = sig;
    }
    _primero = nullptr;
}

#endif
