#!/bin/bash

#SBATCH --job-name=openmp
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --partition=cpu
#SBATCH --cpus-per-task=20
#SBATCH --time=00:10:00
#SBATCH --output=logs/%x_%j.out
#SBATCH --error=logs/%x_%j.err

set -e

# Load compiler environment
#module load gcc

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
export OMP_NUM_THREADS=$2
#export OMP_PROC_BIND=close
#export OMP_PLACES=cores


# Execute application

"$EXECUTABLE"


echo "Job completed successfully."
