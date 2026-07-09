# SETUP - Installation and Initial Configuration

## Prerequisites

- Docker and Docker Compose
- Ansible 2.17.14 or higher
- SSH configured with key authentication
- Git
- Python 3.10+

## Installation Steps

### 1. Clone the Repository

```bash
git clone <repository-url> whanos
cd whanos
```

### 2. Install Ansible

```bash
# Using pip
pip install ansible

# Verify installation
ansible --version
```

### 3. Configure SSH Keys

Ensure you have an SSH key pair:

```bash
# Generate if needed
ssh-keygen -t ed25519 -f ~/.ssh/id_ed25519

# Add to SSH agent
ssh-add ~/.ssh/id_ed25519
```

### 4. Setup Ansible Vault

Initialize Ansible Vault for secrets management:

See [README.md](ansible/inventory/group_vars/README.md) for detailed instructions.

### 5. Run azursetup.sh

```bash
./scripts/azursetup.sh
```

6. Deploy Infrastructure

See [docs/DEPLOYMENT.md](docs/DEPLOYMENT.md) for detailed deployment instructions.
