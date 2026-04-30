#ifndef OPTIMIZADOR_CONSULTAS_H
#define OPTIMIZADOR_CONSULTAS_H

#include "ArbolExpresion.h"

class OptimizadorConsultas {
public:
    static ArbolExpresion* anticipar_seleccion(const ArbolExpresion& plan);

    static ArbolExpresion* combinar_producto_con_seleccion(const ArbolExpresion& plan);
};

#endif