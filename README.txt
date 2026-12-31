# Progetto Finale - discesa del gradiente

#componenti : gruppo casuale 6
-Emma De Marchi    2137423
-Nicolo Volpato    2145544
-Simone Castagna   matricola

## Descrizione generale
Il progetto consiste nello sviluppo di un software in c++ per la ricerca del minimo di una funzione matematica 
di due variabili attraverso l'implementazione dell'algoritmo di discesa del gradiente. Rispetto al progetto 
intermedio, questo permette all'utente di inserire direttamente da terminale una qualsiasi funzione in 2 variabili
e il software deve interpretarla calcolarne la discesa del gradiente e mostrarlo graficamente (tridimensionalmente)
attraverso l'utilizzo della libreria OpenGL.


## Compilazione ed esecuzione


## 1. Parsing della funzione

### Scopo
Ricevere come stringa una funzione f(x, y) fornita da riga di comando, compilarla a runtime e valutarla insieme
alle derivate parziali nelle variabili x e y, nei punti richiesti dall'algoritmo.
### Classi e file
'ParsedFunction.h' e 'ParsedFunction.cpp': definiscono e implementano la classe ParsedFunction che, tramite ExprTk,
compilano e valutano l'espressione in input 'f(x, y)' e le derivate parziali 'partialDX' e 'partialDY'.
### Scelte progettuali
1. Utilizzo di 'ExprTk': registrazione delle variabili 'x' e 'y' e delle costanti in 'symbolTable'.
   Lancia std::runtime_error in caso di errore di compilazione dell'espressione fornita.
2. Stima delle derivate numeriche: viene usato il passo 'h = 1e-5'.
3. Copia e assegnamento disattivati: costruttore di copia e 'operator=' contrassegnati con '= delete'
   per evitare il generarsi di dangling pointer.

## 2. Discesa del gradiente

### Scopo
Eseguire l'algoritmo di discesa del gradiente a passo costante su una 'ParsedFunction'. Viene restituito
il risultato di questo algoritmo attraverso un oggetto di tipo 'DescentResult' (definito in 'Types.h').
### Classi e file
1. 'Types.h': definisce le strutture utili alla registrazione e al funzionamento dell'algoritmo ('Domain',
   'Point', 'Parameters' e 'DescentResult').
2. 'GradientDescent.h' e 'GradientDescent.cpp': dichiarano e implementano la funzione 'GradientDescent::run(...)'
### Scelte progettuali
1. Eccezioni: vengono lanciate std::invalid_argument e std::runtime_error nel caso in cui si avessero
   parametri o punto di inizio in uno stato non valido.
2. 'std::isfinite()': interrompe l'algoritmo nel caso in cui si dovessero verificare 'NaN' oppure 'inf'.
3. 'leftDomain': l'eventuale uscita dal dominio 'D' non blocca l'algoritmo.

## 3. Visualizzazione grafica (OpenGL)

### Scopo

### Classi e file

### Scelte progettuali
