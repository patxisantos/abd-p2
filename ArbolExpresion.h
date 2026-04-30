#ifndef ARBOL_EXPRESION_H
#define ARBOL_EXPRESION_H

#include <string>
#include <vector>

enum class TipoNodo {
    HOJA,
    SELECCION,
    PROYECCION,
    REUNION,
    REUNION_NATURAL,
    PRODUCTO_CARTESIANO
};

struct Nodo {
    TipoNodo tipo;

    std::string nombre_tabla;

    std::string tabla_atributo;
    std::string atributo;
    std::string operador;
    std::string valor;
    bool es_equijoin;

    std::vector<std::string> atributos_proyeccion;

    std::string atributo_comun;
    std::string atributo_izq;
    std::string atributo_der;

    Nodo* padre;
    Nodo* izq;
    Nodo* der;

    explicit Nodo(TipoNodo t);
    virtual ~Nodo();
};

class ArbolExpresion {
private:
    ArbolExpresion(const ArbolExpresion&) = delete;
    ArbolExpresion& operator=(const ArbolExpresion&) = delete;

    Nodo* copiar_subArbol(const Nodo* nodo) const;
    void liberar_subArbol(Nodo* nodo);
    Nodo* buscar_sel_binario_rec(Nodo* nodo) const;
    Nodo* buscar_sel_equijoin_rec(Nodo* nodo) const;
    void obtener_esquema_rec(const Nodo* nodo, std::vector<std::string>& esq) const;
    Nodo* raiz;

    ArbolExpresion();
    virtual ~ArbolExpresion();

    ArbolExpresion* duplicar() const;

    void insertar_hijo_izq(Nodo* padre, Nodo* nuevo);
    void insertar_hijo_der(Nodo* padre, Nodo* nuevo);

    void bajar_unario_izq(Nodo* nodo_u, Nodo* nodo_bin);
    void bajar_unario_der(Nodo* nodo_u, Nodo* nodo_bin);

    void reemplazar_en_padre(Nodo* viejo, Nodo* nuevo);
    void eliminar_nodo(Nodo* nodo);

    Nodo* buscar_seleccion_sobre_binario_unico() const;
    Nodo* buscar_seleccion_equijoin_sobre_producto() const;

    std::vector<std::string> obtener_esquema(const Nodo* nodo) const;
    bool condicion_en_subArbol(const Nodo* nodo_sel, const Nodo* subArbol) const;

    bool es_vacio() const;
};

#endif