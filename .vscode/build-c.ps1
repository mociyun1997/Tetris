param(
    [Parameter(Mandatory = $true)]
    [string]$SourceFile
)

# 团队统一把 MSYS2 装在 C:\msys64；优先锁定 UCRT64 的 gcc，
# 避免 PATH 里残留的 MINGW64 gcc 造成 CRT 混用。找不到时才回退到 PATH。
$ucrt64Bin = 'C:\msys64\ucrt64\bin'
$gcc = Join-Path $ucrt64Bin 'gcc.exe'
if (-not (Test-Path -LiteralPath $gcc)) {
    $fromPath = Get-Command gcc.exe -ErrorAction SilentlyContinue
    if ($fromPath) { $gcc = $fromPath.Source }
}
# gcc 需要同目录的 as/ld/cc1，确保这些工具也能被找到
$env:PATH = "$(Split-Path -Parent $gcc);$env:PATH"
$source = Get-Item -LiteralPath $SourceFile
$outputDirectory = Join-Path $source.DirectoryName 'bin'

$baseName = $source.BaseName
if ([string]::IsNullOrEmpty($baseName)) {
    $baseName = 'program'
}

$sourceFiles = @($source.Name)
$raylibLibraries = @()

New-Item -ItemType Directory -Path $outputDirectory -Force | Out-Null
$outputFile = Join-Path 'bin' ($baseName + '.exe')

$exitCode = 1
Push-Location -LiteralPath $source.DirectoryName
try {
    $easyxBridge = Join-Path $source.DirectoryName 'easyx_bridge.cpp'
    if ($source.Extension -eq '.c' -and (Test-Path -LiteralPath $easyxBridge)) {
        $gxx = Join-Path $ucrt64Bin 'g++.exe'
        if (-not (Test-Path -LiteralPath $gxx)) {
            throw "g++.exe was not found at $gxx"
        }

        $includeDirectory = 'third_party/easyx/include'
        $libraryDirectory = 'third_party/easyx/lib'
        if (-not (Test-Path -LiteralPath (Join-Path $includeDirectory 'easyx.h'))) {
            throw "Bundled EasyX header was not found in $includeDirectory"
        }
        if (-not (Test-Path -LiteralPath (Join-Path $libraryDirectory 'libeasyx.a'))) {
            throw "Bundled EasyX library was not found in $libraryDirectory"
        }

        $cObject = Join-Path 'bin' ($baseName + '.o')
        $bridgeObject = Join-Path 'bin' 'easyx_bridge.o'
        & $gcc -std=c17 -Wall -Wextra -Wpedantic -fdiagnostics-color=always -g -I $includeDirectory -c $source.Name -o $cObject
        if ($LASTEXITCODE -ne 0) {
            $exitCode = $LASTEXITCODE
        }
        else {
            & $gxx -std=c++17 -Wall -Wextra -Wpedantic -fdiagnostics-color=always -g -isystem $includeDirectory -c 'easyx_bridge.cpp' -o $bridgeObject
            if ($LASTEXITCODE -ne 0) {
                $exitCode = $LASTEXITCODE
            }
            else {
                & $gxx $cObject $bridgeObject -L $libraryDirectory -leasyx -lgdi32 -luser32 -lwinmm -o $outputFile
                $exitCode = $LASTEXITCODE
                if ($exitCode -eq 0) {
                    Remove-Item -LiteralPath $cObject, $bridgeObject -Force

                    $debugAlias = Join-Path $env:TEMP 'TetrisAssignment'
                    if ($debugAlias -match '[^\x00-\x7F]') {
                        throw "The TEMP path must be ASCII for GDB debugging: $debugAlias"
                    }

                    $projectPath = (Resolve-Path -LiteralPath $source.DirectoryName).Path.TrimEnd('\')
                    if (Test-Path -LiteralPath $debugAlias) {
                        $aliasItem = Get-Item -LiteralPath $debugAlias
                        $aliasTarget = [string]$aliasItem.Target
                        if ($aliasItem.LinkType -ne 'Junction' -or
                            $aliasTarget.TrimEnd('\') -ine $projectPath) {
                            throw "Cannot create the GDB path alias because this path is already in use: $debugAlias"
                        }
                    }
                    else {
                        New-Item -ItemType Junction -Path $debugAlias -Target $projectPath | Out-Null
                    }
                }
            }
        }
    }
    else {
        $compilerArgs = @('-fdiagnostics-color=always', '-g') + $sourceFiles + @('-o', $outputFile) + $raylibLibraries
        & $gcc @compilerArgs
        $exitCode = $LASTEXITCODE
    }
}
finally {
    Pop-Location
}

exit $exitCode
