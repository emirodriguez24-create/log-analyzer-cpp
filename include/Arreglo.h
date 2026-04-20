#ifndef ARREGLO_H
#define ARREGLO_H

#include <string>
#include <fstream>
using namespace std;

typedef struct rep_arreglo *TArreglo;
typedef struct rep_Registro *TRegistro;

struct rep_Registro
{
    string ip;
    int intentos;
};

struct rep_arreglo
{
    TRegistro arreglo[100];
    int tope;
};

// funciones
void filtrar_logs(ifstream &in, ofstream &out);
TRegistro crear_Registro(string ip, int intentos);
TArreglo crear_arreglo();
void agregar_arreglo(TArreglo &arr, TRegistro registro);
int pertenece(TArreglo arr, string ip);
TArreglo aumentar_reg(TArreglo arr, int i);
void IP_sospechosa(TArreglo arr);
TArreglo eliminar_registro(TArreglo arr, int i);
TArreglo Peores_ip(TArreglo arr);
void imprimir_arr_ord(TArreglo arr);
void imprimir_formato(TArreglo arr, ofstream &out);
TArreglo procesar_logs(ifstream &file);

#endif