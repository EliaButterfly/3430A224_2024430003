#!/bin/bash

# ==========================================================
# Script de Automatización Lab 10: Conteo de Aminoácidos
# ==========================================================

# 8. Generación de scripts en bash. 

# Cree una carpeta que se llame Obtencion_Aminoacidos y copie dentro de ella todos los archivos *.pdb.
mkdir -p Obtencion_Aminoacidos
cp *.pdb Obtencion_Aminoacidos/

# Entre a la carpeta recién creada.
cd Obtencion_Aminoacidos

# ----------------------------------------------------------
# 8.4 - 8.10: CONTEO DE LISINA (LYS) Y ALMACENAMIENTO DE X1, X2, X3
# ----------------------------------------------------------

# Guardo en un archivo llamado HEM_A-LYS.pdb todos los residuos de LYS correspondientes al archivo HEM_A.pdb.
grep "LYS" HEM_A.pdb > HEM_A-LYS.pdb
# ¿Cuántos residuos de ese tipo están contenidos en el archivo?. HINT: Utilice CA para el filtrado. (Valor X1)
X1=$(grep "CA" HEM_A-LYS.pdb | wc -l | awk '{print $1}')

# Guardo en un archivo llamado GFP_A-LYS.pdb todos los residuos de LYS correspondientes al archivo GFP_A.pdb.
grep "LYS" GFP_A.pdb > GFP_A-LYS.pdb
# ¿Cuántos residuos de ese tipo están contenidos en el archivo?. (Valor X2)
X2=$(grep "CA" GFP_A-LYS.pdb | wc -l | awk '{print $1}')

# Guardo en un archivo llamado ACE2_A-LYS.pdb todos los residuos de LYS correspondientes al archivo ACE2_A.pdb.
grep "LYS" ACE2_A.pdb > ACE2_A-LYS.pdb
# ¿Cuántos residuos de ese tipo están contenidos en el archivo?. (Valor X3)
X3=$(grep "CA" ACE2_A-LYS.pdb | wc -l | awk '{print $1}')


# Utilizando cualquier editor de texto cree el siguiente archivo. Los valores X1, X2 y X3 corresponden a la cantidad de LYS por cada archivo PDB.
# (El script crea este archivo intermedio para cumplir con la instrucción)
echo "aas;HEM;GFP;ACE2" > LYS_X_values.csv
echo "LYS;${X1};${X2};${X3}" >> LYS_X_values.csv

# ----------------------------------------------------------
# 8.11 - 8.13: OBTENCIÓN DE CONTEO DE RESIDUOS CARGADOS 
# Y GENERACIÓN DEL ARCHIVO CONSOLIDADO 
# ----------------------------------------------------------

# Obtenga en archivos separados delimitados por ";". en formato csv el recuento de residuos cargados correspondientes por cada proteína de trabajo. 

RESIDUOS=("LYS" "ARG" "HIS" "GLU" "ASP")
PROTEINAS=("HEM_A.pdb" "GFP_A.pdb" "ACE2_A.pdb")

# Inicia el archivo CSV consolidado con el encabezado de las 3 proteínas
OUTPUT_FILE="residuos_cargados_final.csv"
echo "aas;HEM;GFP;ACE2" > "${OUTPUT_FILE}"

# Itera sobre cada residuo (LYS, ARG, HIS, GLU, ASP)
for RESIDUO in "${RESIDUOS[@]}"; do
    LINEA_CSV="${RESIDUO}" # Inicia la línea con el nombre del residuo

    # Itera sobre cada proteína (HEM, GFP, ACE2)
    for PROTEINA in "${PROTEINAS[@]}"; do
        # Ejecuta el conteo utilizando la lógica CA y guarda el número limpio
        CONTEO=$(grep "${RESIDUO}" "${PROTEINA}" | grep "CA" | wc -l | awk '{print $1}')

        # Añade el conteo a la línea CSV (formato: ;CONTEO)
        LINEA_CSV="${LINEA_CSV};${CONTEO}"
    done

    # Escribe la línea completa (ej: LYS;11;19;34) al archivo CSV final
    echo "${LINEA_CSV}" >> "${OUTPUT_FILE}"
done

echo "Script Finalizado. Se generó el archivo consolidado: ${OUTPUT_FILE}."

