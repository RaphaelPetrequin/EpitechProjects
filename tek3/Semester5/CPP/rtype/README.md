# Multiplayer R-Type

**Multiplayer R-Type** is a modern multiplayer multiplayer remake of the classic side-scrolling shoot ’em up game. It supports both **Windows** and **Linux** platforms and provides automated scripts for installation and building.

---

## Windows

### Requirements

* **Chocolatey** package manager: [https://chocolatey.org/](https://chocolatey.org/)
* **Visual Studio 2022** with **Desktop development with C++** workload installed

### Installation & Build

1. Open a terminal (PowerShell, Command Prompt, or Git Bash).
2. Navigate to the project root:

```powershell
cd C:\Path\To\R-Type
```

3. Run the install script:

```powershell
.\scripts\install.ps1 -ProjectRoot "C:\Path\To\R-Type"
```

4. Run the build script:

```powershell
.\scripts\build.ps1 -ProjectRoot "C:\Path\To\R-Type"
```

> Both scripts can be run directly; no Administrator privileges are required, they will be asked by the scripts

If you have problem when connecting to a server on window:

```powershell
.\scripts\setup_ip.ps1
```

This will create a NAT loopback

---

## Linux

### Requirements

* Standard build tools (`gcc`, `make`, `cmake`)
* `git` for cloning repositories
* Root access may be required for installing dependencies

### Installation & Build

1. Open a terminal.
2. Navigate to the project root:

```bash
cd /path/to/R-Type
```

3. Make the install script executable and run it:

```bash
chmod +x ./scripts/install.sh
./scripts/install.sh /path/to/R-Type
```

4. Make the build script executable and run it:

```bash
chmod +x ./scripts/build.sh
./scripts/build.sh /path/to/R-Type
```

> The scripts install dependencies and compile the project automatically.


If you have problem when connecting to a server on linux:

```bash
.\scripts\setup_ip.sh
```

This will create a NAT loopback

---

## Notes

* Ensure all paths are correct and do not include trailing quotes.
* Both Windows and Linux scripts handle dependency installation and project setup automatically.


📖 : [View full technical documentation in Azure Wiki](https://dev.azure.com/titouanpradoura/R-Type/_wiki/wikis/R-Type.wiki/1/Contributing)