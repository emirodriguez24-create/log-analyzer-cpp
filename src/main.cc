#include <iostream>
#include <fstream>
#include "arreglo.h"

using namespace std;

int main()
{ // 🔹 Paso 1: filtrar logs
    ifstream raw("Datos/logs.log");
    ofstream filtrado("Salidas/filtrado.log");

    filtrar_logs(raw, filtrado);

    raw.close();
    filtrado.close();

    // 🔹 Paso 2: procesar filtrado
    ifstream file("Salidas/filtrado.log");
    ofstream out("Salidas/Ips.log");
    TArreglo arr = procesar_logs(file);
    imprimir_formato(arr, out);
    IP_sospechosa(arr);

    TArreglo arr_ord = Peores_ip(arr);
    imprimir_arr_ord(arr_ord);

    return 0;
}