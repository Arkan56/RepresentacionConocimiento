#include <iostream>
#include <vector>
#include <fstream>
#include <queue>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

struct EsUn {
    string hijo;
    string padre;
};

struct Instancia {
    string hijo;
    string padre;
};

struct Atributo {
    string tipo;
    string relacion;
    string valor;
};

string limpiar(string s);
string trim(const string& s);
vector<string> dividir(const string& s, char delimitador = ',');
void leerArchivo(const string& nombreArchivo,
                 vector<EsUn>& v_esun,
                 vector<Instancia>& v_instancia,
                 vector<Atributo>& v_atributo);
void atributoXdeY(vector<Instancia> instancias, vector<Atributo> atributos, vector<EsUn> v_es_un,string atributo, string claseInstancia);
void instancias_atributos(vector<Instancia> instancias, vector<Atributo> atributos, vector<EsUn> v_es_un, string atributo, string valor);

int main() {
    vector<EsUn> esun;
    vector<Instancia> instancia;
    vector<Atributo> atributo;

    int opcion;
    string entrada;

    do {
        cout << "\n--- Menu ---" << endl;
        cout << "1. Leer archivo" << endl;
        cout << "2. Consultar atributo X de instancia Y" << endl;
        cout << "3. Buscar instancias con atributo X y valor Y" << endl;
        cout << "4. Salir" << endl;
        cout << "Ingrese una opcion: ";
        getline(cin, entrada);

        try {
            opcion = stoi(entrada); 
        } catch (const invalid_argument& ia) {
            opcion = 0; 
        }
        
        switch (opcion) {
            case 1: {
                string nombreArchivo;
                cout << "Ingrese el nombre del archivo: ";
                getline(cin, nombreArchivo);
                leerArchivo(nombreArchivo, esun, instancia, atributo);
                cout << "Archivo '" << nombreArchivo << "' leido exitosamente." << endl;
                break;
            }
            case 2: {
                string atributo_nombre, instancia_nombre;
                cout << "Ingrese el nombre del atributo: ";
                getline(cin, atributo_nombre);
                cout << "Ingrese el nombre de la instancia: ";
                getline(cin, instancia_nombre);
                atributoXdeY(instancia, atributo, esun, atributo_nombre, instancia_nombre);
                break;
            }
            case 3: {
                string relacion, valor;
                cout << "Ingrese el nombre de la relacion (atributo): ";
                getline(cin, relacion);
                cout << "Ingrese el valor: ";
                getline(cin, valor);
                instancias_atributos(instancia, atributo, esun, relacion, valor);
                break;
            }
            case 4:
                cout << "Saliendo del programa. ¡Hasta luego! 👋" << endl;
                break;
            default:
                cout << "Opcion invalida. Por favor, intente de nuevo." << endl;
                break;
        }

    } while (opcion != 4);

    return 0;
}


// 🔹 Limpia paréntesis
string limpiar(string s) {
    s.erase(remove(s.begin(), s.end(), '('), s.end());
    s.erase(remove(s.begin(), s.end(), ')'), s.end());
    return s;
}

// 🔹 Elimina espacios al inicio y fin
string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    size_t end = s.find_last_not_of(" \t\r\n");
    if (start == string::npos) return ""; 
    return s.substr(start, end - start + 1);
}

// 🔹 Divide y limpia cada parte
vector<string> dividir(const string& s, char delimitador) {
    vector<string> resultado;
    stringstream ss(s);
    string item;
    while (getline(ss, item, delimitador)) {
        resultado.push_back(trim(item)); // 👈 aplica trim aquí
    }
    return resultado;
}

// 🔹 Leer archivo
void leerArchivo(const string& nombreArchivo,
                 vector<EsUn>& v_esun,
                 vector<Instancia>& v_instancia,
                 vector<Atributo>& v_atributo) {
    
    ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        cerr << "No se pudo abrir el archivo: " << nombreArchivo << endl;
        return;
    }

    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;

        if (linea.find("es_un") == 0) {
            string contenido = limpiar(linea.substr(5));
            auto partes = dividir(contenido);
            if (partes.size() == 2) {
                v_esun.push_back({partes[0], partes[1]});
            }
        } else if (linea.find("instancia") == 0) {
            string contenido = limpiar(linea.substr(9));
            auto partes = dividir(contenido);
            if (partes.size() == 2) {
                v_instancia.push_back({partes[0], partes[1]});
            }
        } else if (linea.find("atributo") == 0) {
            string contenido = limpiar(linea.substr(9));
            auto partes = dividir(contenido);
            if (partes.size() == 3) {
                v_atributo.push_back({partes[0], partes[1], partes[2]});
            }
        }
    }

    archivo.close();
}

void atributoXdeY(vector<Instancia> instancias, vector<Atributo> atributos, vector<EsUn> v_es_un,string atributo, string claseInstancia) {
    string clasePadre;
    bool existenAtr = false;

    for (Atributo at : atributos) {
        if (at.tipo == claseInstancia && at.relacion == atributo) {
            existenAtr = true;
            cout << at.valor << endl;
        }
    }

    for (Instancia ins : instancias) {
        if (ins.hijo == claseInstancia) {
            clasePadre = ins.padre;
            for (Atributo at : atributos) {
                if (at.tipo == clasePadre && at.relacion == atributo) {
                    cout << at.valor << endl;
                    existenAtr = true;
                }
            }
        }
    }

    for (EsUn eu : v_es_un) {
        if (eu.hijo == claseInstancia) {
            clasePadre = eu.padre;
            for (Atributo at : atributos) {
                if (at.tipo == clasePadre && at.relacion == atributo) {
                    cout << at.valor << endl;
                    existenAtr = true;
                }
            }
        }
    }

    if (!existenAtr) {
        cout << "No tiene atributos con esa relacion" << endl;
    }
}

void instancias_atributos(vector<Instancia> instancias, vector<Atributo> atributos, vector<EsUn> v_es_un, string relacion, string valor){
    vector<string> resultado;

    for(Atributo atributo : atributos){
        if(atributo.relacion == relacion && atributo.valor == valor){
            cout << "Encontrado atributo: " << atributo.tipo << " con relacion " << relacion << " y valor " << valor << endl;
            resultado.push_back(atributo.tipo);
            queue<string> padres;
            padres.push(atributo.tipo);
            while (!padres.empty()) {
                string padre = padres.front();
                padres.pop();
                for(EsUn esun : v_es_un){
                    if(esun.padre == padre){
                        padres.push(esun.hijo);
                        resultado.push_back(esun.hijo);
                    }
                }
                for(Instancia instancia : instancias){
                    if(instancia.padre == padre){
                        padres.push(instancia.hijo);
                        resultado.push_back(instancia.hijo);
                    }
                }
            }
        }
    }

    cout << "\nInstancias con atributo " << relacion << " y valor " << valor << ":" << endl;
    for(string res : resultado){
        cout << res << endl;
    }
}
