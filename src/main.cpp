#include <iostream>
#include "agendaeventos.h"
#include "evento.h"

using namespace std;

void pausa() {
    cout << "Pulse ENTER para continuar...";
    cin.ignore(10000, '\n'); 
}

void menuInteractivo() {
    AgendaEventos agenda(10);
    bool salir = false;
    while (!salir) {
        cout << "\n--- Menú Agenda ---\n"
                  << "1) Cargar desde fichero (datos/agenda.txt)\n"
                  << "2) Mostrar todos\n"
                  << "3) Mostrar ordenados\n"
                  << "4) Añadir evento\n"
                  << "5) Eliminar por nombre\n"
                  << "6) Buscar por nombre (subcadena)\n"
                  << "7) Buscar por día\n"
                  << "8) Mostrar franjas libres (día)\n"
                  << "0) Salir\n"
                  << "Elige opción: ";
        int op;
        if (!(cin >> op)) {
            cin.clear();
            cin.ignore(10000, '\n');  
            continue;
        }
        cin.ignore(10000, '\n');  
        if (op == 1) {
            if (agenda.cargarFichero("datos/agenda.txt"))
                cout << "Fichero cargado OK\n";
            else
                cout << "Error al cargar fichero\n";
            pausa();
        } else if (op == 2) {
            agenda.mostrarTodos();
            pausa();
        } else if (op == 3) {
            agenda.mostrarOrdenadosDia();
            pausa();
        } else if (op == 4) {
            string nombre;
            int dia;
            double inicio, fin;
            cout << "Nombre: "; getline(cin, nombre);
            cout << "Día (1..7): "; cin >> dia;
            cout << "Inicio (decimal): "; cin >> inicio;
            cout << "Fin (decimal): "; cin >> fin;
            cin.ignore(10000, '\n');  
            Evento e(nombre, dia, inicio, fin);
            if (!e.esValido()) {
                cout << "Evento inválido según invariante.\n";
            } else if (!agenda.anadirEvento(e)) {
                cout << "No añadido: solapamiento o error.\n";
            } else {
                cout << "Evento añadido.\n";
            }
            pausa();
        } else if (op == 5) {
            string nombre;
            cout << "Nombre exacto a eliminar: "; getline(cin, nombre);
            if (agenda.eliminarNombre(nombre)) cout << "Eliminado.\n";
            else cout << "No encontrado.\n";
            pausa();
        } else if (op == 6) {
            string n;
            cout << "Subcadena: "; getline(cin, n);
            int c = agenda.buscarNombre(n);
            cout << "Encontrados: " << c << "\n";
            pausa();
        } else if (op == 7) {
            int dia;
            cout << "Día (1..7): "; cin >> dia;
            cin.ignore(10000, '\n');  
            int c = agenda.buscarDia(dia);
            cout << "Eventos en día " << dia << ": " << c << "\n";
            pausa();
        } else if (op == 8) {
            int dia;
            cout << "Día (1..7): "; cin >> dia;
            cin.ignore(10000, '\n');  
            agenda.franjasLibres(dia);
            pausa();
        } else if (op == 0) {
            salir = true;
        } else {
            cout << "Opción no válida\n";
        }
    }
}

int main() {
    cout << "Práctica 2\n";
    menuInteractivo();
    cout << "Fin.\n";
    return 0;
}