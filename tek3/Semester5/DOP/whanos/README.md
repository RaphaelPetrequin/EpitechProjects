# INFOS

# 🐳 Whanos - Automated Container Deployment Platform

**Automatic Docker image building, deployment, and orchestration for any language.**

---

## Quick Start

```bash
# Clone and setup
git clone <repository> whanos
cd whanos

# Initialize vault for secrets management
export ANSIBLE_VAULT_PASSWORD_FILE=".vault_password"
EDITOR=nano ansible-vault edit ansible/inventory/group_vars/all/vault.yml

# Deploy infrastructure
bash scripts/run_deployment.sh
```

---

## Documentation

All detailed guides are in the `docs/` folder:

| Document | Purpose |
|----------|---------|
| **[ARCHITECTURE.md](docs/ARCHITECTURE.md)** | System design, components, and workflow |
| **[SETUP.md](docs/SETUP.md)** | Installation and initial configuration |
| **[DEPLOYMENT.md](docs/DEPLOYMENT.md)** | Production deployment guide |
| **[VAULT_ENCRYPTION.md](docs/VAULT_ENCRYPTION.md)** | Secrets management with Ansible Vault |
| **[JENKINS_SECURITY.md](docs/JENKINS_SECURITY.md)** | Jenkins configuration and security |

---

## What is Whanos?

Whanos is a **DevOps automation platform** that:

- Detects project language automatically  
- Builds Docker images using base templates  
- Pushes images to a Docker registry  
- Deploys applications using Ansible/Kubernetes  
- Supports: Python, Java, JavaScript, C, Befunge  

---

## How It Works

1. **Developer pushes code** → Git repository
2. **Jenkins detects changes** → Analyzes project structure
3. **Builds Docker image** → Using language-specific base image
4. **Pushes to registry** → Stores for deployment
5. **Deploys with Ansible** → Updates running instances

See [ARCHITECTURE.md](docs/ARCHITECTURE.md) for detailed workflow diagram.

---

## Project Structure

```
whanos/
├── docs/                    # Complete documentation
├── ansible/                 # Infrastructure as Code
│   ├── playbooks/          # Deployment playbooks
│   └── inventory/          # Hosts and variables
├── jenkins/                # Jenkins configuration
├── images/                 # Docker base images (C, Java, Python, JS, Befunge)
├── scripts/                # Helper scripts
└── example_apps/           # Test applications
```

---

## Main Scripts

| Script | Purpose |
|--------|---------|
| `scripts/run_deployment.sh` | Deploy entire infrastructure |
| `scripts/run_jenkins.sh` | Start Jenkins locally |

---

## Security

All sensitive data (passwords, tokens, etc.) is encrypted using **Ansible Vault**.

- Secrets stored in: `ansible/inventory/group_vars/all/vault.yml` (encrypted)
- Password file: `.vault_password` (local, never committed)
- Public config: `ansible/inventory/group_vars/all/main.yml` (committed)

See [VAULT_ENCRYPTION.md](docs/VAULT_ENCRYPTION.md) for details.

---

## Supported Languages

| Language | Detection |
|----------|-----------|
| Python | `requirements.txt` |
| Java | `pom.xml` |
| JavaScript | `package.json` |
| C | `Makefile` |
| Befunge | `main.bf` |

---

## Next Steps

1. **New to Whanos?** → Read [SETUP.md](docs/SETUP.md)
2. **Want to understand the architecture?** → Read [ARCHITECTURE.md](docs/ARCHITECTURE.md)
3. **Ready to deploy?** → Read [DEPLOYMENT.md](docs/DEPLOYMENT.md)
4. **Managing secrets?** → Read [VAULT_ENCRYPTION.md](docs/VAULT_ENCRYPTION.md)

# TODO

## Kubernetes for orchestration (advanced)

Scenario: You want scalable, self-healing deployments.

Steps:

Define Kubernetes manifests (Deployment, Service, ConfigMap, Secret, etc.).

Point the container image to your registry:

image: my-registry.local/whanos/python:latest


Jenkins can trigger kubectl apply -f manifests/ or use helm charts to deploy.

Benefits:

Automatic scaling, rolling updates, health checks.

Declarative configuration via YAML.

Example Deployment:

```yml
apiVersion: apps/v1
kind: Deployment
metadata:
  name: whanos-python
spec:
  replicas: 2
  selector:
    matchLabels:
      app: whanos-python
  template:
    metadata:
      labels:
        app: whanos-python
    spec:
      containers:
      - name: whanos-python
        image: my-registry.local/whanos/python:latest
        ports:
        - containerPort: 8080
```
