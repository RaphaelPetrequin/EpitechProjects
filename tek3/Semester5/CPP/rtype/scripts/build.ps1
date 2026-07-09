param(
    [string]$ProjectRoot
)

function Run-As-Administrator {
    $currentUser = [Security.Principal.WindowsIdentity]::GetCurrent()
    $principal = New-Object Security.Principal.WindowsPrincipal($currentUser)
    if (-not $principal.IsInRole([Security.Principal.WindowsBuiltInRole] "Administrator")) {
        Write-Host "Restarting script as administrator..."
        $args = @(
            "-NoProfile"
            "-ExecutionPolicy"
            "Bypass"
            "-File"
            $PSCommandPath
            "-ProjectRoot"
            $ProjectRoot
        )
        Start-Process powershell.exe -ArgumentList $args -Verb RunAs
        exit
    }
}

function Stop_PSScript {
    if ($env:TF_BUILD -eq "True") {
        Write-Host "Build completed in Azure Pipelines."
        exit 0
    }
    Write-Host "Press any key to close this window..."
    [void][System.Console]::ReadKey($true)
    exit
}

function Build-Project {
    param([string]$RootDir)

    $RootDir = $RootDir.Trim('"')
    if (-not (Test-Path $RootDir)) {
        Write-Host "Error: Project root not found: $RootDir"
        Stop_PSScript
    }

    # Clean previous build artifacts
    Remove-Item -Force -Recurse "$RootDir\build" -ErrorAction SilentlyContinue

    # Clean generated FlatBuffers headers
    Remove-Item -Recurse -Force "$RootDir\network\flatbuffers\include\flatbuffersGenerated\*.h" -ErrorAction SilentlyContinue

    Write-Host "Using project root: $RootDir"
    Set-Location $RootDir

    $BuildDir = Join-Path $RootDir "build"
    Remove-Item -Recurse -Force $BuildDir -ErrorAction SilentlyContinue
    New-Item -ItemType Directory -Path $BuildDir | Out-Null

    $VcpkgToolchain = Join-Path $RootDir "..\vcpkg\scripts\buildsystems\vcpkg.cmake"
    if (-not (Test-Path $VcpkgToolchain)) {
        Write-Host "Error: Toolchain file not found at $VcpkgToolchain"
        Stop_PSScript
    }

    $Config = "Release"

    # Run CMake
    cmake -B $BuildDir -S $RootDir -G "Visual Studio 17 2022" -A x64 -DCMAKE_TOOLCHAIN_FILE="$VcpkgToolchain"
    cmake --build $BuildDir --config $Config -j16

    # Copy DLLs to output directories
    Copy-Item -Path "$RootDir\build\R-TypeGame\$Config\r-type_game.dll" -Destination "$RootDir\r-type_game.dll" -Force
    Copy-Item -Path "$RootDir\build\R-TypeGame\$Config\r-type_game_server.dll" -Destination "$RootDir\r-type_game_server.dll" -Force
    Copy-Item -Path "$RootDir\build\engine\$Config\r-type_engine.dll" -Destination "$RootDir\r-type_engine.dll" -Force
    Copy-Item -Path "$RootDir\build\engine\$Config\r-type_engine_server.dll" -Destination "$RootDir\r-type_engine_server.dll" -Force
    Copy-Item -Path "$RootDir\build\renderer\$Config\r-type_renderer.dll" -Destination "$RootDir\r-type_renderer.dll" -Force
    Copy-Item -Path "$RootDir\build\renderer\$Config\raylib.dll" -Destination "$RootDir\raylib.dll" -Force
    Copy-Item -Path "$RootDir\build\renderer\$Config\glfw3.dll" -Destination "$RootDir\glfw3.dll" -Force
    Copy-Item -Path "$RootDir\build\$Config\r-type_audio_server.dll" -Destination "$RootDir\r-type_audio_server.dll" -Force
    Copy-Item -Path "$RootDir\build\$Config\r-type_audio.dll" -Destination "$RootDir\r-type_audio.dll" -Force

    if ( $Config -eq "Debug" ) {
        Copy-Item -Path "$RootDir\build\client\$Config\zlibd1.dll" -Destination "$RootDir\zlibd1.dll" -Force
        Copy-Item -Path "$RootDir\build\server\$Config\libcurl-d.dll" -Destination "$RootDir\libcurl-d.dll" -Force
    } else {
        Copy-Item -Path "$RootDir\build\client\$Config\zlib1.dll" -Destination "$RootDir\zlib1.dll" -Force
        Copy-Item -Path "$RootDir\build\server\$Config\libcurl.dll" -Destination "$RootDir\libcurl.dll" -Force
    }


    # Copy executables to root directory
    Copy-Item -Path "$RootDir\build\client\$Config\r-type_client.exe" -Destination "$RootDir\r-type_client.exe" -Force
    Copy-Item -Path "$RootDir\build\server\$Config\r-type_server.exe" -Destination "$RootDir\r-type_server.exe" -Force

    Write-Host "Build completed successfully."
    Write-Host "Disable firewall"
    netsh advfirewall firewall add rule name="R-Type" dir=in action=allow protocol=UDP localport=12345
    netsh advfirewall firewall add rule name="R-Type" dir=out action=allow protocol=UDP localport=12345

    Stop_PSScript
}

Run-As-Administrator
Build-Project -RootDir $ProjectRoot
