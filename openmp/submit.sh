#!/bin/bash

set -e

if [ $# -ne 1 ]; then
    echo "Usage: $0 bin/filename"
    exit 1
fi

EXECUTABLE="$1"

if [ ! -x "$EXECUTABLE" ]; then
    echo "Error: Executable $EXECUTABLE not found or not executable."
    exit 1
fi

# Load required compiler environment
#module load gcc

# Submit job to SLURM
sbatch script.sh "$EXECUTABLE"
