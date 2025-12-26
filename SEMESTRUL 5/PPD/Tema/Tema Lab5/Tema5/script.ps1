
# Preluare parametri
$param1 = $args[0] # type

# Validare tip și număr parametri
if ($param1 -eq "sequential") {
    if ($args.Count -ne 1) {
        Write-Host "Pentru 'sequential' trebuie: sequential"
        exit
    }
} elseif ($param1 -eq "parallel") {
    if ($args.Count -ne 3) {
        Write-Host "Pentru 'parallel' trebuie: parallel <readerThreads> <writerThreads>"
        exit
    }
} else {
    Write-Host "Invalid type. Must be 'sequential' or 'parallel'."
    exit
}

# Dacă e parallel, validăm thread-urile
if ($param1 -eq "parallel") {
    $param3 = [int]$args[1] # reader threads
    $param4 = [int]$args[2] # writer threads

    if ($param3 -lt 1) {
        Write-Host "Invalid number of reader threads. Must be >= 1."
        exit
    }
    if ($param4 -lt 1) {
        Write-Host "Invalid number of writer threads. Must be >= 1."
        exit
    }
}
$suma = 0

for ($i = 0; $i -lt 10; $i++) {
    Write-Host "Run number" ($i+1)

    $output = & .\gradlew run --args="$param1 $param3 $param4" | Out-String

    Write-Host "Full Gradle Output: $output"

    $lines = $output.Split("`n")
    foreach ($line in $lines) {
        $trimmedLine = $line.Trim()
        if ($trimmedLine -match '^\d+(\.\d+)?$') {
            $executionTime = [double]$trimmedLine
            Write-Host "Execution time: $executionTime"
            $suma += $executionTime
            break
        }
    }
}

if ($suma -gt 0) {
    $media = $suma / 10
    Write-Host "Average execution time: $media"

    if (!(Test-Path outJ.csv)) {
        New-Item outJ.csv -ItemType File
        Set-Content outJ.csv 'Type,NOOfReaderThreads,NOOfWriterThreads,Time'

    }

    Add-Content outJ.csv "$param1,$param3,$param4,$media"

    Write-Host "Results written to outJ.csv"
} else {
    Write-Host "No valid execution times to average."
}