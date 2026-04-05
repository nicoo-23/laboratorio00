#include <iostream>
#include <string>
using namespace std;

/* Clase Jugador
Esta clase representa a cada participante del juego.
Propiedades:
nombre: almacena el nombre del jugador.
simbolo: almacena el símbolo asignado al jugador, que puede ser X u O.
Métodos:
Jugador(): constructor por defecto.
Jugador(string nombre, char simbolo): constructor con parámetros.
getNombre(): devuelve el nombre del jugador.
getSimbolo(): devuelve el símbolo del jugador
Objetivo de la clase:
Encapsular la información correspondiente a cada jugador */
class Jugador {
private:
    string nombre;
    char simbolo;

public:
    Jugador() {
        nombre = "";
        simbolo = ' ';
    }

    Jugador(string nombre, char simbolo) {
        this->nombre = nombre;
        this->simbolo = simbolo;
    }

    string getNombre() const {
        return nombre;
    }

    char getSimbolo() const {
        return simbolo;
    }
};

/*Clase Tablero
Esta clase representa el tablero del juego
Propiedades:
matriz[3][3]: arreglo bidimensional que almacena el estado del tablero
Métodos:
reiniciar(): inicializa el tablero con los números del 1 al 9
mostrar(): muestra visualmente el tablero en consola
casillaLibre(int posicion): verifica si una casilla está disponible
colocarSimbolo(int posicion, char simbolo): coloca un símbolo en una posición válida
hayGanador(char simbolo): verifica si el jugador actual ganó
hayEmpate(): verifica si ya no hay movimientos disponibles
Objetivo de la clase:
Administrar el estado del tablero y validar las jugadas*/
class Tablero {
private:
    char matriz[3][3];

public:
    Tablero() {
        reiniciar();
    }

    void reiniciar() {
        char valor = '1';
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                matriz[i][j] = valor++;
            }
        }
    }

    void mostrar() const {
        cout << "\n";
        cout << " " << matriz[0][0] << " | " << matriz[0][1] << " | " << matriz[0][2] << "\n";
        cout << "---|---|---\n";
        cout << " " << matriz[1][0] << " | " << matriz[1][1] << " | " << matriz[1][2] << "\n";
        cout << "---|---|---\n";
        cout << " " << matriz[2][0] << " | " << matriz[2][1] << " | " << matriz[2][2] << "\n";
        cout << "\n";
    }

    bool casillaLibre(int posicion) const {
        if (posicion < 1 || posicion > 9) {
            return false;
        }

        int fila = (posicion - 1) / 3;
        int columna = (posicion - 1) % 3;

        return matriz[fila][columna] != 'X' && matriz[fila][columna] != 'O';
    }

    bool colocarSimbolo(int posicion, char simbolo) {
        if (posicion < 1 || posicion > 9) {
            return false;
        }

        int fila = (posicion - 1) / 3;
        int columna = (posicion - 1) % 3;

        if (matriz[fila][columna] == 'X' || matriz[fila][columna] == 'O') {
            return false;
        }

        matriz[fila][columna] = simbolo;
        return true;
    }

    bool hayGanador(char simbolo) const {
        // Filas
        for (int i = 0; i < 3; i++) {
            if (matriz[i][0] == simbolo && matriz[i][1] == simbolo && matriz[i][2] == simbolo) {
                return true;
            }
        }

        // Columnas
        for (int j = 0; j < 3; j++) {
            if (matriz[0][j] == simbolo && matriz[1][j] == simbolo && matriz[2][j] == simbolo) {
                return true;
            }
        }

        // Diagonales
        if (matriz[0][0] == simbolo && matriz[1][1] == simbolo && matriz[2][2] == simbolo) {
            return true;
        }

        if (matriz[0][2] == simbolo && matriz[1][1] == simbolo && matriz[2][0] == simbolo) {
            return true;
        }

        return false;
    }

    bool hayEmpate() const {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (matriz[i][j] != 'X' && matriz[i][j] != 'O') {
                    return false;
                }
            }
        }
        return true;
    }
};

/*Clase Juego
Esta clase controla la lógica general del programa
Propiedades:
tablero: objeto de la clase Tablero
jugador1: objeto de la clase Jugador
jugador2: objeto de la clase Jugador
turnoActual: indica qué jugador debe jugar
Métodos:
Juego(): pide los nombres de los jugadores y asigma sus símbolos
cambiarTurno(): alterna entre jugador 1 y jugador 2
obtenerJugadorActual(): devuelve el jugador cuyo turno le corresponda
iniciar(): contiene la lógica principal del juego
Objetivo de la clase:
Coordinar el flujo completo de la partida.*/
class Juego {
private:
    Tablero tablero;
    Jugador jugador1;
    Jugador jugador2;
    int turnoActual; // 1 para jugador1, 2 para jugador2

public:
    Juego() {
        string nombre1, nombre2;

        cout << "===== TRES EN RAYA =====\n";
        cout << "Ingrese el nombre del Jugador 1 (X): ";
        getline(cin, nombre1);

        cout << "Ingrese el nombre del Jugador 2 (O): ";
        getline(cin, nombre2);

        jugador1 = Jugador(nombre1, 'X');
        jugador2 = Jugador(nombre2, 'O');
        turnoActual = 1;
    }

    void cambiarTurno() {
        if (turnoActual == 1) {
            turnoActual = 2;
        }
        else {
            turnoActual = 1;
        }
    }

    Jugador obtenerJugadorActual() const {
        if (turnoActual == 1) {
            return jugador1;
        }
        else {
            return jugador2;
        }
    }

    void iniciar() {
        int posicion;
        char repetir = 's';

        do {
            tablero.reiniciar();
            turnoActual = 1;

            while (true) {
                tablero.mostrar();

                Jugador actual = obtenerJugadorActual();

                cout << "Turno de " << actual.getNombre()
                    << " (" << actual.getSimbolo() << ")\n";
                cout << "Elija una posicion (1-9): ";
                cin >> posicion;

                while (cin.fail() || !tablero.colocarSimbolo(posicion, actual.getSimbolo())) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Movimiento invalido. Intente nuevamente: ";
                    cin >> posicion;
                }

                if (tablero.hayGanador(actual.getSimbolo())) {
                    tablero.mostrar();
                    cout << "Felicidades, " << actual.getNombre() << " ha ganado.\n";
                    break;
                }

                if (tablero.hayEmpate()) {
                    tablero.mostrar();
                    cout << "El juego termino en empate.\n";
                    break;
                }

                cambiarTurno();
            }

            cout << "Desean jugar otra vez? (s/n): ";
            cin >> repetir;
            cin.ignore();

        } while (repetir == 's' || repetir == 'S');

        cout << "Gracias por jugar.\n";
    }
};

int main() {
    Juego juego;
    juego.iniciar();
    return 0;
}
/*
Lógica del juego
La lógica funciona así:
1.el programa solicita los nombres de los dos jugadores
2.se crea un tablero numerado del 1 al 9
3.el jugador 1 empieza con X
4.cada jugador elige una posición
5.el programa valida si la posición está libre
6.si el movimiento es válido, se coloca el símbolo
7.después de cada jugada se revisa:
-si hay ganador
-si hay empate
8.si nadie gana y no hay empate, cambia el turno
9.al terminar, el programa pregunta si desean jugar nuevamente
*/