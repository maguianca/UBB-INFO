$PValues = @(2,4,8,16)
$Runs = 10
$csvFile = "out_cpp.csv"


$Exe = "C:\PPD\Tema\Tema1\TemaLab1C++\cmake-build-debug-mingw\Dynamic.exe"

$fileName = "C:\PPD\Tema\Tema1\TemaLab1C++\cmake-build-debug-mingw\configuratie_1000054.txt"
if (!(Test-Path $csvFile)) {
    New-Item $csvFile -ItemType File | Out-Null
    Set-Content $csvFile "Categorie,P,Nr rulari,Timp mediu (ns)"
}
if (-not (Test-Path $Exe))     { Write-Error "nu gasesc EXE: $Exe";     return }
if (-not (Test-Path $fileName)){ Write-Error "nu gasesc config: $fileName"; return }
if (-not (Test-Path $fileName)){ Write-Error "nu gasesc config: $fileName"; return }

foreach ($P in $PValues) {
    $sumSec = 0; $sumVert = 0; $sumHoriz = 0; $sumBlock = 0; $sumDelta = 0

    for ($i = 0; $i -lt $Runs; $i++) {
        Write-Host "Rulare $($i+1) cu P=$P..."
        $output = & $Exe $P $fileName 2>&1
        foreach ($line in $output) {
            if ($line -match "Secvential: (\d+\.?\d*)") { $sumSec   += [double]$matches[1] }
            if ($line -match "Vertical: (\d+\.?\d*)")   { $sumVert  += [double]$matches[1] }
            if ($line -match "Horizontal: (\d+\.?\d*)")  { $sumHoriz += [double]$matches[1] }
            if ($line -match "Block: (\d+\.?\d*)")      { $sumBlock += [double]$matches[1] }
            if ($line -match "Delta: (\d+\.?\d*)")      { $sumDelta += [double]$matches[1] }
        }
    }

    $mediaSec   = [math]::Round($sumSec   / $Runs, 2)
    $mediaVert  = [math]::Round($sumVert  / $Runs, 2)
    $mediaHoriz = [math]::Round($sumHoriz / $Runs, 2)
    $mediaBlock = [math]::Round($sumBlock / $Runs, 2)
    $mediaDelta = [math]::Round($sumDelta / $Runs, 2)

    Write-Host "=== P=$P ==="
    Write-Host "Secvential: $mediaSec ns"
    Write-Host "Thread Vertical: $mediaVert ns"
    Write-Host "Thread Orizontal: $mediaHoriz ns"
    Write-Host "Thread Block: $mediaBlock ns"
    Write-Host "Thread Delta: $mediaDelta ns"
    Write-Host ""

    Add-Content $csvFile "Secvential,$P,$Runs,$mediaSec"
    Add-Content $csvFile "Thread Vertical,$P,$Runs,$mediaVert"
    Add-Content $csvFile "Thread Orizontal,$P,$Runs,$mediaHoriz"
    Add-Content $csvFile "Thread Block,$P,$Runs,$mediaBlock"
    Add-Content $csvFile "Thread Delta,$P,$Runs,$mediaDelta"
}
