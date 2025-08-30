// menu.cpp — Implementación (C++20)
#include "menu.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <unordered_set>
#include <algorithm>
#include <limits>
#include <cctype>
#include <chrono>
#include <ctime>

using namespace std;

long long Restaurante::readInt(const string& prompt, long long minv, long long maxv) {
    while (true) {
        cout << prompt << flush;     // ✅ flush del prompt
        string s; if (!getline(cin, s)) exit(0);
        stringstream ss(s);
        long long v; char c;
        if (ss >> v && !(ss >> c) && v >= minv && v <= maxv) return v;
        cout << "Entrada invalida. Intenta de nuevo (" << minv << ".." << maxv << ").\n";
    }
}

double Restaurante::readDouble(const string& prompt, double minv, double maxv) {
    while (true) {
        cout << prompt << flush;     // ✅
        string s; if (!getline(cin, s)) exit(0);
        stringstream ss(s);
        double v; char c;
        if (ss >> v && !(ss >> c) && v >= minv && v <= maxv) return v;
        cout << "Entrada invalida. Intenta de nuevo ("
             << fixed << setprecision(2) << minv << ".." << maxv << ").\n";
    }
}

string Restaurante::readNonEmpty(const string& prompt, size_t maxlen) {
    while (true) {
        cout << prompt << flush;     // ✅
        string s; if (!getline(cin, s)) exit(0);
        auto l = s.find_first_not_of(" \t\r\n");
        auto r = s.find_last_not_of(" \t\r\n");
        if (l == string::npos) { cout << "No puede estar vacio.\n"; continue; }
        string t = s.substr(l, r - l + 1);
        if (t.size() > maxlen) { cout << "Muy largo (max " << maxlen << ").\n"; continue; }
        return t;
    }
}

string Restaurante::money(double v) {
    stringstream ss; ss << fixed << setprecision(2) << v;
    return "$" + ss.str();
}
string Restaurante::normalizarClave(string s) {
    for (auto& c : s) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return s;
}

// ===== Core =====
Restaurante::Restaurante() { semillaDemo(); }

void Restaurante::semillaDemo() {
    if (!menu_.empty()) return;
    struct Seed { const char* n; const char* c; double p; };
    const Seed base[] = {
        {"Limonada Natural","Bebidas",6500},
        {"Café Americano","Bebidas",4800},
        {"Papas Rusticas","Entradas",9500},
        {"Ensalada Cesar","Entradas",12000},
        {"Hamburguesa Casa","Platos",28000},
        {"Pasta Alfredo","Platos",26000},
        {"Tiramisu","Postres",11500},
        {"Brownie Helado","Postres",12500},
    };
    for (const auto& t : base) {
        MenuItem m;
        m.id = nextId_++;
        m.nombre = t.n;
        m.categoria = t.c;
        m.precio = t.p;
        menu_.push_back(m);
    }
}

MenuItem* Restaurante::findItemById(int id) {
    for (auto& it : menu_) if (it.id == id) return &it;
    return nullptr;
}
const MenuItem* Restaurante::findItemById(int id) const {
    for (const auto& it : menu_) if (it.id == id) return &it;
    return nullptr;
}

void Restaurante::listarMenu(const string& filtroCategoria) const {
    if (menu_.empty()) { cout << ">> El menu esta vacio.\n"; return; }
    cout << "\n=== MENU ACTUAL ===\n";
    cout << left << setw(5) << "ID" << setw(24) << "Producto" << setw(14) << "Categoria"
         << right << setw(10) << "Precio" << "   Vendidos\n";
    cout << string(60, '-') << "\n";
    for (const auto& it : menu_) {
        if (!filtroCategoria.empty() && it.categoria != filtroCategoria) continue;
        cout << left << setw(5) << it.id
             << setw(24) << it.nombre.substr(0,23)
             << setw(14) << it.categoria.substr(0,13)
             << right << setw(10) << money(it.precio)
             << "   " << it.vendidos << "\n";
    }
    cout << string(60, '-') << "\n\n";
}

// --- Administración
void Restaurante::adminAgregarProducto() {
    cout << "\n[AÑADIR PRODUCTO AL MENU]\n";
    const string nombre = readNonEmpty("Nombre: ");
    const string categoria = readNonEmpty("Categoria (Bebidas/Entradas/Platos/Postres/...): ");
    const double precio = readDouble("Precio (COP): ", 0.0, 1e9);

    MenuItem m;
    m.id = nextId_++;
    m.nombre = nombre;
    m.categoria = categoria;
    m.precio = precio;
    menu_.push_back(m);

    cout << ">> Agregado ID " << m.id << " (" << m.nombre << ") a " << money(precio) << ".\n";
}

void Restaurante::adminModificarPrecio() {
    if (menu_.empty()) { cout << "No hay productos.\n"; return; }
    listarMenu();
    const int id = static_cast<int>(readInt("ID a modificar: ", 1, numeric_limits<int>::max()));
    auto* it = findItemById(id);
    if (it == nullptr) { cout << "ID no encontrado.\n"; return; }
    cout << "Actual: " << it->nombre << " -> " << money(it->precio) << "\n";
    const double p = readDouble("Nuevo precio: ", 0.0, 1e9);
    it->precio = p;
    cout << ">> Precio actualizado a " << money(p) << ".\n";
}

void Restaurante::adminEliminarProducto() {
    if (menu_.empty()) { cout << "No hay productos.\n"; return; }
    listarMenu();
    const int id = static_cast<int>(readInt("ID a eliminar: ", 1, numeric_limits<int>::max()));
    const auto erased = std::erase_if(menu_, [=](const MenuItem& m){ return m.id == id; });
    if (erased == 0) { cout << "ID no encontrado.\n"; return; }
    cout << ">> Producto eliminado.\n";
}

// --- Clientes/Pedidos
std::string Restaurante::seleccionarCliente() {
    cout << "\n[SELECCIONAR/CREAR CLIENTE]\n";
    const string nombre = readNonEmpty("Nombre del cliente: ", 60);
    const string clave = normalizarClave(nombre);

    if (!ordenes_.contains(clave)) {
        Order o; o.cliente = nombre;
        ordenes_[clave] = std::move(o);
        cout << ">> Cliente creado y seleccionado: " << nombre << "\n";
    } else {
        cout << ">> Cliente seleccionado: " << nombre << " (pedido existente)\n";
    }
    return clave;
}

void Restaurante::agregarProductoAPedido(const string& claveCliente) {
    if (menu_.empty()) { cout << "No hay productos en el menu.\n"; return; }
    listarMenu();
    const int id = static_cast<int>(readInt("ID del producto a añadir: ", 1, numeric_limits<int>::max()));
    auto* mi = findItemById(id);
    if (mi == nullptr) { cout << "ID no encontrado.\n"; return; }
    const int cant = static_cast<int>(readInt("Cantidad: ", 1, 1000));

    Order& ord = ordenes_[claveCliente];
    bool merged = false;
    for (auto& oi : ord.items) {
        if (oi.idMenu == mi->id) { oi.cantidad += cant; merged = true; break; }
    }
    if (!merged) {
        ord.items.push_back(OrderItem{mi->id, mi->nombre, mi->precio, cant});
    }
    mi->vendidos += cant;
    cout << ">> Agregado al pedido: " << mi->nombre << " x" << cant << "\n";
}

void Restaurante::quitarProductoDelPedido(const string& claveCliente) {
    Order& ord = ordenes_[claveCliente];
    if (ord.items.empty()) { cout << "El pedido esta vacio.\n"; return; }
    cout << "\n[QUITAR PRODUCTO DEL PEDIDO]\n";
    cout << left << setw(5) << "Idx" << setw(26) << "Producto"
         << right << setw(8) << "Cant" << setw(12) << "Precio" << "\n";
    cout << string(54,'-') << "\n";
    for (size_t i = 0; i < ord.items.size(); ++i) {
        const auto& it = ord.items[i];
        cout << left << setw(5) << static_cast<int>(i)
             << setw(26) << it.nombre.substr(0,25)
             << right << setw(8) << it.cantidad
             << setw(12) << money(it.precioUnit) << "\n";
    }
    cout << string(54,'-') << "\n";
    const long long idx = readInt("Indice a quitar: ", 0, static_cast<long long>(ord.items.size() - 1));
    const int quitarCant = static_cast<int>(readInt("Cantidad a quitar (1..actual): ", 1, ord.items[static_cast<size_t>(idx)].cantidad));
    auto& ref = ord.items[static_cast<size_t>(idx)];
    ref.cantidad -= quitarCant;
    if (ref.cantidad == 0) {
        ord.items.erase(ord.items.begin() + static_cast<ptrdiff_t>(idx));
        cout << ">> Producto eliminado del pedido.\n";
    } else {
        cout << ">> Cantidad actualizada.\n";
    }
}

double Restaurante::mostrarPedido(const string& claveCliente) {
    Order& ord = ordenes_[claveCliente];
    if (ord.items.empty()) { cout << ">> Pedido vacio.\n"; return 0.0; }
    cout << "\n=== PEDIDO DE: " << ord.cliente << " ===\n";
    cout << left << setw(26) << "Producto" << right << setw(8) << "Cant"
         << setw(12) << "P.Unit" << setw(12) << "Importe" << "\n";
    cout << string(60,'-') << "\n";
    double subtotal = 0.0;
    for (const auto& it : ord.items) {
        const double imp = it.precioUnit * static_cast<double>(it.cantidad);
        subtotal += imp;
        cout << left << setw(26) << it.nombre.substr(0,25)
             << right << setw(8) << it.cantidad
             << setw(12) << money(it.precioUnit)
             << setw(12) << money(imp) << "\n";
    }
    cout << string(60,'-') << "\n";
    cout << left << setw(46) << "SUBTOTAL:" << right << setw(14) << money(subtotal) << "\n";
    return subtotal;
}

void Restaurante::sugerirOpciones(const string& claveCliente) {
    cout << "\n[SUGERENCIAS]\n";

    vector<string> categoriasPreferidas;
    if (ordenes_.contains(claveCliente)) {
        // categoría más pedida
        std::unordered_map<std::string,int> cntCat;
        for (const auto& it : ordenes_[claveCliente].items) {
            const MenuItem* mi = findItemById(it.idMenu);
            if (mi != nullptr) cntCat[mi->categoria] += it.cantidad;
        }
        int best = 0; string bestCat;
        for (const auto& kv : cntCat) if (kv.second > best) { best = kv.second; bestCat = kv.first; }
        if (!bestCat.empty()) categoriasPreferidas.push_back(bestCat);
    }

    std::unordered_set<int> enPedido;
    if (ordenes_.contains(claveCliente))
        for (const auto& it : ordenes_[claveCliente].items) enPedido.insert(it.idMenu);

    vector<MenuItem> candidatos;
    if (!categoriasPreferidas.empty()) {
        for (const auto& m : menu_)
            if (m.categoria == categoriasPreferidas.front() && !enPedido.contains(m.id))
                candidatos.push_back(m);
        if (candidatos.size() < 3) {
            vector<MenuItem> extra;
            for (const auto& m : menu_) if (!enPedido.contains(m.id)) extra.push_back(m);
            ranges::sort(extra, [](const MenuItem& a, const MenuItem& b){ return a.vendidos > b.vendidos; });
            for (const auto& e : extra) if (candidatos.size() < 3) candidatos.push_back(e);
        }
    } else {
        for (const auto& m : menu_) if (!enPedido.contains(m.id)) candidatos.push_back(m);
        ranges::sort(candidatos, [](const MenuItem& a, const MenuItem& b){ return a.vendidos > b.vendidos; });
    }

    if (candidatos.empty()) { cout << "No hay sugerencias.\n"; return; }

    cout << "Te puede interesar:\n";
    const size_t k = min<size_t>(3, candidatos.size());
    for (size_t i = 0; i < k; ++i) {
        const auto& c = candidatos[i];
        cout << " - [" << c.id << "] " << c.nombre << " (" << c.categoria << ") "
             << money(c.precio) << (c.vendidos > 0 ? "  [popular]" : "") << "\n";
    }
    cout << "Para agregar alguno, usa 'Añadir producto al PEDIDO'.\n";
}

void Restaurante::facturar(const string& claveCliente) {
    Order& ord = ordenes_[claveCliente];
    if (ord.items.empty()) { cout << "No hay items para facturar.\n"; return; }

    const double subtotal = mostrarPedido(claveCliente);
    constexpr double IVA = 0.19;
    const double impuesto = subtotal * IVA;
    const double total = subtotal + impuesto;

    const auto now = chrono::system_clock::now();
    const time_t tt = chrono::system_clock::to_time_t(now);
    tm local{};
#if defined(_WIN32)
    localtime_s(&local, &tt);
#else
    local = *localtime(&tt);
#endif
    char fecha[64];
    strftime(fecha, sizeof(fecha), "%Y-%m-%d %H:%M:%S", &local);

    cout << left << setw(46) << ("IVA (19%):") << right << setw(14) << money(impuesto) << "\n";
    cout << left << setw(46) << ("TOTAL:")     << right << setw(14) << money(total)    << "\n";
    cout << "\n=== FACTURA SIMPLE ===\n";
    cout << "Cliente: " << ord.cliente << "\n";
    cout << "Fecha:   " << fecha << "\n";
    cout << "Items:   " << ord.items.size() << "\n";
    cout << "Subtotal: " << money(subtotal) << " | IVA: " << money(impuesto)
         << " | Total: " << money(total) << "\n";
    cout << "Gracias por su compra!\n\n";

    ord.items.clear(); // cerrar pedido
}
