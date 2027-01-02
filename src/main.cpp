/*
Simone Castagna - 2186370

Programma principale per la ricerca del minimo di una funzione di due
variabili mediante l'algoritmo della discesa del gradiente.
Gestisce l'acquisizione e la validazione degli input, coordina l'esecuzione
dell'algoritmo e avvia la visualizzazione della superficie e della traiettoria.
*/

#include <iostream>
#include <string>
#include <cmath>
#include <stdexcept>
#include <exception>
#include <cctype>
#include <cstddef>

#include "Types.h"
#include "ParsedFunction.h"
#include "GradientDescent.h"
#include "SurfaceMesh.h"
#include "Viewer.h"


// Dichiarazione delle funzioni ausiliarie

template <typename T>
T readNumber(const std::string& message);

Parameters readParameters();


// Programma principale

int main()
{
    try
    {
        // Lettura dell'espressione matematica inserita dall'utente
        std::string expression;

        std::cout << "Inserire la funzione f(x,y): ";

        if (!std::getline(std::cin, expression))
        {
            throw std::runtime_error(
                "Impossibile leggere l'espressione matematica.");
        }

        if (expression.empty())
        {
            throw std::invalid_argument(
                "La funzione non puo' essere vuota.");
        }

        // Compilazione dell'espressione matematica tramite ExprTk
        ParsedFunction function(expression);

        // Acquisizione dei parametri della discesa e del dominio
        const Parameters params = readParameters();

        // Esecuzione della discesa del gradiente e memorizzazione dei risultati
        const GradientDescent descent{};
        const DescentResult result = descent.run(function, params);

        // Recupero dell'ultimo punto della traiettoria
        const Point& finalPoint = result.path.back();

        // Stampa dei risultati finali della discesa
        std::cout << "\nRisultati della discesa del gradiente\n";

        std::cout << "Numero di aggiornamenti: "
                  << result.iterations << '\n';

        std::cout << "Punto finale: ("
                  << finalPoint.x << ", "
                  << finalPoint.y << ")\n";

        std::cout << "Valore finale della funzione: "
                  << finalPoint.z << '\n';

        // Verifica del motivo di arresto dell'algoritmo
        if (result.converged)
        {
            std::cout << "Soglia sulla norma del gradiente raggiunta.\n";
        }
        else if (result.reachedN)
        {
            std::cout << "Raggiunto il numero massimo di aggiornamenti.\n";
        }
        else
        {
            throw std::runtime_error(
                "Discesa interrotta per la presenza di valori non finiti.");
        }

        // Segnalazione dell'eventuale uscita dal dominio di visualizzazione
        if (result.leftDomain)
        {
            std::cout << "Attenzione: la traiettoria e' visibile solo in parte.\n";
        }

        // Numero di campioni della griglia lungo gli assi x e y
        constexpr std::size_t nx = 101;
        constexpr std::size_t ny = 101;

        // Costruzione della superficie tramite campionamento della funzione
        const SurfaceMesh mesh(function, params.D, nx, ny);

        // Verifica della presenza di triangoli validi nella mesh
        if (mesh.getTriangles().empty())
        {
            throw std::runtime_error(
                "Impossibile costruire una superficie con triangoli validi.");
        }

        // Dimensioni della finestra grafica con rapporto 4:3
        constexpr int windowWidth = 800;
        constexpr int windowHeight = 600;

        // Creazione della finestra e visualizzazione della superficie
        // con la traiettoria della discesa del gradiente
        Viewer viewer(windowWidth, windowHeight);
        viewer.run(mesh, params.D, result.path);
    }
    catch (const std::exception& e)
    {
        std::cerr << "Errore: " << e.what() << '\n';
        return 1;
    }

    return 0;
}


// Definizione delle funzioni ausiliarie

/*
Legge un valore numerico da terminale, verificando la correttezza
dell'estrazione, la presenza di eventuali caratteri non validi
e la finitezza del valore acquisito.

@tparam T Tipo numerico del valore da acquisire.
@param message Messaggio visualizzato all'utente.
@return Valore numerico acquisito di tipo T.
@throw std::runtime_error in caso di fallimento della lettura.
@throw std::invalid_argument in caso di formato numerico non valido
       o di valore non finito.
*/
template <typename T>
T readNumber(const std::string& message)
{
    T value{};

    std::cout << message;
    std::cin >> value;

    if (std::cin.fail())
    {
        throw std::runtime_error("Impossibile leggere il valore numerico.");
    }

    // Controllo di eventuali caratteri residui non validi dopo il numero
    if (!std::cin.eof() && !std::isspace(std::cin.peek()))
    {
        throw std::invalid_argument("Formato numerico non valido.");
    }

    if (!std::isfinite(value))
    {
        throw std::invalid_argument("Il valore deve essere finito.");
    }

    return value;
}


/*
Acquisisce il punto iniziale, i parametri della discesa del gradiente
e gli intervalli del dominio di visualizzazione mediante readNumber().
Verifica il corretto ordinamento degli estremi del dominio.
I controlli sui vincoli dei parametri dell'algoritmo sono effettuati
dal metodo run() della classe GradientDescent.

@return Struttura Parameters contenente i dati acquisiti.
@throw std::runtime_error in caso di errore di lettura.
@throw std::invalid_argument in caso di valori numerici non validi
       o di estremi del dominio non correttamente ordinati.
*/
Parameters readParameters()
{
    Parameters params{};

    // Lettura delle coordinate del punto iniziale
    params.x0 = readNumber<double>("Inserire x0: ");
    params.y0 = readNumber<double>("Inserire y0: ");

    // Lettura dei parametri della discesa del gradiente
    params.a = readNumber<double>("Inserire il passo: ");
    params.soglia = readNumber<double>("Inserire la soglia sulla norma del gradiente: ");
    params.N = readNumber<int>("Inserire il numero massimo di aggiornamenti: ");

    // Lettura degli estremi del dominio di visualizzazione
    params.D.xMin = readNumber<double>("Inserire xMin: ");
    params.D.xMax = readNumber<double>("Inserire xMax: ");
    params.D.yMin = readNumber<double>("Inserire yMin: ");
    params.D.yMax = readNumber<double>("Inserire yMax: ");

    // Verifica dell'ordinamento degli estremi del dominio
    const Domain& d = params.D;

    if (d.xMin >= d.xMax || d.yMin >= d.yMax)
    {
        throw std::invalid_argument(
            "Gli estremi inferiori del dominio devono essere minori di quelli superiori.");
    }

    return params;
}