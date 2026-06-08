# Structura proiectului

## include/

Conține fișierele header utilizate pentru definirea principalelor structuri și clase.

### Body.h

Definește structura unui corp din simularea N-Body.

Conține:
- masa corpului;
- poziția în spațiul 3D;
- viteza pe cele trei axe.

### Simulation.h

Definește interfața clasei utilizate pentru simularea N-Body.

Include metode pentru:
- calculul interacțiunilor gravitaționale;
- actualizarea pozițiilor și vitezelor;
- calculul energiei sistemului.


## src/

Conține implementarea aplicației.

Fișiere principale:

### main.cpp

Varianta secvențială a simulării N-Body.

Include:
- inițializarea sistemului;
- rularea simulării fără paralelizare;
- salvarea rezultatelor utilizate pentru validare.

### Simulation.cpp

Conține implementarea logicii principale a simulării.

Include:
- calculul forțelor gravitaționale dintre corpuri;
- metoda de integrare Leapfrog;
- calculul energiei totale;
- funcții pentru salvarea rezultatelor.


### main_mpi.cpp

Implementarea paralelă folosind MPI.

Include:
- distribuirea corpurilor între procese folosind `MPI_Scatterv`;
- sincronizarea informațiilor globale folosind `MPI_Allgatherv`;
- calculul paralel al forțelor;
- agregarea energiei folosind `MPI_Reduce`;
- măsurarea timpului de execuție pentru experimentele de performanță.


### main_mpi_ring.cpp

Implementarea variantei Ring-pass.

Include:
- comunicarea între procese vecine folosind `MPI_Sendrecv`;
- transmiterea progresivă a informațiilor despre corpuri;
- compararea cu varianta bazată pe `MPI_Allgatherv`.


## scripts/

Conține scripturile utilizate pentru generarea și analiza rezultatelor.

Fișiere principale:

### compare_seq_mpi.py

Compară rezultatele finale ale implementării secvențiale și MPI și calculează eroarea absolută maximă.

### compare_allgather_ring.py

Verifică dacă varianta Ring-pass produce aceleași rezultate numerice ca implementarea MPI inițială.

### plot_strong_scaling.py

Generează graficele pentru:
- speedup;
- eficiența strong scaling.

### plot_weak_scaling.py

Generează graficele pentru:
- timpul de execuție;
- eficiența weak scaling.

### plot_compare_methods.py

Generează graficele pentru comparația dintre:
- MPI_Allgatherv;
- Ring-pass.


## results/

Conține rezultatele obținute în urma experimentelor.

### physics/

Rezultate pentru verificarea comportamentului simulării:
- traiectorii;
- evoluția energiei;
- eroarea relativă a energiei.

### validation/

Rezultatele folosite pentru validarea numerică:
- implementare secvențială vs MPI;
- MPI_Allgatherv vs Ring-pass.

### scaling/

Rezultatele experimentelor de performanță:
- strong scaling;
- weak scaling;
- speedup;
- eficiență.

### communication/

Rezultatele comparației dintre strategiile de comunicare MPI.

# Compilare și rulare

## Cerințe

Pentru compilarea și rularea proiectului sunt necesare:

- compilator C++ cu suport pentru C++17;
- CMake;
- Open MPI;
- Python 3 (pentru rularea scripturilor de analiză).

Versiunile utilizate pentru testare:

- Open MPI 4.1.6;
- sistem de operare Linux.


## Compilare proiect

Din directorul principal al proiectului:

```bash
mkdir build
cd build
cmake ..
make
```

În urma compilării sunt generate executabilele:

- `nbody_seq` - implementarea secvențială;
- `nbody_mpi` - implementarea paralelă MPI cu MPI_Allgatherv;
- `nbody_mpi_ring` - implementarea MPI folosind metoda Ring-pass.


# Rulare aplicații

## Implementare secvențială

Din directorul `build`:

```bash
./nbody_seq
```

Aceasta rulează simularea secvențială și generează rezultatele folosite pentru validarea comportamentului fizic.


## Implementare MPI cu MPI_Allgatherv

Format general:

```bash
mpirun -np <numar_procese> ./nbody_mpi <numar_corpuri>
```

Exemplu:

```bash
mpirun -np 4 ./nbody_mpi 5000
```

unde:

- `numar_procese` reprezintă numărul de procese MPI utilizate;
- `numar_corpuri` reprezintă dimensiunea sistemului simulat.


## Implementare MPI Ring-pass

Format general:

```bash
mpirun -np <numar_procese> ./nbody_mpi_ring <numar_corpuri>
```

Exemplu:

```bash
mpirun -np 4 ./nbody_mpi_ring 5000
```


## Rulare cu mai multe procese decât nuclee disponibile

Pentru teste care folosesc mai multe procese MPI decât numărul de nuclee CPU disponibile, Open MPI necesită opțiunea:

```bash
--oversubscribe
```

Exemplu:

```bash
mpirun --oversubscribe -np 16 ./nbody_mpi 10000
```


# Generarea rezultatelor

Scripturile pentru analiză se află în directorul:

```text
scripts/
```

Acestea se rulează folosind:

```bash
python3 nume_script.py
```

Exemplu:

```bash
python3 plot_strong_scaling.py
```

Graficele și fișierele CSV generate sunt salvate în directorul:

```text
results/
```