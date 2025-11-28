#include "agendaeventos.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip> 

using namespace std;

AgendaEventos::AgendaEventos(int capacidadInicial)
    : mi_usados(0), mi_capacidad(capacidadInicial) {
    if (mi_capacidad < 1) mi_capacidad = 20;
    mi_eventos = new Evento[mi_capacidad];
}

AgendaEventos::~AgendaEventos() {
    delete[] mi_eventos;
}

void AgendaEventos::redimensionar(int nuevaCapacidad) {
    if (nuevaCapacidad <= mi_capacidad) return;
    
    Evento* nuevoArray = new Evento[nuevaCapacidad];
    for (int i = 0; i < mi_usados; ++i) {
        nuevoArray[i] = mi_eventos[i];
    }
    delete[] mi_eventos;
    mi_eventos = nuevoArray;
    mi_capacidad = nuevaCapacidad;
}

bool AgendaEventos::solapamiento(const Evento &e) const {
    for (int i = 0; i < mi_usados; i++) {
        if (mi_eventos[i].seSolapa(e))
            return true;
    }
    return false;
}

bool AgendaEventos::anadirEvento(const Evento &e) {
    if (!e.esValido() || solapamiento(e)) return false;
    
    if (mi_usados >= mi_capacidad) {
        redimensionar(mi_capacidad * 2);
    }
    
    mi_eventos[mi_usados++] = e;
    return true;
}

bool AgendaEventos::eliminarNombre(const string &nombre) {
    for (int i = 0; i < mi_usados; ++i) {
        if (mi_eventos[i].nombre() == nombre) {
            for (int j = i; j + 1 < mi_usados; ++j)
                mi_eventos[j] = mi_eventos[j + 1];
            --mi_usados;
            return true;
        }
    }
    return false;
}

int AgendaEventos::buscarNombre(const string &n) const {
    int contador = 0;
    for (int i = 0; i < mi_usados; ++i)
        if (mi_eventos[i].nombre().find(n) != string::npos)
            ++contador;
    return contador;
}

int AgendaEventos::buscarDia(int dia) const {
    int contador = 0;
    for (int i = 0; i < mi_usados; ++i)
        if (mi_eventos[i].dia() == dia)
            ++contador;
    return contador;
}

void AgendaEventos::mostrarTodos() const {
    if (mi_usados == 0) {
        cout << "Agenda vacía" << endl;
        return;
    }

    for (int i = 0; i < mi_usados; ++i)
        mi_eventos[i].mostrar();
}

bool compararEventos(const Evento &a, const Evento &b) {
    if (a.dia() != b.dia()) return a.dia() < b.dia();
    if (a.inicio() != b.inicio()) return a.inicio() < b.inicio();
    return a.fin() < b.fin();
}

void AgendaEventos::mostrarOrdenadosDia() const {
    if (mi_usados == 0) {
        cout << "Agenda vacía" << endl;
        return;
    }
    
    // Crear copia temporal para ordenar
    Evento* temp = new Evento[mi_usados];
    for (int i = 0; i < mi_usados; ++i) {
        temp[i] = mi_eventos[i];
    }
    
    // Ordenar
    for (int i = 0; i < mi_usados - 1; ++i) {
        for (int j = i + 1; j < mi_usados; ++j) {
            if (!compararEventos(temp[i], temp[j])) {
                Evento aux = temp[i];
                temp[i] = temp[j];
                temp[j] = aux;
            }
        }
    }
    
    // Mostrar ordenados
    for (int i = 0; i < mi_usados; ++i) {
        temp[i].mostrar();
    }
    
    delete[] temp;
}

void AgendaEventos::franjasLibres(int dia) const {
    cout << "Franjas libres para el día " << dia << ":" << endl;
    
    // Recoger eventos del día
    double eventosDia[100][2]; // [inicio, fin]
    int count = 0;
    
    for (int i = 0; i < mi_usados; ++i) {
        if (mi_eventos[i].dia() == dia) {
            eventosDia[count][0] = mi_eventos[i].inicio();
            eventosDia[count][1] = mi_eventos[i].fin();
            count++;
        }
    }
    
    if (count == 0) {
        cout << "Todo el día libre (0.00 - 24.00)" << endl;
        return;
    }
    
    // Ordenar eventos por hora de inicio
    for (int i = 0; i < count - 1; ++i) {
        for (int j = i + 1; j < count; ++j) {
            if (eventosDia[i][0] > eventosDia[j][0]) {
                swap(eventosDia[i][0], eventosDia[j][0]);
                swap(eventosDia[i][1], eventosDia[j][1]);
            }
        }
    }
    
    // Mostrar franjas libres
    double horaActual = 0.0;
    
    for (int i = 0; i < count; ++i) {
        if (horaActual < eventosDia[i][0]) {
            cout << "Libre: " << fixed << setprecision(2) << horaActual 
                 << " - " << eventosDia[i][0] << endl;
        }
        horaActual = max(horaActual, eventosDia[i][1]);
    }
    
    if (horaActual < 24.0) {
        cout << "Libre: " << fixed << setprecision(2) << horaActual 
             << " - 24.00" << endl;
    }
}

bool AgendaEventos::cargarFichero(const string &archivo) {
    ifstream f(archivo.c_str());
    if (!f) return false;

    string linea;
    while (getline(f, linea)) {
        string nombre, d, inicioStr, finStr;
        stringstream ss(linea);

        getline(ss, nombre, ',');
        getline(ss, d, ',');
        getline(ss, inicioStr, ',');
        getline(ss, finStr, ',');

        int dia = stoi(d);
        double inicio = stod(inicioStr);
        double fin = stod(finStr);

        Evento e(nombre, dia, inicio, fin);
        if (e.esValido()) {
            anadirEvento(e);
        }
    }

    return true;
}

int AgendaEventos::tamano() const {
    return mi_usados;
}