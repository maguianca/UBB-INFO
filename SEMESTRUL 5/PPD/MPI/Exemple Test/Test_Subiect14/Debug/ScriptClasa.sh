#!/bin/bash

# Check if the user provided the number of processes
if [ -z "$1" ]; then
    echo "Usage: $0 <number_of_processes>"
    exit 1
fi

NUM_PROCESSES=$1
NUM_RUNS=10
TOTAL_TIME=0

echo "Running the program $NUM_RUNS times with $NUM_PROCESSES processes..."

# Run the program 10 times and accumulate the total time
for ((i=1; i<=NUM_RUNS; i++))
do
    echo "Run #$i"
    
    # Run the program, capture the entire output, and display it using tee
    OUTPUT=$(mpiexec -n $NUM_PROCESSES ./lab3 | tee /dev/tty)
    
        # Extrage toate liniile "Timp: <numar> ns" si ia MAXIMUL
    RUN_TIME=$(echo "$OUTPUT" \
    | grep -oE 'Timp:\s*[0-9]+\s*ns' \
    | grep -oE '[0-9]+' \
    | awk 'max<$1{max=$1} END{if(NR>0) print max}')

    if [ -n "$RUN_TIME" ]; then
    TOTAL_TIME=$((TOTAL_TIME + RUN_TIME))
    echo "Execution time for run #$i: $RUN_TIME nanoseconds"
    else
    echo "Failed to capture execution time for run #$i"
    fi

    # Ia doar primul status de potrivire (altfel prinzi 4 linii)
    MATCH_STATUS=$(echo "$OUTPUT" | grep -m1 -E "Fisierele corespund|Fisierele nu corespund")

    
    # Print the match status
    if [ -n "$MATCH_STATUS" ]; then
        echo "$MATCH_STATUS"
    else
        echo "Failed to verify the result match status for run #$i"
    fi
done

# Calculate the average time
AVERAGE_TIME=$((TOTAL_TIME / NUM_RUNS))

echo "Average execution time: $AVERAGE_TIME nanoseconds"