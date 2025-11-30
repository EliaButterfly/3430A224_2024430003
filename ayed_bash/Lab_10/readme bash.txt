
```markdown
### Autor

**Nombre:** Elia Ulloa Vásquez
**Asignatura:** Algoritmos y Estructura de Datos  
**Carrera:** Ingeniería Civil en Bioinformática  
**Universidad de Talca - Facultad de Ingeniería**

### Descripción

# Guía de Comandos BASH para el Laboratorio 10
Listado de comandos de la terminal BASH - Secciones 1 a 7.
Para el conteo de los residuos cargados (**LYS, ARG, HIS, GLU, ASP**) para las tres proteínas PDB.

-----
## 1. Comandos de BASH Utilizados

| Comando | Función Principal en el Laboratorio |
| :--- | :--- |
| `pwd` | Muestra el **directorio de trabajo actual**. |
| `cd` | **Cambia de directorio** (ej. entrar a `uniprot_info` o regresar con `cd ..`). |
| `mkdir` | **Crea un nuevo directorio** (ej. `Obtencion_Aminoacidos`). |
| `ls` | **Lista el contenido** de un directorio. |
| `ls -l` | Lista con detalles (permisos, tamaño, **orden alfabético**). |
| `ls -la` | Lista con detalles, **incluyendo archivos ocultos**. |
| `ls -lt` | Lista por **fecha de modificación**. |
| `mv` | **Mueve o renombra** archivos (ej. renombrar ocultos). |
| `rm` | **Elimina** archivos (ej. `borrar.txt`). |
| `cp` | **Copia** archivos (ej. copiar PDBs a una nueva carpeta). |
| `cat` | **Muestra el contenido completo** o **concatena** archivos (ej. `cat *.csv`). |
| `head` | Muestra las **primeras N líneas** de un archivo (para verificación). |
| `tail` | Muestra las **últimas N líneas** de un archivo (para verificación). |
| `grep` | **Busca un patrón de texto** (ej. `GO;`, `NUCLEOTIDE SEQUENCE`, `LYS`, `CA`). |
| `wc -l` | **Cuenta el número de líneas** (`-l`) en una entrada (para conteo de funciones o aminoácidos). |
| `awk` | **Procesa texto y extrae columnas/campos** (fundamental para CSV y delimitadores). |
| `history` | Muestra la lista de comandos ejecutados (usado para generar `mis_comandos.txt`). |
| **`>`** | **Redirecciona la salida** a un archivo, **sobreescribiendo** el contenido. | `grep "GO;" archivo.txt > GO.csv` |
| **`|`** | **Encadena comandos** (*Piping*). La salida del primero es la entrada del segundo. | `grep "LYS" archivo.pdb | grep "CA" | wc -l` |
| **`awk -F ';'`** | Define el **punto y coma** como delimitador de campo para `awk`. | `awk -F ';' '{print $NF}'` |
| **`awk '{print $NF}'`** | Imprime el **último campo** (`$NF`) de cada línea (usado para la Función Biológica). | `awk '{print $NF}' GO.csv > Funciones.csv` |
---

###########

---## 2. Uso y Ejecución del Script### 

El script automatiza:
1.  La preparación del directorio de trabajo.
2.  El conteo de los **cinco aminoácidos cargados** (LYS, ARG, HIS, GLU, ASP) en tres estructuras proteicas (`HEM_A.pdb`, `GFP_A.pdb`, `ACE2_A.pdb`).
3.  La consolidación de todos los resultados en un único archivo CSV para la entrega final.


Debe estar ubicado en el directorio principal **`Lab_10/`** antes de ejecutar el script.

### Ejecución
1.  **Dar permisos de ejecución:**
    ```bash
    chmod +x conteo_residuos.sh
    ```
2.  **Ejecutar el script:**
    ```bash
    ./lab_10_completo.sh
    ```


### Salida
El script crea el subdirectorio `Obtencion_Aminoacidos/` y genera el archivo **`residuos_cargados_final.csv`** dentro de él, que es la tabla consolidada final.
---

## Comandos Usados 
| Comando BASH | Función del Comando |
| :--- | :--- |

| `mkdir -p Obtencion_Aminoacidos` | Crea el directorio de trabajo para el conteo de aminoácidos, asegurándose de que exista. |

| `cp *.pdb Obtencion_Aminoacidos/` | Copia los tres archivos de proteína PDB |

| `cd Obtencion_Aminoacidos` | Cambia el directorio de trabajo para ejecutar los análisis. |

| `grep "LYS" HEM_A.pdb > HEM_A-LYS.pdb` | **Filtro Inicial:** Filtra todas las líneas con el residuo **LYS** del archivo PDB y las guarda en un archivo temporal. |

| `X1=$(grep "CA" HEM_A-LYS.pdb | wc -l | awk '{print $1}')` | **Lógica Clave:** Realiza el conteo preciso (filtrando solo por el **Carbono Alfa (CA)**, contando las líneas con `wc -l` y limpiando el número con `awk`) para obtener el valor numérico. |

| `echo "aas;HEM;GFP;ACE2" > LYS_X_values.csv` | Genera el archivo intermedio con los conteos de Lisina (LYS) (`X1, X2, X3`)|

| `RESIDUOS=("LYS" "ARG" "HIS" "GLU" "ASP")` `PROTEINAS=("HEM_A.pdb" "GFP_A.pdb" "ACE2_A.pdb")
` | **Definición de Arrays:** Define las listas de los 5 residuos cargados y los 3 archivos PDB para la automatización. |

| `for RESIDUO in ...; do` `for PROTEINA in ...; do`|**Bucles For:** Estructura que repite el proceso de conteo 15 veces (5 residuos x 3 proteínas) |

| `echo "aas;HEM;GFP;ACE2" > "${OUTPUT_FILE}"` | **Encabezado Final:** Crea el archivo **`residuos_cargados_final.csv`** y escribe el encabezado de la tabla consolidada, usando redirección simple (`>`). |

| `echo "${LINEA_CSV}" >> "${OUTPUT_FILE}"` | **Escritura Final:** Escribe la fila de conteo completa (ej. `ARG;Y1;Y2;Y3`) al archivo CSV final, usando redirección de adición (`>>`). |
