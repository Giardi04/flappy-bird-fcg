# Flappy Bird

Progetto 2D di Fondamenti di Computer Grafica di Alessio Giardina (6287919)
L'obiettivo del gioco è passare in mezzo ai tubi verdi con il personaggio senza scontrarli, contrastando la gravità attraverso dei salti ripetuti (vedere sotto i comandi)

## Come compilare (Build)
Aprire il terminale nella cartella root del progetto e lanciare i seguenti comandi:

```bash
cmake -B build -D CMAKE_BUILD_TYPE=Release
cmake --build build
```

##  Come eseguire
Una volta terminata la compilazione, i file eseguibili di tutte le tappe si troveranno all'interno della cartella `build`. 

Aprire il terminale e lanciare:
1. `cd build`
2. `./TappaN` (su Mac/Linux) oppure `.\TappaN.exe` (su Windows). Dove N è il numero di tappa (che va da 1 a 11)

## Comandi
A partire dalla Tappa 4 è possibile interagire con il gioco, in particolare:
- In Tappa4 si può far saltare il personaggio premendo barra spaziatrice
- A partire dalla Tappa10 è presente un menu, con il quale si può interagire attraverso il click dei pulsanti col tasto sinistro del mouse. Sempre a partire da questa tappa è ora possibile far saltare il personaggio anche con il click sinistro del mouse.