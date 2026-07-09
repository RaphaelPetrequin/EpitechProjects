# TODO

## Step 0: Prepare the Environment

- Make sure you have Kubernetes cluster ready: 1 master + 2 worker nodes.
- Install kubectl and configure it to access your cluster.
- Make sure you can apply YAMLs and check pods, services, and nodes.

## Step 1: Monitoring – cAdvisor
Goal: Deploy cAdvisor on all nodes for monitoring.

- File: cadvisor.daemonset.yaml
- Type: DaemonSet (one pod per node)
- Specs:
Namespace: kube-system  
Always restart  
Exposes port 8080  

## Step 2: Databases
We have Redis and PostgreSQL.

### 2.1 PostgreSQL

- Files:
postgres.secret.yaml → POSTGRES_USER and POSTGRES_PASSWORD  
postgres.configmap.yaml → Other env variables (host, port, db)  
postgres.volume.yaml → Persistent volume  
postgres.deployment.yaml → Deployment spec  
postgres.service.yaml → Service for internal access  

- Specs:
Namespace: default  
Not replicated  
Always restarts  
Port 5432  

- Step: Apply all YAMLs in order: secrets → configmap → volume → deployment → service


### 2.2 Redis

- Files:
redis.configmap.yaml → env variables  
redis.deployment.yaml → Deployment spec  
redis.service.yaml → Service for internal access  

- Specs:
Namespace: default  
Not replicated  
Always restarts  
Port 6379  

- Step: Apply YAMLs: configmap → deployment → service

## Step 3: Services
We have Poll, Worker, and Result.

### 3.1 Poll

- Files:
poll.deployment.yaml → Deployment  
poll.service.yaml → Service  
poll.ingress.yaml → Traefik ingress  

- Specs:
Namespace: default  
2 replicas  
Port 80  
Memory limit 128M  
Traefik rule: poll.dop.io  
Env: REDIS_HOST (from ConfigMap)  

### 3.2 Worker

- File: worker.deployment.yaml

- Specs:
Namespace: default  
1 replica (no replication)  
Port not exposed externally  
Memory 256M  
Env: REDIS_HOST + PostgreSQL connection variables (from secret + configmap)  

### 3.3 Result

- Files:
result.deployment.yaml  
result.service.yaml  
result.ingress.yaml  

- Specs:
Namespace: default  
2 replicas  
Port 80  
Memory 128M  
Traefik rule: result.dop.io  
Env: PostgreSQL variables (from secret + configmap)  

## Step 4: Traefik Load Balancer

- Files:
traefik.deployment.yaml  
traefik.rbac.yaml  
traefik.service.yaml  

- Specs:
Namespace: kube-public  
2 replicas  
Exposes port 80 (HTTP proxy) & 8080 (dashboard) inside cluster  
Exposes port 30021 (HTTP proxy) & 30042 (dashboard) on host  
Needs API access authorization  
