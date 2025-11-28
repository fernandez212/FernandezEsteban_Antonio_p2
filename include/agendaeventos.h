#ifndef AGENDAEVENTOS_H
#define AGENDAEVENTOS_H

#include "evento.h"
#include <string>
using namespace std;

/**
* @file agendaeventos.h
* @brief TDA AgendaEventos
*   Evento academico con nombre,dia,hora de inicio y fin
*
*  mi_eventos= array de eventos
*  mi_usados= numero de eventos
*  mi_capacidad= tamaño de array

    0<= mi_usados <= mi_capacidad
    mi_eventos distinto a 0
*/
class AgendaEventos {
public:
    /**
     * @brief Constructor por defecto  capacidad inicial 20
     */
    AgendaEventos(int capacidadInicial = 20);
    /**
     * @brief Destructor
     */
    ~AgendaEventos();

        /**
     * @brief Carga  un archivo de texto
     * @param archivo Ruta del archivo a cargar
     * @return true si se cargó correctamente, false en caso de error
     */
    bool cargarFichero(const string &archivo);

    /**
     * @brief Añade un nuevo evento a la agenda
     * @param e Evento a añadir
     * @return true si se añadió correctamente, false si hay solapamiento1
     */
    bool anadirEvento(const Evento &e);
    /**
     * @brief Elimina un evento por nombre
     * @param nombre Nombre del evento a eliminar
     * @return true si se eliminó, false si no se encontró
     */
    bool eliminarNombre(const string &nombre);

        /**
     * @brief Busca eventos que contengan una subcadena en el nombre
     * @param n Subcadena a buscar en los nombres
     */
    int buscarNombre(const string &n) const;

    /**
     * @brief Cuenta eventos de un día específico
     * @param dia Día a buscar (1-7)
     */
    int buscarDia(int dia) const;

    /**
     * @brief Muestra todos los eventos de la agenda
     */
    void mostrarTodos() const;

     /**
     * @brief Muestra eventos ordenados por día y hora de inicio
     */
    void mostrarOrdenadosDia() const;

     /**
     * @brief Muestra las franjas horarias libres de un día
     * @param dia Día a analizar (1-7)
     */
    void franjasLibres(int dia) const;

    /**
     * @brief Comprueba si un evento se solapa con alguno de la agenda
     * @param e Evento a comprobar

     */
    bool solapamiento(const Evento &e) const;

    /**
     * @brief Obtiene el número de eventos en la agenda
     */
    int tamano() const;

private:
    Evento* mi_eventos;
    int mi_usados;
    int mi_capacidad;
    
    void redimensionar(int nuevaCapacidad);
};

#endif