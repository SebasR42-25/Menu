// menu.h — Declaraciones del sistema de restaurante (C++20)
#ifndef RESTAURANTE_MENU_H
#define RESTAURANTE_MENU_H

#include <string>
#include <vector>
#include <unordered_map>

struct MenuItem {
    int id{};
    std::string nombre;
    std::string categoria;
    double precio{};
    long long vendidos = 0;
};

struct OrderItem {
    int idMenu{};
    std::string nombre;
    double precioUnit{};
    int cantidad{};
};

struct Order {
    std::string cliente;
    std::vector<OrderItem> items;
};

class Restaurante {
public:
    Restaurante();

    // administración del catálogo
    void listarMenu(const std::string& filtroCategoria = "") const;
    void adminAgregarProducto();
    void adminModificarPrecio();
    void adminEliminarProducto();

    // clientes / pedidos
    std::string seleccionarCliente();
    void agregarProductoAPedido(const std::string& claveCliente);
    void quitarProductoDelPedido(const std::string& claveCliente);
    double  mostrarPedido(const std::string& claveCliente);
    void sugerirOpciones(const std::string& claveCliente);
    void facturar(const std::string& claveCliente);

private:
    std::vector<MenuItem> menu_;
    std::unordered_map<std::string, Order> ordenes_;
    int nextId_ = 1;

    // utilidades
    MenuItem*       findItemById(int id);
    const MenuItem* findItemById(int id) const;
    void semillaDemo();
    static std::string normalizarClave(std::string s);
    static std::string money(double v);

    // helpers de entrada segura
    static long long readInt(const std::string& prompt, long long minv, long long maxv);
    static double    readDouble(const std::string& prompt, double minv, double maxv);
    static std::string readNonEmpty(const std::string& prompt, size_t maxlen = 80);
};

#endif // RESTAURANTE_MENU_H
