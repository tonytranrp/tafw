param(
    [int]$Seconds = 5
)

$ErrorActionPreference = 'Stop'

$repo = Resolve-Path (Join-Path $PSScriptRoot '..\..')
$runs = @(
    @{ Name = 'win32';  Path = Join-Path $repo 'build\windowing\win32_basic_window.exe' },
    @{ Name = 'sdl3';   Path = Join-Path $repo 'build\windowing\sdl3_basic_window.exe' },
    @{ Name = 'glfw';   Path = Join-Path $repo 'build\windowing\glfw_basic_window.exe' },
    @{ Name = 'raylib'; Path = Join-Path $repo 'build\windowing-raylib\raylib_basic_window.exe' }
)

foreach ($run in $runs) {
    if (-not (Test-Path -LiteralPath $run.Path)) {
        throw "Missing $($run.Name) executable: $($run.Path)"
    }

    Write-Output "starting=$($run.Name)"
    $process = Start-Process -FilePath $run.Path -ArgumentList @('--seconds', "$Seconds") -PassThru
    $process.WaitForExit()
    Write-Output "$($run.Name)_visible_exit=$($process.ExitCode)"

    if ($process.ExitCode -ne 0) {
        throw "$($run.Name) exited with code $($process.ExitCode)"
    }

    Start-Sleep -Milliseconds 500
}

