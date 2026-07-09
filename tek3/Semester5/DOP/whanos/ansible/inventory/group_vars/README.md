# Securing `group_vars/all.yml`

### What was done

```
group_vars/all/
├── main.yml                    # Public variables
└── vault.yml                   # Encrypted secrets
```

## Security principles applied

### 1. **Public variables in `main.yml`**

No sensitive data

### 2. **Secrets in `vault.yml`**

Always encrypted with Ansible Vault


## How to use

### Initialize Ansible Vault

```bash
./scripts/setup_vault.sh
```

This will:
1. Create `.vault_password` (local file, gitignored)
2. Encrypt vault.yml

### Edit secrets

```bash
export ANSIBLE_VAULT_PASSWORD_FILE=".vault_password"
EDITOR=nano ansible-vault edit ansible/inventory/group_vars/all/vault.yml
```