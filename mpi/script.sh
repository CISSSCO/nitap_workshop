#!/bin/bash

#SBATCH --job-name=mpi
#SBATCH --nodes=10
#SBATCH --ntasks-per-node=40
#SBATCH --partition=cpu
##SBATCH --cpus-per-task=20
#SBATCH --time=00:10:00
#SBATCH --output=logs/%x_%j.out
#SBATCH --error=logs/%x_%j.err

set -e

# Load compiler environment
#module load gcc
module load compiler/openmpi/4.1.5

# Get executable from submit.sh
EXECUTABLE="$1"

if [ -z "$EXECUTABLE" ]; then
    echo "Error: No executable provided."
    exit 1
fi

if [ ! -x "$EXECUTABLE" ]; then
    echo "Error: Executable $EXECUTABLE not found."
    exit 1
fi

# Configure OpenMP
export OMP_NUM_THREADS=$3
#export OMP_PROC_BIND=close
#export OMP_PLACES=cores


# Execute application

mpirun -np $2 "$EXECUTABLE"


echo "Job completed successfully."
