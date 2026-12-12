#include <iostream>
#include <string>
#include <vector>
#include <limits>

using namespace std;

class Computadora {
private:
    int codigo;
    string marca;
    int memoriaRAM;
    bool disponible;
    bool danada;

public:
    Computadora(int codigo, const string& marca, int memoriaRAM) {
        this->codigo = codigo;
        this->marca = marca;
        this->memoriaRAM = 1;
        setMemoriaRAM(memoriaRAM);
        disponible = true;
        danada = false;
    }

    int getCodigo() const { return codigo; }
    string getMarca() const { return marca; }
    int getMemoriaRAM() const { return memoriaRAM; }
    bool getDisponible() const { return disponible; }
    bool getDanada() const { return danada; }

    void setCodigo(int nuevoCodigo) { codigo = nuevoCodigo; }
    void setMarca(const string& nuevaMarca) { marca = nuevaMarca; }

    bool setMemoriaRAM(int nuevaRAM) {
        if (nuevaRAM <= 0) {
            cout << "Error: la memoria RAM debe ser mayor que cero." << endl;
            return false;
        }
        memoriaRAM = nuevaRAM;
        return true;
    }

    void setDisponible(bool valor) { disponible = valor; }
    void setDanada(bool valor) { danada = valor; }

    void asignar() {
        if (danada) {
            cout << "No se puede asignar: el equipo " << codigo << " esta danado." << endl;
        } else if (!disponible) {
            cout << "No se puede asignar: el equipo " << codigo << " ya esta ocupado." << endl;
        } else {
            disponible = false;
            cout << "Equipo " << codigo << " asignado correctamente." << endl;
        }
    }

    void liberar() {
        if (disponible) {
            cout << "No se puede liberar: el equipo " << codigo << " no esta ocupado." << endl;
        } else {
            disponible = true;
            cout << "Equipo " << codigo << " liberado correctamente." << endl;
        }
    }

    void reportarDano() {
        if (danada) {
            cout << "El equipo " << codigo << " ya estaba reportado como danado." << endl;
        } else {
            danada = true;
            cout << "Dano reportado en el equipo " << codigo << "." << endl;
            if (!disponible) {

                disponible = true;
                cout << "El equipo fue retirado de uso y queda libre para reparacion." << endl;
            }
        }
    }

    void reparar() {
        if (!danada) {
            cout << "No se puede reparar: el equipo " << codigo << " no esta danado." << endl;
        } else {
            danada = false;
            cout << "Equipo " << codigo << " reparado correctamente." << endl;
        }
    }

    void mostrarInformacion() const {
        cout << "Codigo: " << codigo
             << " | Marca: " << marca
             << " | RAM: " << memoriaRAM << " GB"
             << " | Estado: " << (danada ? "Danado" : (disponible ? "Disponible" : "Ocupado"))
             << endl;
    }
};

int leerEntero(const string& mensaje) {
    int valor;
    cout << mensaje;
    while (!(cin >> valor)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Entrada invalida. Intente de nuevo: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return valor;
}

int leerRAMValida() {
    int ram = leerEntero("Memoria RAM (GB): ");
    while (ram <= 0) {
        cout << "La RAM debe ser mayor que cero." << endl;
        ram = leerEntero("Memoria RAM (GB): ");
    }
    return ram;
}

bool codigoExiste(const vector<Computadora>& equipos, int codigo) {
    for (size_t i = 0; i < equipos.size(); i++) {
        if (equipos[i].getCodigo() == codigo) {
            return true;
        }
    }
    return false;
}

int buscarIndice(const vector<Computadora>& equipos, int codigo) {
    for (size_t i = 0; i < equipos.size(); i++) {
        if (equipos[i].getCodigo() == codigo) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void registrarEquipos(vector<Computadora>& equipos) {
    cout << "=== Registro de equipos (minimo 3) ===" << endl;
    int cantidad = leerEntero("Cuantos equipos desea registrar? ");
    while (cantidad < 3) {
        cout << "Debe registrar al menos 3 equipos." << endl;
        cantidad = leerEntero("Cuantos equipos desea registrar? ");
    }

    for (int i = 1; i <= cantidad; i++) {
        cout << "\nEquipo #" << i << endl;

        int codigo = leerEntero("Codigo: ");
        while (codigoExiste(equipos, codigo)) {
            cout << "Ese codigo ya esta registrado." << endl;
            codigo = leerEntero("Codigo: ");
        }

        string marca;
        cout << "Marca: ";
        getline(cin, marca);

        int ram = leerRAMValida();

        Computadora pc(codigo, marca, ram);
        equipos.push_back(pc);
    }
}

void mostrarMenu() {
    cout << "\n===== MENU - LABORATORIO DE INFORMATICA =====" << endl;
    cout << "1. Asignar equipo" << endl;
    cout << "2. Liberar equipo" << endl;
    cout << "3. Reportar dano" << endl;
    cout << "4. Reparar equipo" << endl;
    cout << "5. Mostrar informacion de un equipo" << endl;
    cout << "6. Mostrar todos los equipos" << endl;
    cout << "7. Salir" << endl;
}

int main() {
    vector<Computadora> equipos;
    registrarEquipos(equipos);

    int opcion;
    do {
        mostrarMenu();
        opcion = leerEntero("Seleccione una opcion: ");

        if (opcion >= 1 && opcion <= 5) {
            int codigo = leerEntero("Codigo del equipo: ");
            int indice = buscarIndice(equipos, codigo);

            if (indice == -1) {
                cout << "No existe un equipo con el codigo " << codigo << "." << endl;
            } else {
                switch (opcion) {
                    case 1: equipos[indice].asignar(); break;
                    case 2: equipos[indice].liberar(); break;
                    case 3: equipos[indice].reportarDano(); break;
                    case 4: equipos[indice].reparar(); break;
                    case 5: equipos[indice].mostrarInformacion(); break;
                }
            }
        } else if (opcion == 6) {
            cout << "\n--- Lista de equipos ---" << endl;
            for (size_t i = 0; i < equipos.size(); i++) {
                equipos[i].mostrarInformacion();
            }
        } else if (opcion == 7) {
            cout << "Saliendo del programa. Hasta luego." << endl;
        } else {
            cout << "Opcion invalida. Intente de nuevo." << endl;
        }
    } while (opcion != 7);

    return 0;
}
