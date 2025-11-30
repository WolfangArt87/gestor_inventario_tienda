#include <iostream>
#include <string>
#include <iomanip> // Para dar formato de tabla (setw)

using namespace std;

// REQUISITO: Uso de estructuras para productos
struct Producto {
    int id;
    string nombre;
    double precio;
    int cantidad;
};

// Prototipos de funciones
void mostrarInventario(Producto productos[], int total);
void ordenarPorPrecio(Producto productos[], int total);   // Método Burbuja
void ordenarPorCantidad(Producto productos[], int total); // Método Selección
Producto* buscarPorID(Producto productos[], int total, int idBusqueda);
Producto* buscarPorNombre(Producto productos[], int total, string nombreBusqueda);
void modificarStock(Producto* prod);

int main() {
    // REQUISITO: Registro de al menos 10 productos (Arreglo pre-cargado)
    const int MAX_PROD = 10;
    Producto inventario[MAX_PROD] = {
        {101, "Laptop Gamer", 15000.00, 5},
        {102, "Mouse USB", 250.50, 50},
        {103, "Teclado Mecanico", 1200.00, 15},
        {104, "Monitor 24in", 3500.00, 8},
        {105, "Cable HDMI", 150.00, 100},
        {106, "Disco SSD 1TB", 1800.00, 20},
        {107, "Memoria RAM 8GB", 900.00, 30},
        {108, "Impresora", 4200.00, 3},
        {109, "Webcam HD", 600.00, 12},
        {110, "Silla Ergonomica", 2500.00, 7}
    };

    int opcion;
    do {
        cout << "\n=== SISTEMA DE GESTION DE INVENTARIO ===" << endl;
        cout << "1. Mostrar todo el inventario" << endl;
        cout << "2. Buscar producto (por ID o Nombre)" << endl;
        cout << "3. Ordenar por Precio (Menor a Mayor)" << endl;
        cout << "4. Ordenar por Cantidad (Menor a Mayor)" << endl;
        cout << "5. Modificar Stock de un producto" << endl;
        cout << "6. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        // Limpieza de buffer por si quedan saltos de linea
        if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); continue; }

        switch (opcion) {
        case 1:
            mostrarInventario(inventario, MAX_PROD);
            break;
        case 2: {
            int tipoBusqueda;
            cout << "  1. Por ID\n  2. Por Nombre\n  Opcion: ";
            cin >> tipoBusqueda;

            // REQUISITO: Manejo de excepciones en búsquedas
            try {
                Producto* encontrado = nullptr; // Puntero para recibir el resultado

                if (tipoBusqueda == 1) {
                    int id;
                    cout << "Ingrese ID: ";
                    cin >> id;
                    encontrado = buscarPorID(inventario, MAX_PROD, id);
                }
                else if (tipoBusqueda == 2) {
                    string nombre;
                    cout << "Ingrese Nombre (una palabra o inicio): ";
                    cin >> nombre; // Simplificado para una palabra
                    encontrado = buscarPorNombre(inventario, MAX_PROD, nombre);
                }

                // Si llegamos aqui, se encontró (si no, hubiera lanzado excepción)
                cout << "\n>>> PRODUCTO ENCONTRADO <<<" << endl;
                cout << "Nombre: " << encontrado->nombre << " | Stock: " << encontrado->cantidad << endl;

            }
            catch (const char* error) {
                cerr << "\nError de Busqueda: " << error << endl;
            }
            break;
        }
        case 3:
            ordenarPorPrecio(inventario, MAX_PROD);
            cout << "Inventario ordenado por precio correctamente." << endl;
            mostrarInventario(inventario, MAX_PROD);
            break;
        case 4:
            ordenarPorCantidad(inventario, MAX_PROD);
            cout << "Inventario ordenado por cantidad correctamente." << endl;
            mostrarInventario(inventario, MAX_PROD);
            break;
        case 5: {
            int id;
            cout << "Ingrese el ID del producto a modificar: ";
            cin >> id;
            try {
                // Reutilizamos la búsqueda para obtener el puntero
                Producto* prodParaModificar = buscarPorID(inventario, MAX_PROD, id);
                // REQUISITO: Uso de punteros para modificar inventario
                modificarStock(prodParaModificar);
            }
            catch (const char* error) {
                cerr << "No se puede modificar: " << error << endl;
            }
            break;
        }
        case 6:
            cout << "Saliendo..." << endl;
            break;
        default:
            cout << "Opcion invalida." << endl;
        }

    } while (opcion != 6);

    return 0;
}

// IMPLEMENTACIÓN DE FUNCIONES

void mostrarInventario(Producto productos[], int total) {
    cout << "\n" << left << setw(5) << "ID"
        << setw(20) << "NOMBRE"
        << setw(10) << "PRECIO"
        << setw(10) << "CANTIDAD" << endl;
    cout << "---------------------------------------------" << endl;
    for (int i = 0; i < total; i++) {
        cout << left << setw(5) << productos[i].id
            << setw(20) << productos[i].nombre
            << "$" << setw(9) << productos[i].precio
            << setw(10) << productos[i].cantidad << endl;
    }
}

// REQUISITO: Ordenamiento (Método de Burbuja)
void ordenarPorPrecio(Producto productos[], int total) {
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - i - 1; j++) {
            if (productos[j].precio > productos[j + 1].precio) {
                // Intercambio de estructuras completas
                Producto aux = productos[j];
                productos[j] = productos[j + 1];
                productos[j + 1] = aux;
            }
        }
    }
}

// REQUISITO: Ordenamiento (Método de Selección)
void ordenarPorCantidad(Producto productos[], int total) {
    for (int i = 0; i < total - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < total; j++) {
            if (productos[j].cantidad < productos[minIndex].cantidad) {
                minIndex = j;
            }
        }
        // Intercambio
        if (minIndex != i) {
            Producto aux = productos[i];
            productos[i] = productos[minIndex];
            productos[minIndex] = aux;
        }
    }
}

Producto* buscarPorID(Producto productos[], int total, int idBusqueda) {
    for (int i = 0; i < total; i++) {
        if (productos[i].id == idBusqueda) {
            return &productos[i]; // Retorna la dirección de memoria
        }
    }
    throw "ID no encontrado en el sistema."; // Excepción
}

Producto* buscarPorNombre(Producto productos[], int total, string nombreBusqueda) {
    for (int i = 0; i < total; i++) {
        // Búsqueda simple (case sensitive)
        if (productos[i].nombre == nombreBusqueda) {
            return &productos[i];
        }
    }
    throw "Nombre de producto no encontrado."; // Excepción
}

// Recibe un puntero, por lo que modifica el original
void modificarStock(Producto* prod) {
    int nuevaCantidad;
    cout << "El stock actual de " << prod->nombre << " es: " << prod->cantidad << endl;
    cout << "Ingrese la nueva cantidad: ";
    cin >> nuevaCantidad;

    if (nuevaCantidad < 0) {
        cout << "Error: La cantidad no puede ser negativa." << endl;
    }
    else {
        prod->cantidad = nuevaCantidad; // Modificación directa en memoria
        cout << "Stock actualizado correctamente." << endl;
    }
}