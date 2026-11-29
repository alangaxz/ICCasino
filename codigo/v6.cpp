#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <random>
#include <algorithm>
#include <string>
#include <chrono>
#include <limits>

using namespace std;

enum Resultados {
    victoria,
    derrota,
    empate
};

struct stats {
    string juego;
    Resultados resultado;
    double gananciaNeta = 0.0;
};

double Poker(double& dinero, vector<stats>& historial);
double Bacara(double& dinero, vector<stats>& historial);
double Ruleta(double& dinero, vector<stats>& historial);
double BlackJack(double& dinero, vector<stats>& historial);
double Tragamonedas(double& dinero, vector<stats>& historial);

// Alejandro - Valida que sea entero, regresa -67 si falla
int validarEntero(){
    int valorE;
    cin >> valorE;
    if (cin.fail() == true){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -67;
    }
    return valorE;
}

// Alejandro - Valida que sea decimal (double), regresa -67.00 si falla
double validarDouble(){
    double valorD;
    cin >> valorD;
    if (cin.fail() == true){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -67.00;
    }
    return valorD;
}

// Alejandro - Recorre el historial y muestra partidas, winrate, racha y ganancia neta
void mostrarStats(const vector<stats>& historial){
    if (historial.empty() == true){
        cout << "\nTodavia no has jugado ninguna partida.\n" << endl;
        return;
    }

    int cantPartidas = 0;
    int victorias = 0;
    double winrate = 0.00;
    int racha = 0;
    int mejorRacha = 0;
    double gananciaTotal = 0.00;

    for (const stats& partida : historial){
        cantPartidas++;
        gananciaTotal += partida.gananciaNeta;

        if (partida.resultado == victoria){
            victorias++;
            racha++;
            if (racha > mejorRacha){
                mejorRacha = racha;
            }
        }
        else if (partida.resultado == derrota){
            racha = 0;
        }
    }

    winrate = (victorias * 100.0) / cantPartidas;

    cout << "\n----------Stats----------" << endl;
    cout << "Partidas jugadas: " << cantPartidas << endl;
    cout << "WinRate: " << winrate << "%" << endl;
    cout << "Mejor racha: " << mejorRacha << endl;
    cout << "Ganancia neta: $ " << gananciaTotal << endl;
    cout << "-------------------------" << endl;
}

// Fernando - Pide un monto valido mayor a 0 y lo suma al saldo
void depositarDinero(double& dinero) {
    double deposito = 0;

    while (deposito < 1) {
        cout << "Dinero a depositar: $";
        deposito = validarDouble();

        if (deposito < 1) {
            cout << "Valor invalido. Vuelva a intentarlo.\n";
        }
    }

    dinero += deposito;
}

// Alejandro - Saca una carta al azar del 1 al 13 (figuras valen 10)
int sacarCartaBJ() {
    int carta = (rand() % 13) + 1;

    if (carta > 10) {
        return 10;
    }

    return carta;
}

// Fernando - Genera un numero aleatorio entre -1 (00) y 36 para la ruleta
int numeroRuleta() {
    int n = (rand() % 38) - 1;

    return n;
}

// Alan - Saca carta para bacara del 1 al 13 (del 10 para arriba valen 0)
int SacarCartaBacara() {
    int carta = (rand() % 13) + 1;

    if (carta >= 10) {
        return 0;
    }

    return carta;
}

// Fernando - Regresa el color (verde, rojo o negro) segun el numero que cayo
int colorRuleta(int n) {
    enum colores {
        verde,
        rojo,
        negro,
        error
    };

    if (n == 0 || n == -1) {
        return verde;
    } else if (n % 2 == 0) {
        return negro;
    } else if (n % 2 != 0) {
        return rojo;
    } else {
        return error;
    }
}

// Fernando - Muestra las apuestas de la ruleta y valida la opcion elegida
int menuRuleta() {
    int tipoA = 0;

    cout << "------------BIENVENIDO A LA RULETA------------\n";
    cout << "QUE APUESTA DESEAS HACER? (Introducir numero)\n";
    cout << "1. Un numero...............(x36)\n";
    cout << "2. 2 numeros seguidos......(x18)\n";
    cout << "3. 3 numeros seguidos......(x12)\n";
    cout << "4. 4 numeros seguidos......(x9)\n";
    cout << "5. 5 numeros seguidos......(x7)\n";
    cout << "6. Media docena............(x6)\n";
    cout << "7. Docena..................(x3)\n";
    cout << "8. Mitad...................(x2)\n";
    cout << "9. Verde(00 / 0)...........(x20)\n";
    cout << "10. Rojo/negro.............(x2)\n";

    while (tipoA < 1 || tipoA > 10) {
        cout << "APUESTA DESEADA: ";
        tipoA = validarEntero();

        if (tipoA < 1 || tipoA > 10) {
            cout << "Dato invalido. Vuelva a intentarlo\n";
        }
    }

    return tipoA;
}

// Fabio - Pide y valida la apuesta contra el saldo disponible y la descuenta
double dineroApuesta(double& dinero) {
    double apuesta = 0, dineroInicial = dinero;

    do {
        cout << "Cuentas con $" << dinero << endl;
        cout << "Dinero a apostar: $";
        apuesta = validarDouble();

        if (apuesta > dinero) {
            cout << "Cantidad insuficiente. Vuelva a intentarlo\n";
        } else if (apuesta < 1) {
            cout << "Cantidad invalida. Vuelva a intentarlo\n";
        } else {
            dinero -= apuesta;
        }
    } while (apuesta > dineroInicial || apuesta < 1);

    return apuesta;
}

// Fabio - Menu principal del casino para jugar, ver reglas, depositar o salir
void menu1() {

    double dinero = 0;

    vector <stats> historial;

    cout << "==================================================================================" << endl;
    cout << "==================================================================================" << endl;
    cout << "=======                ========              ===========                ==========" << endl;
    cout << "============     ============     =====================     ======================" << endl;
    cout << "============     ===========    ======================     =======================" << endl;
    cout << "============     ===========    ======================     =======================" << endl;
    cout << "============     ===========    ======================     ======asino============" << endl;
    cout << "============     ===========    ======================     =======================" << endl;
    cout << "============     ===========    ======================     =======================" << endl;
    cout << "============     ============     =====================     ======================" << endl;
    cout << "=======                 ======               ===========                ==========" << endl;
    cout << "==================================================================================" << endl;
    cout << "==================================================================================" << endl;
    cout << endl;
    cout << endl;

    int p;

    do {
        cout << "\nSALDO ACTUAL: $" << dinero << "\n" << endl;
        cout << "1. Jugar" << endl;
        cout << "2. Reglas" << endl;
        cout << "3. Depositar" << endl;
        cout << "4. Mostrar Stats" << endl;
        cout << "5. Salir\n" << endl;
        p = validarEntero();

        switch (p) {
            case 1: {
                int a;

                cout << "Juegos que tenemos dentro del ICCasino" << endl;
                cout << "1. Poker" << endl;
                cout << "2. Bacara" << endl;
                cout << "3. Ruleta" << endl;
                cout << "4. BlackJack" << endl;
                cout << "5. Tragamonedas" << endl;
                cout << "6. Salir" << endl;
                cout << "Elige un juego: " << endl;
                a = validarEntero();

                int resultado = 0;

                switch (a) {
                    case 1:
                        resultado = Poker(dinero, historial);
                        break;
                    case 2:
                        resultado = Bacara(dinero, historial);
                        break;
                    case 3:
                        resultado = Ruleta(dinero, historial);
                        break;
                    case 4:
                        resultado = BlackJack(dinero, historial);
                        break;
                    case 5:
                        resultado = Tragamonedas(dinero, historial);
                        break;
                    case 6:
                        cout << "Regresando al menu principal..." << endl;
                        break;
                    default:
                        cout << "Opcion invalida. Porfavor elige una opcion del menu" << endl;
                }

                break;
            }

            case 2: {
                int b;

                cout << "Reglas de los juegos" << endl;
                cout << "1. Poker" << endl;
                cout << "2. Bacara" << endl;
                cout << "3. Ruleta" << endl;
                cout << "4. BlackJack" << endl;
                cout << "5. Tragamonedas" << endl;
                cout << "6. Salir" << endl;
                b = validarEntero();

                switch (b) {
                    case 1:
                        cout << "\n--- REGLAS DE POKER ---\n";
                        cout << "Recibes 5 cartas y puedes cambiar las que quieras una sola vez.\n";
                        cout << "Ganas desde Par de Jotas (J) o superior hasta Escalera Real (x250).\n" << endl;
                        break;
                    case 2:
                        cout << "\n--- REGLAS DE BACARA ---\n";
                        cout << "Apuesta a Jugador (x2), Banca (x1.95) o Empate (x9).\n";
                        cout << "Gana la mano cuya suma se acerque mas a 9.\n" << endl;
                        break;
                    case 3:
                        cout << "\n--- REGLAS DE RULETA ---\n";
                        cout << "Elige tu tipo de apuesta (numero exacto, rangos, docenas, mitad o color).\n";
                        cout << "Si la bola cae en tu seleccion, ganas segun el multiplicador indicado.\n" << endl;
                        break;
                    case 4:
                        cout << "\n--- REGLAS DE BLACKJACK ---\n";
                        cout << "Suma lo mas cercano a 21 sin pasarte. Las figuras valen 10 y el As 1 u 11.\n";
                        cout << "El crupier pide cartas hasta llegar a 17 o mas.\n" << endl;
                        break;
                    case 5:
                        cout << "\n--- REGLAS DE TRAGAMONEDAS ---\n";
                        cout << "Gira los 3 rodillos: 3 figuras iguales pagan x20 (Jackpot),\n";
                        cout << "2 figuras iguales te devuelven tu apuesta.\n" << endl;
                        break;
                    case 6:
                        cout << "Regresando al menu principal...\n" << endl;
                        break;
                    default:
                        cout << "Opcion invalida. Elige entre 1 y 6.\n" << endl;
                        break;
                }
                break;
            }

            case 3:
                depositarDinero(dinero);
                break;

            case 4:
                mostrarStats(historial);
                break;

            case 5:
                mostrarStats(historial);
                cout << "Lo esperamos pronto" << endl;
                break;

            default:
                cout << "Opcion invalida. Elige una opcion del 1 al 5" << endl;
        }
    } while (p != 5);
}

enum Tipo_carta {
    Corazones,
    Diamantes,
    Treboles,
    Espadas
};

struct Baraja {
    int valor;
    Tipo_carta cartas;
};

// Fabio - Convierte el numero de carta a texto (As, J, Q, K o numero)
string Nombre_Carta(int valor) {
    if (valor >= 2 && valor <= 10) {
        return to_string(valor);
    }

    if (valor == 14) {
        return "As";
    }

    if (valor == 11) {
        return "J";
    }

    if (valor == 12) {
        return "Q";
    }

    if (valor == 13) {
        return "K";
    }

    return " ";
}

// Fabio - Convierte el palo del enum a texto
string Simbolo_Carta(Tipo_carta f) {
    switch (f) {
        case Corazones:
            return "Corazones";
        case Espadas:
            return "Espadas";
        case Diamantes:
            return "Diamantes";
        case Treboles:
            return "Treboles";
    }

    return "";
}

// Fabio - Llena el vector del mazo con las 52 cartas de poker
void Imazo(vector<Baraja>& mazo) {
    mazo.clear();

    for (int p = Corazones; p <= Espadas; p++) {
        for (int v = 2; v <= 14; ++v) {
            Baraja c;
            c.valor = v;
            c.cartas = static_cast<Tipo_carta>(p);
            mazo.push_back(c);
        }
    }
}

// Fabio - Revuelve las cartas del mazo
void Bmazo(vector<Baraja>& mazo) {
    unsigned int semilla = static_cast<unsigned int>(
        chrono::system_clock::now().time_since_epoch().count()
    );

    shuffle(mazo.begin(), mazo.end(), default_random_engine(semilla));
}

// Fabio - Imprime en pantalla las 5 cartas jugador
void Mano(const vector<Baraja>& mano) {
    for (size_t i = 0; i < mano.size(); i++) {
        cout << "Carta[" << i + 1 << "] "
             << Nombre_Carta(mano[i].valor)
             << " de "
             << Simbolo_Carta(mano[i].cartas)
             << endl;
    }
}


// Fabio - Ordena la mano y revisa que jugada de poker se formo
string evmano(vector<Baraja>& mano) {
    sort(mano.begin(), mano.end(),
         [](const Baraja& a, const Baraja& b) {
             return a.valor < b.valor;
         });

    int valores[15] = {};
    int tipos[4] = {};

    for (size_t i = 0; i < mano.size(); i++) {
        valores[mano[i].valor]++;
        tipos[mano[i].cartas]++;
    }

    bool color = false;

    for (int i = 0; i < 4; i++) {
        if (tipos[i] == 5) {
            color = true;
        }
    }

    bool escalera = false;

    if (mano[4].valor - mano[0].valor == 4 &&
        valores[mano[0].valor] == 1 &&
        valores[mano[1].valor] == 1 &&
        valores[mano[2].valor] == 1 &&
        valores[mano[3].valor] == 1 &&
        valores[mano[4].valor] == 1) {
        escalera = true;
    }

    if (mano[4].valor == 14 &&
        mano[0].valor == 2 &&
        mano[1].valor == 3 &&
        mano[2].valor == 4 &&
        mano[3].valor == 5) {
        escalera = true;
    }

    if (escalera && color &&
        mano[4].valor == 14 &&
        mano[0].valor == 10) {
        return "escalera real";
    }

    if (escalera && color) {
        return "escalera de color";
    }

    int par = 0;
    int trios = 0;
    int poker = 0;

    for (int i = 2; i <= 14; i++) {
        if (valores[i] == 2) {
            par++;
        }

        if (valores[i] == 3) {
            trios++;
        }

        if (valores[i] == 4) {
            poker++;
        }
    }

    if (poker > 0) {
        return "Poker";
    }

    if (trios > 0 && par > 0) {
        return "Full house";
    }

    if (color) {
        return "Color";
    }

    if (escalera) {
        return "Escalera";
    }

    if (trios > 0) {
        return "trio";
    }

    if (par == 2) {
        return "Doble par";
    }

    if (par == 1) {
        for (int i = 11; i <= 14; i++) {
            if (valores[i] == 2) {
                return "Par de jacks o superior";
            }
        }

        return "Pareja menor, no paga";
    }

    return "Carta alta, sin premio";
}

// Fabio - Controla el juego de Poker
//Inicio del juego Poker
double Poker(double& dinero, vector<stats>&historial) {
    int opcionP;

    do {
        cout << "----------Poker----------\n";
        cout << "1. Empezar\n";
        cout << "2. Regresar\n" << endl;
        opcionP = validarEntero();

        switch (opcionP) {
            case 1: {
                if (dinero < 1){
                    cout << "Saldo insuficiente para jugar, deposite primero. \n" << endl;
                    depositarDinero(dinero);
                }

                double saldoAntes = dinero;

                double apuesta = dineroApuesta(dinero);

                vector<Baraja> mazo;
                Imazo(mazo);
                Bmazo(mazo);

                vector<Baraja> mano_jugador;

                for (int i = 0; i < 5; i++) {
                    mano_jugador.push_back(mazo.back());
                    mazo.pop_back();
                }

                cout << "Tus cartas son: " << endl;
                Mano(mano_jugador);
                cout << endl;

                cout << "Deseas cambiar alguna carta? (1 = si, 0 = no): " << endl;

                for (int i = 0; i < 5; i++) {
                    int si_no = -1;

                    cout << "Carta [" << i + 1 << "] ( "
                         << Nombre_Carta(mano_jugador[i].valor)
                         << " de "
                         << Simbolo_Carta(mano_jugador[i].cartas)
                         << ")" << endl;

                    while (si_no != 1 && si_no != 0){
                    cout << "si o no (1/0): ";
                    si_no = validarEntero();
                    if (si_no != 1 && si_no != 0){
                        cout << "Valor invalido, introduzca 1 o 0 (si/no)." << endl;
                    }
                    }
                    cout << endl;

                    switch (si_no) {
                        case 0:
                            cout << "Muy bien, se queda igual" << endl;
                            break;

                        case 1:
                            mano_jugador[i] = mazo.back();
                            mazo.pop_back();
                            break;

                        default:
                            cout << "Error, ingrese una opcion valida";
                            break;
                    }
                }

                cout << "Tus cartas para el final de la partida son: " << endl;
                Mano(mano_jugador);

                string result = evmano(mano_jugador);
                cout << "Resultado: " << result << endl;

                int multiplicador = 0;

                if (result == "escalera real") {
                    multiplicador = 250;
                } else if (result == "escalera de color") {
                    multiplicador = 50;
                } else if (result == "Poker") {
                    multiplicador = 25;
                } else if (result == "Full house") {
                    multiplicador = 9;
                } else if (result == "Color") {
                    multiplicador = 6;
                } else if (result == "Escalera") {
                    multiplicador = 4;
                } else if (result == "trio") {
                    multiplicador = 3;
                } else if (result == "Doble par") {
                    multiplicador = 2;
                } else if (result == "Par de jacks o superior") {
                    multiplicador = 1;
                }

                if (multiplicador > 0) {
                    double pago = apuesta * multiplicador;
                    dinero += pago;
                    cout << "Ganaste $" << pago << endl;

                } else {
                    cout << "Perdiste la apuesta." << endl;
                }

                cout << "Dinero actual: $" << dinero << endl;

                stats partida;
                partida.juego = "Poker";
                partida.gananciaNeta = dinero - saldoAntes;

                if (partida.gananciaNeta > 0){
                    partida.resultado = victoria;
                }
                else if (partida.gananciaNeta < 0){
                    partida.resultado = derrota;
                }
                else {
                    partida.resultado = empate;
                }

                historial.push_back(partida);

                break;
            }
            case 2:
                cout << "Regresando al menu principal...\n" << endl;
                break;

            default:
                cout << "Opcion invalida. Por favor, elige 1 o 2.\n" << endl;
                break;
        }
    } while (opcionP != 2);

    return 0.0;
}
//Fin del juego Poker

// Ioannis Ejecuta una ronda completa de Bacara
// Inicio del juego Bacará.
    double Bacara(double & dinero, vector<stats>&historial) {
        int Ganador = 0;
        int TipoApuesta = 0;
        int SumaJugador = 0;
        int SumaBanca = 0;
        int TerceraCartaJugador = 0;
        int TerceraCartaBanca = 0;
        double Apuesta = 0.0;

        bool Natural = false;
        bool JugadorPideCarta = false;
        bool BancaPideCarta = false;

        vector<int> CartasJugador;
        vector<int> CartasBanca;

        int opcionBacara = 0;

        do {
            cout << "---------- BACARA ----------";
            cout << endl << endl;
            cout << "1. Empezar\n";
            cout << "2. Regresar\n" << endl;
            opcionBacara = validarEntero();

    switch (opcionBacara) {

    case 1: {

        do {
            cout << "----- TIPO DE APUESTA -----";
            cout << endl;
            cout << "1. Jugador\n";
            cout << "2. Banca\n";
            cout << "3. Empate\n" << endl;
            TipoApuesta = validarEntero();

            if (TipoApuesta < 1 || TipoApuesta > 3) {
                cout << "Opcion invalida. Vuelva a intentarlo.\n";

            }

        } while (TipoApuesta < 1 || TipoApuesta > 3);

        if (dinero < 1) {
            cout << "Saldo insuficiente para jugar. Deposite primero.\n";
            depositarDinero(dinero);
            }

            double saldoAntes = dinero;

            Apuesta = dineroApuesta(dinero);

        CartasJugador.clear();
        CartasBanca.clear();

        for (int i = 0; i < 2; i++) {
            CartasJugador.push_back(SacarCartaBacara());
            CartasBanca.push_back(SacarCartaBacara());
        }
        cout << endl << endl;

        SumaJugador = (CartasJugador[0] + CartasJugador[1]) % 10;
        SumaBanca = (CartasBanca[0] + CartasBanca[1]) % 10;

        if (SumaJugador >= 8 || SumaBanca >= 8) {
            Natural = true;
        } else {
            Natural = false;
        }

        JugadorPideCarta = false;

        if (Natural == false && SumaJugador <= 5) {
            TerceraCartaJugador = SacarCartaBacara();

        CartasJugador.push_back(TerceraCartaJugador);

        SumaJugador = (SumaJugador + TerceraCartaJugador) % 10;

        JugadorPideCarta = true;

        }

        BancaPideCarta = false;

        if (Natural == false) {
            if (JugadorPideCarta == false) {
                if (SumaBanca <= 5) {
                    BancaPideCarta = true;
            }
            }else {
                if (SumaBanca <= 2) {
                    BancaPideCarta = true;
                } else if (SumaBanca == 3 && TerceraCartaJugador != 8){
                    BancaPideCarta = true;
                } else if (SumaBanca == 4 && TerceraCartaJugador >= 2 && TerceraCartaJugador <= 7) {
                    BancaPideCarta = true;
                } else if (SumaBanca == 5 && TerceraCartaJugador >= 4 && TerceraCartaJugador <= 7) {
                    BancaPideCarta = true;
                } else if (SumaBanca == 6 && (TerceraCartaJugador == 6 || TerceraCartaJugador == 7)) {
                    BancaPideCarta = true;
                    }
                }
            }

        if (BancaPideCarta == true) {
            TerceraCartaBanca = SacarCartaBacara();

            CartasBanca.push_back(TerceraCartaBanca);

            SumaBanca = (SumaBanca + TerceraCartaBanca) % 10;
        }

        cout << "----- CARTAS DEL JUGADOR -----";
        cout << endl;

        cout << "Cartas del jugador: ";
        for (int i = 0; i < CartasJugador.size(); i ++) {
            cout << CartasJugador[i];

            if (i < CartasJugador.size() - 1) {
                cout << ", ";
            } else {
                cout << ".";
                }
        }
        cout << endl << endl;

        cout << "----- PUNTAJE DEL JUGADOR -----";
        cout << endl;

        cout << "El puntaje del jugador es de: " << SumaJugador;
        cout << endl << endl;

        cout << "----- CARTAS DE LA BANCA -----";
        cout << endl;

        cout << "Cartas de la banca: ";
        for (int i = 0; i < CartasBanca.size(); i++) {
            cout << CartasBanca[i];

            if (i < CartasBanca.size() - 1) {
                cout << ", ";
            } else {
                cout << ".";
            }
        }

        cout << "\n\n----- PUNTAJE DE LA BANCA -----";
        cout << endl;

        cout << "El puntaje de la banca es de: " << SumaBanca;
        cout << endl << endl;

        cout << "----- GANADOR -----";
        cout << endl;

        if (SumaJugador > SumaBanca) {
            Ganador = 1;
            cout << "Gana el jugador." << endl;
            } else if (SumaJugador < SumaBanca) {
                Ganador = 2;
                cout << "Gana la banca." << endl;
            } else {
                Ganador = 3;
                cout << "Empate." << endl;
            }

        if (TipoApuesta == Ganador) {
            if (TipoApuesta == 1) {
                dinero = dinero + Apuesta * 2;
            }
            else if (TipoApuesta == 2) {
                dinero = dinero + Apuesta * 1.95;
            }
            else if (TipoApuesta ==  3) {
                dinero = dinero + Apuesta * 9;
            }
            cout << "Felicidades, ganaste la apuesta." << endl;

        } else if (Ganador == 3) {
            cout << "Empate. Se devuelve tu apuesta." << endl;
            dinero = dinero + Apuesta;
        } else {
            cout << "Perdiste la apuesta." << endl;

        }

        cout << "Dinero actual: $" << dinero << endl;

        stats partida;
        partida.juego = "Bacara";
        partida.gananciaNeta = dinero - saldoAntes;

        if (partida.gananciaNeta > 0){
            partida.resultado = victoria;
        }
        else if (partida.gananciaNeta < 0){
            partida.resultado = derrota;
        }
        else {
            partida.resultado = empate;
        }

        historial.push_back(partida);

        break;
    }

    case 2:

        cout << "Regresando al menu principal..." << endl;
        break;

    default:
        cout << "Opcion invalida. Vuelva a intentarlo.\n";
        break;

    }

    } while (opcionBacara != 2);

    return 0.0;
}
//Fin del juego Bacará.

//Alan - Convierte el numero aleatorio de cada rodillo a su simbolo
string simboloTragamonedas(int numero) {
    switch (numero) {
        case 1: return "Cereza";
        case 2: return "Limon";
        case 3: return "Naranja";
        case 4: return "Campana";
        case 5: return "Estrella";
        case 6: return "7";
    }

    return "";
}

//AlanSimula el giro de tres rodillos
//Inicio del juego Maquina Tragamonedas
double Tragamonedas(double& dinero,  vector<stats>&historial) {
    int opcionT;

    do {
        cout << "----------TRAGAMONEDAS----------\n";
        cout << "1. Empezar\n";
        cout << "2. Regresar\n" << endl;
        opcionT = validarEntero();

        switch (opcionT) {
            case 1: {
                if (dinero < 1) {
                    cout << "Saldo insuficiente para jugar, deposite primero. \n" << endl;
                    depositarDinero(dinero);
                }

                double saldoAntes = dinero;

                double apuesta = dineroApuesta(dinero);

                int rodillo1 = (rand() % 6) + 1;
                int rodillo2 = (rand() % 6) + 1;
                int rodillo3 = (rand() % 6) + 1;

                cout << "[ " << simboloTragamonedas(rodillo1) << " ] "
                     << "[ " << simboloTragamonedas(rodillo2) << " ] "
                     << "[ " << simboloTragamonedas(rodillo3) << " ]" << endl;

                if (rodillo1 == rodillo2 && rodillo2 == rodillo3) {
                    cout << "JACKPOT!!! HAS GANADO $" << apuesta * 20 << endl;
                    dinero += apuesta * 20;
                } else if (rodillo1 == rodillo2 || rodillo1 == rodillo3 || rodillo2 == rodillo3) {
                    cout << "Dos iguales! Recuperas tu apuesta de $" << apuesta << endl;
                    dinero += apuesta;
                } else {
                    cout << "PERDISTE!!\n";
                }

                cout << "Dinero actual: $" << dinero << endl;

                stats partida;
                partida.juego = "Traga Monedas";
                partida.gananciaNeta = dinero - saldoAntes;

                if (partida.gananciaNeta > 0){
                    partida.resultado = victoria;
                }
                else if (partida.gananciaNeta < 0){
                    partida.resultado = derrota;
                }
                else {
                    partida.resultado = empate;
                }

                historial.push_back(partida);

                break;
            }

            case 2:
                cout << "Regresando al menu principal...\n" << endl;
                break;

            default:
                cout << "Opcion invalida. Por favor, elige 1 o 2.\n" << endl;
                break;
        }
    } while (opcionT != 2);

    return 0.0;
}
//Fin del juego Maquina Tragamonedas

//Alejandro - ejecuta la partida de BlackJack
//Inicio del juego BlackJack
double BlackJack(double& dinero, vector<stats>&historial) {
    int opcionBJ;

    do {
        cout << "----------BLACKJACK----------\n";
        cout << "1. Empezar\n";
        cout << "2. Regresar\n" << endl;
        opcionBJ = validarEntero();

        switch (opcionBJ) {
            case 1: {
                if (dinero < 1){
                    cout << "Saldo insuficiente para jugar, deposite primero. \n" << endl;
                    depositarDinero(dinero);
                }

                double saldoAntes = dinero;

                double apuesta = dineroApuesta(dinero);

                int otraBJ, sumaJugadorBJ, sumaCrupierBJ, ASBJ;
                bool ASJugadorBJ = false, ASCrupierBJ = false;
                vector<int> carta;

                cout << "-----Partida BlackJack-----\n" << endl;

                for (int i = 0; i < 4; i++) {
                    carta.push_back(sacarCartaBJ());
                }

                cout << "Tu primera carta: " << carta[0] << "\n";
                cout << "Tu segunda carta: " << carta[1] << "\n" << endl;

                if (carta[0] == 1 || carta[1] == 1) {
                    do {
                        cout << "Quieres dejar tu AS con valor de 1 u 11 (escriba el numero)?" << endl;
                        ASBJ = validarEntero();

                        if (ASBJ == 11) {
                            if (carta[0] == 1) {
                                carta[0] = 11;
                                ASJugadorBJ = true;
                            } else if (carta[1] == 1) {
                                carta[1] = 11;
                                ASJugadorBJ = true;
                            }
                        } else if (ASBJ != 1 && ASBJ != 11) {
                            cout << "Error, vuelva a ingresar la opcion\n" << endl;
                        }
                    } while (ASBJ != 1 && ASBJ != 11);
                }

                sumaJugadorBJ = carta[0] + carta[1];

                cout << "Tu suma es: " << sumaJugadorBJ << "\n" << endl;
                cout << "Primera del crupier: " << carta[2] << "\n";
                cout << "Carta secreta: X\n" << endl;

                if (carta[2] == 1) {
                    carta[2] = 11;
                    ASCrupierBJ = true;
                }

                if (carta[3] == 1) {
                    if (carta[2] + 11 <= 21) {
                        carta[3] = 11;
                        ASCrupierBJ = true;
                    }
                }

                if (sumaJugadorBJ == 21) {
                    if (carta[2] + carta[3] == 21) {
                        cout << "Empataron, la carta secreta del Crupier es: " << carta[3] << ", y suma 21" << endl;
                        dinero += apuesta;
                    } else {
                        cout << "\nGanaste! La carta secreta del Crupier era " << carta[3] << " y suma " << carta[2] + carta[3] << endl;
                        dinero += apuesta * 2;
                    }
                }

                do {
                    if (sumaJugadorBJ >= 21) break;

                    cout << "Deseas pedir otra carta? \n";
                    cout << "1. Si\n";
                    cout << "2. No\n";
                    otraBJ = validarEntero();

                    while (otraBJ != 1 && otraBJ != 2) {
                        cout << "\nError, vuelva a ingresar la opcion." << endl;
                        otraBJ = validarEntero();
                    }

                    if (otraBJ == 1) {
                        int nuevaCartaBJ = sacarCartaBJ();
                        cout << "Tu nueva carta: " << nuevaCartaBJ << endl;

                        if (nuevaCartaBJ == 1) {
                            do {
                                cout << "Quieres dejar tu AS con valor de 1 u 11 (escriba el numero)?" << endl;
                                ASBJ = validarEntero();

                                if (ASBJ == 11) {
                                    nuevaCartaBJ = 11;
                                    ASJugadorBJ = true;
                                } else if (ASBJ == 1) {
                                    nuevaCartaBJ = 1;
                                } else {
                                    cout << "Error, vuelva a ingresar la opcion." << endl;
                                }
                            } while (ASBJ != 1 && ASBJ != 11);
                        }

                        carta.push_back(nuevaCartaBJ);
                        sumaJugadorBJ += nuevaCartaBJ;

                        if (sumaJugadorBJ > 21 && ASJugadorBJ == true) {
                            sumaJugadorBJ -= 10;
                            ASJugadorBJ = false;
                        }

                        cout << "Suma actual: " << sumaJugadorBJ << "\n" << endl;

                        if (sumaJugadorBJ > 21) {
                            cout << "Perdiste." << endl;
                            break;
                        }
                    }
                } while (sumaJugadorBJ < 21 && otraBJ == 1);

                if (sumaJugadorBJ <= 21) {
                    cout << "\nTurno del Crupier" << endl;
                    cout << "Carta oculta: " << carta[3] << endl;

                    sumaCrupierBJ = carta[2] + carta[3];

                    cout << "Suma actual: " << sumaCrupierBJ << endl;

                    while (sumaCrupierBJ < 17) {
                        int nuevaCartaCrupierBJ = sacarCartaBJ();

                        if (nuevaCartaCrupierBJ == 1) {
                            if (sumaCrupierBJ + 11 <= 21) {
                                nuevaCartaCrupierBJ = 11;
                                ASCrupierBJ = true;
                            }
                        }

                        sumaCrupierBJ += nuevaCartaCrupierBJ;

                        if (sumaCrupierBJ > 21 && ASCrupierBJ == true) {
                            sumaCrupierBJ -= 10;
                            ASCrupierBJ = false;
                        }

                        cout << "Nueva carta Crupier: " << nuevaCartaCrupierBJ << endl;
                        cout << "Suma Crupier: " << sumaCrupierBJ << "\n" << endl;

                        if (sumaCrupierBJ > 21) {
                            cout << "El crupier tiene mas de 21. Ganaste!" << endl;
                            dinero += apuesta *2;
                        }
                    }

                    if (sumaJugadorBJ > sumaCrupierBJ && sumaJugadorBJ <= 21) {
                        cout << "Ganaste!" << endl;
                        dinero += apuesta * 2;
                    } else if (sumaJugadorBJ < sumaCrupierBJ &&
                               sumaCrupierBJ <= 21) {
                        cout << "Perdiste" << endl;
                    } else if (sumaJugadorBJ == sumaCrupierBJ &&
                               sumaCrupierBJ <= 21) {
                        cout << "Empate, nadie gana nada." << endl;
                        dinero += apuesta;
                    }
                }
                cout << "Dinero actual: $" << dinero << endl;

                stats partida;
                partida.juego = "Black Jack";
                partida.gananciaNeta = dinero - saldoAntes;

                if (partida.gananciaNeta > 0){
                    partida.resultado = victoria;
                }
                else if (partida.gananciaNeta < 0){
                    partida.resultado = derrota;
                }
                else {
                    partida.resultado = empate;
                }

                historial.push_back(partida);

                break;
            }

            case 2:
                cout << "Regresando al menu principal...\n" << endl;
                break;

            default:
                cout << "Opcion invalida. Por favor, elige 1 o 2.\n" << endl;
                break;
        }
    } while (opcionBJ != 2);

    return 0.0;
}
//Fin del juego BlackJack

//Fernando - Ejecuta una partida de ruleta
//Inicio del juego Ruleta
double Ruleta(double& dinero, vector<stats>&historial) {
    int opcionR;

    do {
        cout << "----------Ruleta----------\n";
        cout << "1. Empezar\n";
        cout << "2. Regresar\n" << endl;
        opcionR = validarEntero();

    switch (opcionR) {
        case 1: {
            if (dinero < 1){
                cout << "Saldo insuficiente para jugar, deposite primero. \n" << endl;
                depositarDinero(dinero);
                }

            double saldoAntes = dinero;

            double apuesta = dineroApuesta(dinero);

            int n = numeroRuleta();
            int casilla = 0;
            int tipoA = menuRuleta();

            switch (tipoA) {
                case 1:
                    do {
                        cout << "Numero seleccionado (-1 para 00): ";
                        casilla = validarEntero();

                        if (casilla < -1 || casilla > 36) {
                            cout << "Numero invalido. Vuelva a intentarlo en un rango de -1 y 36\n";
                        }
                    } while (casilla < -1 || casilla > 36);

                    if (n == -1) {
                        cout << "GIRA LA RULETA Y CAE EN.............00!!\n";
                    } else {
                        cout << "GIRA LA RULETA Y CAE EN............." << n << "!!\n";
                      }

                    if (casilla == n) {
                        cout << "GANASTE!!! HAS GANADO $" << apuesta * 36 << endl;
                        dinero += apuesta * 36;
                    } else {
                        cout << "PERDISTE!!\n";
                      }

                    break;

                case 2:
                    do {
                        cout << "Primer numero del par (-1 para 00): ";
                        casilla = validarEntero();
                        if (casilla < -1 || casilla > 35) {
                            cout << "Numero invalido. Vuelva a intentarlo en un rango de -1 y 35\n";
                        }
                    } while (casilla < -1 || casilla > 35);

                    if (n == -1) {
                        cout << "GIRA LA RULETA Y CAE EN.............00!!\n";
                    } else {
                        cout << "GIRA LA RULETA Y CAE EN............." << n << "!!\n";
                      }

                    if (casilla == n || casilla + 1 == n) {
                        cout << "GANASTE!!! HAS GANADO $" << apuesta * 18 << endl;
                        dinero += apuesta * 18;
                    } else {
                        cout << "PERDISTE!!\n";
                      }

                    break;

                case 3:
                    do {
                        cout << "Primer numero del grupo (-1 para 00): ";
                        casilla = validarEntero();

                        if (casilla < -1 || casilla > 34) {
                            cout << "Numero invalido. Vuelva a intentarlo en un rango de -1 y 34\n";
                        }
                    } while (casilla < -1 || casilla > 34);

                    if (n == -1) {
                        cout << "GIRA LA RULETA Y CAE EN.............00!!\n";
                    } else {
                        cout << "GIRA LA RULETA Y CAE EN............." << n << "!!\n";
                      }

                    if (casilla == n || casilla + 1 == n || casilla + 2 == n) {
                        cout << "GANASTE!!! HAS GANADO $" << apuesta * 12 << endl;
                        dinero += apuesta * 12;
                    } else {
                        cout << "PERDISTE!!\n";
                      }

                    break;

            case 4:
                do {
                    cout << "Primer numero del grupo (-1 para 00): ";
                    casilla = validarEntero();

                    if (casilla < -1 || casilla > 33) {
                        cout << "Numero invalido. Vuelva a intentarlo en un rango de -1 y 33\n";
                    }
                } while (casilla < -1 || casilla > 33);

                if (n == -1) {
                    cout << "GIRA LA RULETA Y CAE EN.............00!!\n";
                } else {
                    cout << "GIRA LA RULETA Y CAE EN............." << n << "!!\n";
                  }

                if (casilla == n ||
                    casilla + 1 == n ||
                    casilla + 2 == n ||
                    casilla + 3 == n) {
                    cout << "GANASTE!!! HAS GANADO $" << apuesta * 9 << endl;
                    dinero += apuesta * 9;
                } else {
                    cout << "PERDISTE!!\n";
                  }

                break;

            case 5:
                do {
                    cout << "Primer numero del grupo (-1 para 00): ";
                    casilla = validarEntero();

                    if (casilla < -1 || casilla > 32) {
                    cout << "Numero invalido. Vuelva a intentarlo en un rango de -1 y 32\n";
                    }
                } while (casilla < -1 || casilla > 32);

                if (n == -1) {
                    cout << "GIRA LA RULETA Y CAE EN.............00!!\n";
                } else {
                    cout << "GIRA LA RULETA Y CAE EN............." << n << "!!\n";
                  }

                if (casilla == n ||
                    casilla + 1 == n ||
                    casilla + 2 == n ||
                    casilla + 3 == n ||
                    casilla + 4 == n) {
                    cout << "GANASTE!!! HAS GANADO $" << apuesta * 7 << endl;
                    dinero += apuesta * 7;
                } else {
                    cout << "PERDISTE!!\n";
                  }

                break;

            case 6:
                do {
                    cout << "Primer numero de la media docena (-1 para 00): ";
                    casilla = validarEntero();

                    if (casilla < -1 || casilla > 31) {
                        cout << "Numero invalido. Vuelva a intentarlo en un rango de -1 y 31\n";
                    }
                } while (casilla < -1 || casilla > 31);

                if (n == -1) {
                    cout << "GIRA LA RULETA Y CAE EN.............00!!\n";
                } else {
                    cout << "GIRA LA RULETA Y CAE EN............." << n << "!!\n";
                  }

                if (casilla == n ||
                    casilla + 1 == n ||
                    casilla + 2 == n ||
                    casilla + 3 == n ||
                    casilla + 4 == n ||
                    casilla + 5 == n) {
                    cout << "GANASTE!!! HAS GANADO $" << apuesta * 6 << endl;
                    dinero += apuesta * 6;
                } else {
                    cout << "PERDISTE!!\n";
                  }

                break;

            case 7:
                while (casilla < 1 || casilla > 3) {
                    cout << "Escoge(Introducir numero): \n";
                    cout << "1. Primera docena(1-12)\n";
                    cout << "2. Segunda docena (13-24)\n";
                    cout << "3. Tercera docena (25-36)\n";
                    casilla = validarEntero();

                    if (casilla < 1 || casilla > 3) {
                        cout << "Numero invalido. Vuelva a intentarlo en un rango de 1 y 3\n";
                    }
                }

                if (n == -1) {
                    cout << "GIRA LA RULETA Y CAE EN.............00!!\n";
                } else {
                    cout << "GIRA LA RULETA Y CAE EN............." << n << "!!\n";
                  }

                switch (casilla) {
                    case 1:
                        if (n >= 1 && n <= 12) {
                            cout << "GANASTE!!! HAS GANADO $" << apuesta * 3 << endl;
                            dinero += apuesta * 3;
                        } else {
                            cout << "PERDISTE!!\n";
                          }
                        break;

                    case 2:
                        if (n >= 13 && n <= 24) {
                            cout << "GANASTE!!! HAS GANADO $" << apuesta * 3 << endl;
                            dinero += apuesta * 3;
                        } else {
                            cout << "PERDISTE!!\n";
                          }
                        break;

                    case 3:
                        if (n >= 25 && n <= 36) {
                            cout << "GANASTE!!! HAS GANADO $" << apuesta * 3 << endl;
                            dinero += apuesta * 3;
                        } else {
                            cout << "PERDISTE!!\n";
                          }
                        break;

                    default:
                        cout << "ERROR!\n";
                }

                break;

            case 8:
                while (casilla < 1 || casilla > 2) {
                    cout << "Escoge primera (1) o segunda (2) mitad (1-18 / 19-36). Introducir numero.\n";
                    casilla = validarEntero();

                    if (casilla < 1 || casilla > 2) {
                        cout << "Numero invalido. Vuelva a intentarlo en un rango de 1 y 2\n";
                    }
                }

                if (n == -1) {
                    cout << "GIRA LA RULETA Y CAE EN.............00!!\n";
                } else {
                    cout << "GIRA LA RULETA Y CAE EN............." << n << "!!\n";
                  }

                switch (casilla) {
                    case 1:
                        if (n >= 1 && n <= 18) {
                            cout << "GANASTE!!! HAS GANADO $" << apuesta * 2 << endl;
                            dinero += apuesta * 2;
                        } else {
                            cout << "PERDISTE!!\n";
                          }
                        break;

                    case 2:
                        if (n >= 19 && n <= 36) {
                            cout << "GANASTE!!! HAS GANADO $" << apuesta * 2 << endl;
                            dinero += apuesta * 2;
                        } else {
                            cout << "PERDISTE!!\n";
                          }
                        break;

                    default:
                        cout << "ERROR!\n";
            }

            break;

            case 9:
                if (n == -1) {
                    cout << "GIRA LA RULETA Y CAE EN.............00!!\n";
                } else {
                    cout << "GIRA LA RULETA Y CAE EN............." << n << "!!\n";
                  }

                if (n == -1 || n == 0) {
                    cout << "GANASTE!!! HAS GANADO $" << apuesta * 20 << endl;
                    dinero += apuesta * 20;
                } else {
                    cout << "PERDISTE!!\n";
                  }

                break;

            case 10:
                while (casilla < 1 || casilla > 2) {
                    cout << "Rojo(1) o negro(2)? Introducir numero: \n";
                    casilla = validarEntero();

                    if (casilla < 1 || casilla > 2) {
                    cout << "Numero invalido. Vuelva a intentarlo en un rango de 1 y 2\n";
                    }
                }

                if (n == -1) {
                    cout << "GIRA LA RULETA Y CAE EN.............00(verde)!!\n";
                } else {
                    cout << "GIRA LA RULETA Y CAE EN............." << n << "(";

                    switch (colorRuleta(n)) {
                        case 0:
                            cout << "verde";
                            break;
                        case 1:
                            cout << "rojo";
                            break;
                        case 2:
                            cout << "negro";
                            break;
                        default:
                            cout << "ERROR!";
                            break;
                    }

                    cout << ")!!\n";
                  }

                if (casilla == colorRuleta(n)) {
                    cout << "GANASTE!!! HAS GANADO $" << apuesta * 2 << endl;
                    dinero += apuesta * 2;
                } else {
                    cout << "PERDISTE!!\n";
                  }

                break;

            default:
                cout << "ERROR!\n";
            }

        cout << "Dinero actual: $" << dinero << endl;

        stats partida;
        partida.juego = "Ruleta";
        partida.gananciaNeta = dinero - saldoAntes;

        if (partida.gananciaNeta > 0){
            partida.resultado = victoria;
        }
        else if (partida.gananciaNeta < 0){
            partida.resultado = derrota;
        }
        else {
            partida.resultado = empate;
        }

        historial.push_back(partida);

        break;

        }

        case 2:
            cout << "Regresando al menu principal...\n" << endl;
            break;

        default:
            cout << "Opcion invalida. Por favor, elige 1 o 2.\n" << endl;
            break;
    }
    } while (opcionR != 2);
    return 0.0;
}
//Fin del juego Ruleta

// Autor: N/A - Inicializa la semilla aleatoria global y arranca la ejecucion del ICCasino
int main() {
    srand(time(0));
    menu1();

    return 0;
}
