#!/bin/bash
set -euo pipefail

# Script rapide pour chiffrer le vault.yml

PROJECT_ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
cd "$PROJECT_ROOT"

VAULT_FILE="ansible/inventory/group_vars/all/vault.yml"
VAULT_PASS_FILE=".vault_password"

log_info() { echo "[INFO] $*"; }
log_error() { echo "[ERROR] $*" >&2; }
log_success() { echo "[SUCCESS] $*"; }

# Vérifier que Ansible est installé
if ! command -v ansible-vault &> /dev/null; then
    log_error "ansible-vault not found. Install with: pip install ansible"
    exit 1
fi

# Vérifier que le fichier existe
if [ ! -f "$VAULT_FILE" ]; then
    log_error "Vault file not found: $VAULT_FILE"
    exit 1
fi

# Vérifier que le fichier n'est pas déjà chiffré
if file "$VAULT_FILE" | grep -q "encrypted"; then
    log_info "Vault file is already encrypted"
    exit 0
fi

log_info "Chiffrer le fichier vault..."
log_info "Entrez un mot de passe fort (min 20 caractères)"
echo

# Chiffrer le fichier
ansible-vault encrypt "$VAULT_FILE"

if [ -f "$VAULT_FILE" ]; then
    log_success "Vault file encrypted successfully!"
    log_info "Location: $VAULT_FILE"
    log_info ""
    log_info "To edit the vault file:"
    log_info "  ansible-vault edit $VAULT_FILE"
    log_info ""
    log_info "To view the vault file:"
    log_info "  ansible-vault view $VAULT_FILE"
else
    log_error "Failed to encrypt vault file"
    exit 1
fi
