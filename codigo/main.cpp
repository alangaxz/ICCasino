// Inicio del juego Bacará.
    double Bacara() {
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

        int OpcionBacara = 0;

        do {
            cout << "---------- BACARA ----------";
            cout << endl << endl;
            cout << "1. Empezar\n";
            cout << "2. Regresar\n" << endl;
            cin >> OpcionBacara;

    switch (OpcionBacara) {

    case 1: {

        do {
            cout << "----- TIPO DE APUESTA -----";
            cout << endl;
            cout << "1. Jugador\n";
            cout << "2. Banca\n";
            cout << "3. Empate\n" << endl;
            cin >> TipoApuesta;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                TipoApuesta = 0;
            }
            if (TipoApuesta < 1 || TipoApuesta > 3) {
                cout << "Opcion invalida. Vuelva a intentarlo.\n.";

            }

        } while (TipoApuesta < 1 || TipoApuesta > 3);

        Apuesta = dineroApuesta();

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

        cout << "----- PUNTAJE DE LA BANCA -----";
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

        cout << "Saldo disponible: MXN $" << dinero << endl;

        break;
    }

    case 2:

        cout << "Regresando al menu principal..." << endl;
        break;

    default:
        cout << "Opcion invalida. Vuelva a intentarlo.\n";
        break;

    }

    } while (OpcionBacara != 2);

    return 0.0;
}
//Fin del juego Bacará.
