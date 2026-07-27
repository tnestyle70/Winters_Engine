[CmdletBinding()]
param(
    [switch]$Pressure
)

$ErrorActionPreference = "Stop"

$vsWhere = Join-Path ${env:ProgramFiles(x86)} "Microsoft Visual Studio\Installer\vswhere.exe"
if (-not (Test-Path -LiteralPath $vsWhere)) {
    throw "vswhere.exe was not found: $vsWhere"
}

$installationPath = & $vsWhere -latest -products * `
    -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 `
    -property installationPath
if (-not $installationPath) {
    throw "A Visual Studio C++ toolchain was not found."
}

$vsDevCmd = Join-Path $installationPath "Common7\Tools\VsDevCmd.bat"
if (-not (Test-Path -LiteralPath $vsDevCmd)) {
    throw "VsDevCmd.bat was not found: $vsDevCmd"
}

$sourcePath = Join-Path $PSScriptRoot "BasicAttackLab.cpp"
$testFileName = if ($Pressure) { "BasicAttackPressureTests.cpp" } else { "BasicAttackLabTests.cpp" }
$testPath = Join-Path $PSScriptRoot $testFileName
$tempRoot = [System.IO.Path]::GetFullPath($env:TEMP)
$mode = if ($Pressure) { "Pressure" } else { "Base" }
$outputDirectory = Join-Path $tempRoot ("WintersAIOffBasicAttack${mode}_" + [System.Guid]::NewGuid().ToString("N"))
$outputDirectory = [System.IO.Path]::GetFullPath($outputDirectory)

if (-not $outputDirectory.StartsWith($tempRoot, [System.StringComparison]::OrdinalIgnoreCase)) {
    throw "Refusing to use an output directory outside TEMP: $outputDirectory"
}

New-Item -ItemType Directory -Path $outputDirectory | Out-Null
$executablePath = Join-Path $outputDirectory "BasicAttack${mode}Tests.exe"
$compileCommand = (
    '"{0}" -no_logo -arch=x64 -host_arch=x64 >nul && ' +
    'cl.exe /nologo /std:c++20 /utf-8 /EHsc /W4 /WX "{1}" "{2}" /Fe:"{3}"'
) -f $vsDevCmd, $sourcePath, $testPath, $executablePath

$testExitCode = 1
try {
    Push-Location $outputDirectory
    try {
        & $env:ComSpec /d /s /c $compileCommand
        if ($LASTEXITCODE -ne 0) {
            if ($Pressure) {
                throw "BasicAttack pressure compilation failed. After base 11/11, add bool segmentWalkable{true} to AttackContext and implement the Chase policy."
            }
            throw "BasicAttack AI-OFF lab compilation failed with exit code $LASTEXITCODE."
        }

        & $executablePath
        $testExitCode = $LASTEXITCODE
    }
    finally {
        Pop-Location
    }
}
finally {
    if ($outputDirectory.StartsWith($tempRoot, [System.StringComparison]::OrdinalIgnoreCase)) {
        Remove-Item -LiteralPath $outputDirectory -Recurse -Force -ErrorAction SilentlyContinue
    }
}

exit $testExitCode
