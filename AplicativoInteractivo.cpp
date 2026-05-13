#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

// Estructura donde se almacenan todos los datos relacionados a cada estudiante
struct Estudiante {

    string nombre; // Guarda el nombre del estudiante
    string fecha; // Guarda la fecha ingresada por el usuario

    double notas[5]; // Arreglo para almacenar las 5 notas

    double promedio; // Variable para calcular el promedio final
    double mayor; // Guarda la nota mas alta
    double menor; // Guarda la nota mas baja

    int aprobados; // Contador de notas aprobadas
    int reprobados; // Contador de notas reprobadas
};

int main() {

    // Arreglo principal donde se almacenan los 40 estudiantes registrados
    Estudiante estudiantes[40];

    // Variable que controla cuantos estudiantes se han registrado
    int totalEstudiantes = 0;

    int opcion;

    double num1, num2, resultado;

    // Ciclo principal del programa.
    // El menu seguira apareciendo hasta que el usuario elija salir
    do {

        cout << "\n========== MENU ==========\n";
        cout << "1. Operaciones basicas\n";
        cout << "2. Registro de notas\n";
        cout << "3. Guardar resultados\n";
        cout << "4. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        // Este switch permite ejecutar una accion dependiendo
        // de la opcion elegida en el menu
        switch (opcion) {

        // ================= OPERACIONES =================
        case 1: {

            int operacionMate;

            cout << "\n--- OPERACIONES BASICAS ---\n";

            // Submenu para seleccionar la operacion matematica deseada
            cout << "1. Suma\n";
            cout << "2. Resta\n";
            cout << "3. Multiplicacion\n";
            cout << "4. Division\n";
            cout << "Seleccione una operacion: ";
            cin >> operacionMate;

            cout << "Ingrese el primer numero: ";
            cin >> num1;

            cout << "Ingrese el segundo numero: ";
            cin >> num2;

            switch (operacionMate) {

                case 1:
                    resultado = num1 + num2;
                    cout << "Resultado: " << resultado << endl;
                    break;

                case 2:
                    resultado = num1 - num2;
                    cout << "Resultado: " << resultado << endl;
                    break;

                case 3:
                    resultado = num1 * num2;
                    cout << "Resultado: " << resultado << endl;
                    break;

                case 4:

                    // Verificacion para evitar errores matematicos
                    // al intentar dividir para cero
                    if (num2 != 0) {

                        resultado = num1 / num2;
                        cout << "Resultado: " << resultado << endl;

                    } else {

                        cout << "Error: No se puede dividir para cero.\n";
                    }

                    break;

                default:
                    cout << "Operacion invalida.\n";
            }

            break;
        }

        // ================= REGISTRO DE NOTAS =================
        case 2: {

            // Verifica que no se exceda el limite de 40 estudiantes
            if (totalEstudiantes >= 40) {

                cout << "No se pueden registrar mas estudiantes.\n";
                break;
            }

            cout << "\n--- REGISTRO DE NOTAS ---\n";

            cin.ignore();

            // getline permite leer textos completos incluyendo espacios
            cout << "Ingrese el nombre del estudiante: ";
            getline(cin, estudiantes[totalEstudiantes].nombre);

            cout << "Ingrese la fecha (dd/mm/aaaa): ";
            getline(cin, estudiantes[totalEstudiantes].fecha);

            estudiantes[totalEstudiantes].promedio = 0;
            estudiantes[totalEstudiantes].aprobados = 0;
            estudiantes[totalEstudiantes].reprobados = 0;

            // Este for se utiliza para ingresar las 5 notas del estudiante
            for (int i = 0; i < 5; i++) {

                cout << "Ingrese la nota " << i + 1 << ": ";
                cin >> estudiantes[totalEstudiantes].notas[i];

                // Se suman las notas para luego calcular el promedio
                estudiantes[totalEstudiantes].promedio += estudiantes[totalEstudiantes].notas[i];

                // En la primera vuelta del ciclo se inicializan
                // la nota mayor y menor con el primer valor ingresado
                if (i == 0) {

                    estudiantes[totalEstudiantes].mayor =
                    estudiantes[totalEstudiantes].menor =
                    estudiantes[totalEstudiantes].notas[i];

                } else {

                    // Compara cada nota ingresada para determinar
                    // cual es la mayor y cual es la menor
                    if (estudiantes[totalEstudiantes].notas[i] >
                        estudiantes[totalEstudiantes].mayor) {

                        estudiantes[totalEstudiantes].mayor =
                        estudiantes[totalEstudiantes].notas[i];
                    }

                    if (estudiantes[totalEstudiantes].notas[i] <
                        estudiantes[totalEstudiantes].menor) {

                        estudiantes[totalEstudiantes].menor =
                        estudiantes[totalEstudiantes].notas[i];
                    }
                }

                // Cuenta automaticamente cuantas notas son aprobadas
                // y cuantas son reprobadas
                if (estudiantes[totalEstudiantes].notas[i] >= 7)

                    estudiantes[totalEstudiantes].aprobados++;

                else

                    estudiantes[totalEstudiantes].reprobados++;
            }

            // El promedio final se obtiene dividiendo
            // la suma total de notas para 5
            estudiantes[totalEstudiantes].promedio /= 5;

            // fixed y setprecision permiten mostrar
            // siempre dos decimales en pantalla
            cout << fixed << setprecision(2);

            cout << "\nPromedio: "
                 << estudiantes[totalEstudiantes].promedio << endl;

            cout << "Nota mayor: "
                 << estudiantes[totalEstudiantes].mayor << endl;

            cout << "Nota menor: "
                 << estudiantes[totalEstudiantes].menor << endl;

            cout << "Cantidad de aprobados: "
                 << estudiantes[totalEstudiantes].aprobados << endl;

            cout << "Cantidad de reprobados: "
                 << estudiantes[totalEstudiantes].reprobados << endl;

            totalEstudiantes++;

            break;
        }

        // ================= GUARDAR RESULTADOS =================
        case 3: {

            // Este bloque crea y abre el archivo resultados.txt
            // para guardar toda la informacion registrada
            ofstream archivo("resultados.txt");

            if (archivo.is_open()) {

                // El ciclo recorre todos los estudiantes registrados
                // y escribe sus datos dentro del archivo
                for (int i = 0; i < totalEstudiantes; i++) {

                    archivo << "========== RESULTADOS ==========\n";

                    archivo << "Estudiante #" << i + 1 << endl;

                    archivo << "Nombre: "
                            << estudiantes[i].nombre << endl;

                    archivo << "Fecha: "
                            << estudiantes[i].fecha << endl;

                    archivo << fixed << setprecision(2);

                    archivo << "Promedio: "
                            << estudiantes[i].promedio << endl;

                    archivo << "Nota mayor: "
                            << estudiantes[i].mayor << endl;

                    archivo << "Nota menor: "
                            << estudiantes[i].menor << endl;

                    archivo << "Cantidad de aprobados: "
                            << estudiantes[i].aprobados << endl;

                    archivo << "Cantidad de reprobados: "
                            << estudiantes[i].reprobados << endl;

                    archivo << "Lenguaje utilizado: C++\n";

                    archivo << "================================\n\n";
                }

                // close() cierra correctamente el archivo
                // evitando perdida de informacion
                archivo.close();

                cout << "Resultados guardados correctamente en resultados.txt\n";

            } else {

                cout << "Error al abrir el archivo.\n";
            }

            break;
        }

        // ================= SALIR =================
        case 4:

            cout << "Saliendo del programa...\n";
            break;

        default:
            cout << "Opcion invalida.\n";
        }

    } while (opcion != 4);

    return 0;
