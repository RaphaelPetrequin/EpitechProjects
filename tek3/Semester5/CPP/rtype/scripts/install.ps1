param(
    [string]$ProjectRoot = $(throw "You must specify -ProjectRoot")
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

function Windows-Install {
    param([string]$RootDir)

    Write-Host "Installing dependencies with Chocolatey..."

    $RootDir = $RootDir.Trim('"')
    if (-not (Test-Path $RootDir)) {
        Write-Host "Error: Project root not found: $RootDir"
        Stop_PSScript
    }
    # Install packages from .choco-dependencies
    if (Test-Path "$RootDir\.choco-dependencies") {
        Get-Content "$RootDir\.choco-dependencies" | ForEach-Object {
            Write-Host "Installing package $_"
            choco install $_ -y
        }
    } else {
        Write-Warning ".choco-dependencies file not found in $RootDir"
    }

    # Clone vcpkg
    $ParentDir = Split-Path $RootDir -Parent
    Set-Location $ParentDir

    if (-Not (Test-Path "vcpkg")) {
        Write-Host "Cloning vcpkg..."
        git clone https://github.com/microsoft/vcpkg.git
    }

    Set-Location "vcpkg"

    # Bootstrap vcpkg
    Write-Host "Bootstrapping vcpkg..."
    & .\bootstrap-vcpkg.bat
    & .\vcpkg integrate install

    Write-Host "Dependencies installed."

    # Return to project directory
    Set-Location $RootDir

    Write-Host "Setting up Public IP and NAT loopback..."

    Stop_PSScript
}

Run-As-Administrator
Windows-Install -RootDir $ProjectRoot
