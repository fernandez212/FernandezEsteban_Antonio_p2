#include "evento.h"
#include <iomanip>
#include <iostream>

using namespace std;


Evento::Evento() {
    mi_nombre = "";
    mi_dia = 1;
    mi_inicio = 0.0;
    mi_fin = 0.0;
}

Evento::Evento(const string &nombre, int dia, double inicio, double fin) {
    mi_nombre = nombre;
    mi_dia = dia;
    mi_inicio = inicio;
    mi_fin = fin;
}

string Evento::nombre() const {
    return mi_nombre;
}

int Evento::dia() const {
    return mi_dia;
}

double Evento::inicio() const {
    return mi_inicio;
}

double Evento::fin() const {
    return mi_fin;
}

bool Evento::setNombre(const string &n) {
    mi_nombre = n;
    return true;
}

bool Evento::setDia(int d) {
    if (d < 1 || d > 7) return false;
    mi_dia = d;
    return true;
}

bool Evento::setInicio(double h) {
    if (h < 0 || h > 24 || h >= mi_fin) return false;
    mi_inicio = h;
    return true;
}

bool Evento::setFin(double h) {
    if (h <= 0 || h > 24 || h <= mi_inicio) return false;
    mi_fin = h;
    return true;
}

bool Evento::esValido() const {
    return (mi_dia >= 1 && mi_dia <= 7) &&
           (mi_inicio >= 0 && mi_inicio < 24) &&
           (mi_fin > 0 && mi_fin <= 24) &&
           (mi_inicio < mi_fin);
}

bool Evento::seSolapa(const Evento &otro) const {
    if (mi_dia != otro.mi_dia) return false;
    return (mi_inicio < otro.mi_fin) && (otro.mi_inicio < mi_fin);
}

void Evento::mostrar() const {
    cout << mi_nombre << " - dia " << mi_dia << " " 
         << fixed << setprecision(2) << mi_inicio << " - " << mi_fin << endl;
}