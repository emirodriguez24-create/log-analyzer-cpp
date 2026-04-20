#include "arreglo.h"
#include <iostream>

using namespace std;

TRegistro crear_Registro(string ip, int intentos)
{
    TRegistro registro = new rep_Registro;
    registro->ip = ip;
    registro->intentos = intentos;
    return registro;
}
TArreglo crear_arreglo()
{
    TArreglo arr = new rep_arreglo;
    for (int i = 0; i < 100; i++)
    {
        arr->arreglo[i] = NULL;
    }
    arr->tope = 0;
    return arr;
}
int cantidad_intentos(TRegistro registro)
{
    return registro->intentos;
}
void agregar_arreglo(TArreglo &arr, TRegistro registro)
{
    if (arr == NULL)
    {
        TArreglo arr = crear_arreglo();
    }
    arr->arreglo[arr->tope] = registro;
    arr->tope++;
}
int pertenece(TArreglo arr, string ip)
{
    if (arr == NULL)
        return -1;

    int i = 0;
    while (i < arr->tope && arr->arreglo[i]->ip != ip)
        i++;

    if (i < arr->tope)
        return i;
    else
        return -1;
}
TArreglo aumentar_reg(TArreglo arr, int i)
{
    arr->arreglo[i]->intentos++;
    return arr;
}
void IP_sospechosa(TArreglo arr)
{
    int i = 0;
    while (i < arr->tope)
    {
        if (arr->arreglo[i]->intentos >= 5)
        {
            cout << "⚠️ IP sospechosa :" << arr->arreglo[i]->ip << endl;
        }
        i++;
    }
}
TArreglo eliminar_registro(TArreglo arr, int i)
{
    arr->arreglo[i] = arr->arreglo[arr->tope - 1];
    arr->tope--;
    return arr;
}
TArreglo Peores_ip(TArreglo arr)
{
    TArreglo arr_ord = crear_arreglo();
    int valor = arr->tope;
    for (int j = 0; j < valor; j++)
    {
        int max_ind = 0;
        for (int i = 1; i < arr->tope; i++)
        {
            if (arr->arreglo[i]->intentos > arr->arreglo[max_ind]->intentos)
            {
                max_ind = i;
            }
        }
        agregar_arreglo(arr_ord, arr->arreglo[max_ind]);
        arr = eliminar_registro(arr, max_ind);
    }
    return arr_ord;
}
void imprimir_arr_ord(TArreglo arr)
{
    cout << "Peores IPS :" << endl;
    for (int i = 0; i < arr->tope; i++)
        cout << arr->arreglo[i]->ip << "->" << arr->arreglo[i]->intentos << endl;
}
// operacion que imprime en un archivo las ip con formato
// ips->intentos
void imprimir_formato(TArreglo arr, ofstream &out)
{
    for (int i = 0; i < arr->tope; i++)
    {
        out << arr->arreglo[i]->ip << "->" << arr->arreglo[i]->intentos << endl;
    }
}
void filtrar_logs(ifstream &in, ofstream &out)
{
    string line;
    while (getline(in, line))
    {
        if (line.find("Failed password") != string::npos)
        {
            out << line << endl;
        }
    }
}
TArreglo procesar_logs(ifstream &file)
{
    TArreglo arr = crear_arreglo();
    string line;
    while (getline(file, line))
    {
        size_t pos = line.find("from");
        if (pos == string::npos)
            continue;

        string ip = line.substr(pos + 5);
        ip = ip.substr(0, ip.find(" "));
        ip.erase(ip.find_last_not_of(" \n\r\t") + 1);

        int poss = pertenece(arr, ip);

        if (poss >= 0)
            arr = aumentar_reg(arr, poss);
        else
            agregar_arreglo(arr, crear_Registro(ip, 1));
    }
    return arr;
}