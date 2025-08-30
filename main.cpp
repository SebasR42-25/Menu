// main.cpp — Interfaz principal (C++20)
#include <iostream>
#include <limits>
#include "menu.h"

using namespace std;

static void menuAdmin(Restaurante& R) {
    while (true) {
        cout << "\n--- ADMINISTRAR MENU ---\n"
             << "1) Ver menu\n"
             << "2) Añadir producto al menu\n"
             << "3) Modificar precio\n"
             << "4) Eliminar producto\n"
             << "0) Volver\n";
        cout << flush;                      // ✅ asegura que se vea el menú

        long long op;
        if (!(cin >> op)) return;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        switch (op) {
            case 0: return;
            case 1: R.listarMenu(); break;
            case 2: R.adminAgregarProducto(); break;
            case 3: R.adminModificarPrecio(); break;
            case 4: R.adminEliminarProducto(); break;
            default: cout << "Opcion invalida.\n"; break;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    // cin.tie(nullptr);                 // ⛔ quítalo
    cin.tie(&cout);                      // ✅ volvemos a atar cin con cout

    Restaurante R;

    string clienteClave;
    bool tieneCliente = false;

    while (true) {
        cout << "\n========== RESTAURANTE ==========\n";
        cout << "Cliente actual: " << (tieneCliente ? "(seleccionado)" : "(ninguno)") << "\n";
        cout << "1) Administrar MENU\n";
        cout << "2) Seleccionar/Crear CLIENTE\n";
        cout << "3) Ver MENU\n";
        cout << "4) Añadir producto al PEDIDO\n";
        cout << "5) Quitar producto del PEDIDO\n";
        cout << "6) Ver PEDIDO actual\n";
        cout << "7) Sugerir opciones\n";
        cout << "8) Facturar (cerrar pedido)\n";
        cout << "0) Salir\n";
        cout << flush;                    // ✅ asegura que se vea antes de pedir input

        long long op;
        if (!(cin >> op)) break;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (op) {
            case 0: cout << "Saliendo... ¡Hasta luego!\n"; return 0;
            case 1: menuAdmin(R); break;
            case 2: clienteClave = R.seleccionarCliente(); tieneCliente = true; break;
            case 3: R.listarMenu(); break;
            case 4: if (!tieneCliente) { cout << "Primero selecciona un cliente (opcion 2).\n"; break; }
                    R.agregarProductoAPedido(clienteClave); break;
            case 5: if (!tieneCliente) { cout << "Primero selecciona un cliente (opcion 2).\n"; break; }
                    R.quitarProductoDelPedido(clienteClave); break;
            case 6: if (!tieneCliente) { cout << "Primero selecciona un cliente (opcion 2).\n"; break; }
                    (void)R.mostrarPedido(clienteClave); break;
            case 7: if (!tieneCliente) { cout << "Primero selecciona un cliente (opcion 2).\n"; break; }
                    R.sugerirOpciones(clienteClave); break;
            case 8: if (!tieneCliente) { cout << "Primero selecciona un cliente (opcion 2).\n"; break; }
                    R.facturar(clienteClave); break;
            default: cout << "Opcion invalida.\n"; break;
        }
    }
}
