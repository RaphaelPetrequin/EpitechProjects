# Architecture - Whanos Platform

## System Overview

```
           ┌────────────────────┐
           │   Developer Push   │
           │   (Git Repo)       │
           └─────────┬──────────┘
                     │
                     ▼
           ┌────────────────────┐
           │ Jenkins: link-job  │
           │ Polls Git repo     │
           └─────────┬──────────┘
                     │
         Detect repo language:
         ├─ Makefile → C
         ├─ pom.xml → Java
         ├─ package.json → JS
         ├─ requirements.txt → Python
         └─ main.bf → Befunge
                     │
                     ▼
           ┌────────────────────┐
           │ Build Docker image │
           │ (whanos-* base or  │
           │ standalone)        │
           └─────────┬──────────┘
                     │
                     ▼
           ┌────────────────────────┐
           │ Push image to Registry │
           │ (local or Docker Hub)  │
           └─────────┬──────────────┘
                     │
             if whanos.yml exists
                     │
                     ▼
           ┌───────────────────┐
           │ Trigger Ansible   │
           │ Playbook          │
           └─────────┬─────────┘
                     │
           ┌─────────┴───────────────┐
           │                         │
           ▼                         ▼
 ┌───────────────────┐     ┌──────────────────────┐
 │ Provision Servers │     │ Deploy App           │
 │ - Docker/K8s/etc. │     │ - Pull Docker images │
 │ - Networking      │     │ - Apply manifests    │
 └─────────┬─────────┘     └─────────┬────────────┘
           │                         │
           └─────────┬───────────────┘
                     │
                     ▼
       ┌──────────────────────────────┐
       │ Running App in Cluster       │
       │ + Replicas + Services + Ports│
       └──────────────────────────────┘
```

---

## Components

### 1. Jenkins - CI/CD Orchestration

**Responsibilities:**
- Detect pushed repositories
- Analyze project structure (detect language)
- Build Docker images from base templates
- Push images to registry
- Trigger Ansible deployments

**Jobs:**
- `link-project`: Register new repositories
- `Build all base images`: Build base images for all languages
- `whanos-{language}`: Build specific language image
- Downstream jobs: Deploy applications

### 2. Docker Registry - Artifact Storage

**Purpose:**
- Central storage for all built Docker images
- Source of truth for deployments
- Can be local or Docker Hub

**Images:**
- `whanos-python:latest`
- `whanos-java:latest`
- `whanos-javascript:latest`
- `whanos-c:latest`
- `whanos-befunge:latest`

### 3. Ansible - Infrastructure as Code

**Responsibilities:**
- Provision infrastructure (install Docker, tools)
- Deploy applications
- Manage configuration
- Handle secrets securely (Ansible Vault)

**Roles:**
- `provision`: Install prerequisites
- `deploy`: Deploy services
- `jenkins`: Configure Jenkins
- `kubespray`: Setup Kubernetes
- `finalize`: Post-deployment tasks

### 4. Kubernetes (via Kubespray)

**Features:**
- Orchestrate containers at scale
- Automatic failover and recovery
- Load balancing
- Rolling updates

---

## Workflow Details

### Step 1: Repository Detection

Jenkins polls repositories or receives webhooks:
- Checks for Dockerfile or base image markers
- Detects language:
  - `Makefile` → C
  - `pom.xml` → Java
  - `package.json` → JavaScript/TypeScript
  - `requirements.txt` → Python
  - `main.bf` → Befunge

### Step 2: Build Phase

- Select appropriate base image: `whanos-{language}:latest`
- Build application image
- Tag: `{registry}/{username}/{app-name}:{version}`

### Step 3: Push Phase

- Authenticate to registry
- Push image
- Store metadata (version, timestamp, commit hash)

### Step 4: Deployment Decision

If `whanos.yml` exists:
- Parse deployment configuration
- Trigger Ansible playbook
- Deploy to specified environment

---

## Data Flow

```
Git Repository
    ↓ (webhook or poll)
Jenkins
    ├─ Detect Language
    ├─ Build Image
    └─ Push to Registry
        ↓
    Docker Registry
        ↓ (pull)
    Ansible/Kubernetes
        ├─ Configure
        └─ Deploy
            ↓
        Running Application
```

---

## Supported Languages

| Language | Detection | Build Method | Base Image |
|----------|-----------|--------------|------------|
| Python | `requirements.txt` | pip + Dockerfile | Python:3.12-slim |
| Java | `pom.xml` | Maven + Docker | openjdk:17-slim |
| JavaScript | `package.json` | npm + Docker | node:20-alpine |
| C | `Makefile` | gcc + Docker | debian:bookworm-slim |
| Befunge | `main.bf` | Befunge interpreter | Custom |

---

## Configuration Files

| File | Purpose |
|------|---------|
| `ansible/ansible.cfg` | Ansible configuration |
| `ansible/inventory/hosts.ini` | Target hosts |
| `ansible/inventory/group_vars/all/main.yml` | Public variables |
| `ansible/inventory/group_vars/all/vault.yml` | Encrypted secrets |
| `ansible/playbooks/main.yml` | Main deployment playbook |
| `jenkins/casc.yaml` | Jenkins Configuration as Code |
| `jenkins/docker-compose.yml` | Jenkins container setup |
| `images/{lang}/Dockerfile.base` | Base images per language |
