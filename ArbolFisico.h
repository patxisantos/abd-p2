#ifndef ARBOL_FISICO_H
#define ARBOL_FISICO_H

#include "ArbolExpresion.h"

struct InfoCoste {
    int N_estimado;
    double L_bytes;
    int Bfr;
    int B_bloques;
    int coste_lectura;
    int coste_escritura;
    std::string algoritmo;

    InfoCoste();
};

struct NodoFisico : public Nodo {
    InfoCoste coste;

    explicit NodoFisico(TipoNodo t);
    explicit NodoFisico(const Nodo& nodo_logico);

    NodoFisico* padre_fisico() const;
    NodoFisico* izq_fisico() const;
    NodoFisico* der_fisico() const;
};

class ArbolFisico : public ArbolExpresion {
private:
    NodoFisico* copiar_como_fisico(const Nodo* nodo) const;
    void estimar_nodo(NodoFisico* nodo);

public:
    int coste_total;

    ArbolFisico();
    ~ArbolFisico() override;

    static ArbolFisico* desde_plan_logico(const ArbolExpresion& logico);

    void estimar_costes();
    int  calcular_coste_total() const;

    NodoFisico* raiz_fisica() const;
};

#endif