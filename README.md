# Lab 010 — Page Replacement

Simulador de algoritmos de reemplazo de páginas en memoria.  

---

## ¿Qué hace?

Simula cómo el sistema operativo decide qué página sacar de memoria cuando ya está llena.  
Compara tres algoritmos clásicos sobre la misma secuencia de accesos.

| Algoritmo | Estrategia |
|-----------|-----------|
| **FIFO**  | Saca la página que lleva más tiempo en memoria |
| **MIN**   | Saca la página que se va a usar más lejos en el futuro |
| **LRU**   | Saca la página que hace más tiempo no se usa |


---

## Cómo correrlo

```bash
make
make run
```

Para limpiar los archivos compilados:

```bash
make clean
```

---

## Configuración

En `main.c` puedes cambiar:

```c
int n_frames = 3;   // número de frames (N)
int secuencia[] = {7,0,1,2,0,3,0,4,2,3,0,3,2,1,2,0,1,7,0,1};  // secuencia de páginas
```

---

## Ejemplo de salida

```
FIFO (N=3)
step  ref  result  frames        victim
1     7    MISS    [ 7, _, _ ]    -
2     0    MISS    [ 7, 0, _ ]    -
3     1    MISS    [ 7, 0, 1 ]    -
4     2    MISS    [ 2, 0, 1 ]    7
5     0    HIT     [ 2, 0, 1 ]    -
...
Totals: hits=5 misses=15 hit rate=25.00%

============================================
       COMPARISON SUMMARY (N=3)
============================================
Algorithm    Hits     Misses   Hit Rate
--------------------------------------------
FIFO         5        15       25.00%
MIN          11       9        55.00%
LRU          8        12       40.00%
============================================
```

---


## Decisiones de diseño

- **Tie-break**: cuando dos páginas empatan en MIN o LRU, se expulsa la de **menor número de página**.
- **Page ids negativos**: no están permitidos.
- **Extra**: incluye demo de la **Anomalía de Bélady**, donde FIFO con más frames produce más page faults.