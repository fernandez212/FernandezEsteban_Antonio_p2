#ifndef EVENTO_H
#define EVENTO_H

#include <string>
using namespace std;

/**
* @file evento.h
* @brief TDA Evento
*   Evento academico con nombre,dia,hora de inicio y fin
*
*   dia [1,7]
*   inicio >=0.0 fin <=24.0
*   inicio<fin
*/
class Evento {
public:
    /**
     * @brief Constructor por defecto
     */
    Evento(); 
        /**
     * @brief Constructor con parámetros
     * @param nombre Nombre del evento
     * @param dia Día de la semana (1-7)
     * @param horaInicio Hora de inicio
     * @param horaFin Hora de fin
     */
    Evento(const string &nombre, int dia, double inicio, double fin);

    string nombre() const;
    int dia() const;
    double inicio() const;
    double fin() const;

    bool setNombre(const string &n);
    bool setDia(int d);
    bool setInicio(double h);
    bool setFin(double h);

    /**
    * @brief Comprueba si es valido
    */

    bool esValido() const;
    
    /**
    * @brief Comprueba si se solapan dos eventos
    */

    bool seSolapa(const Evento &otro) const;
    
    /**
    * @brief Muestar un evento 
    */

    void mostrar() const;

private:
    string mi_nombre;
    int mi_dia;
    double mi_inicio;
    double mi_fin;
};

#endif