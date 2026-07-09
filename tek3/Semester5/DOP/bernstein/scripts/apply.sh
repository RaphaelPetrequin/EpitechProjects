#!/bin/bash
set -e

# Namespace shortcuts
DEFAULT_NS="default"
KUBE_PUBLIC_NS="kube-public"
KUBE_SYSTEM_NS="kube-system"

echo "=== STEP 1: Deploy cAdvisor ==="
kubectl apply -f cadvisor.daemonset.yaml

echo "=== STEP 2: Deploy PostgreSQL ==="
kubectl apply -f postgres.secret.yaml
kubectl apply -f postgres.configmap.yaml
kubectl apply -f postgres.volume.yaml
kubectl apply -f postgres.deployment.yaml
kubectl apply -f postgres.service.yaml

echo "=== STEP 2: Deploy Redis ==="
kubectl apply -f redis.configmap.yaml
kubectl apply -f redis.deployment.yaml
kubectl apply -f redis.service.yaml

echo "=== STEP 3: Deploy Services ==="
kubectl apply -f poll.deployment.yaml
kubectl apply -f worker.deployment.yaml
kubectl apply -f result.deployment.yaml
kubectl apply -f poll.service.yaml
kubectl apply -f result.service.yaml
kubectl apply -f poll.ingress.yaml
kubectl apply -f result.ingress.yaml

echo "=== STEP 4: Deploy Traefik ==="
kubectl apply -f traefik.rbac.yaml
kubectl apply -f traefik.deployment.yaml
kubectl apply -f traefik.service.yaml

# Wait for all pods in default namespace to be ready
echo "=== Waiting for pods to be ready in default namespace ==="
kubectl wait --for=condition=ready pod -l app=postgres -n $DEFAULT_NS --timeout=120s
kubectl wait --for=condition=ready pod -l app=redis -n $DEFAULT_NS --timeout=120s
kubectl wait --for=condition=ready pod -l app=poll -n $DEFAULT_NS --timeout=120s
kubectl wait --for=condition=ready pod -l app=worker -n $DEFAULT_NS --timeout=120s
kubectl wait --for=condition=ready pod -l app=result -n $DEFAULT_NS --timeout=120s

# Wait for Traefik pods
echo "=== Waiting for Traefik pods ==="
kubectl wait --for=condition=ready pod -l app=traefik -n $KUBE_PUBLIC_NS --timeout=120s

# Wait for cAdvisor pods
echo "=== Waiting for cAdvisor pods ==="
kubectl wait --for=condition=ready pod -l app=cadvisor -n $KUBE_SYSTEM_NS --timeout=120s

echo "=== STEP 5: Summary ==="
echo "Pods in default namespace:"
kubectl get pods -n $DEFAULT_NS -o wide

echo "Pods in kube-public namespace:"
kubectl get pods -n $KUBE_PUBLIC_NS -o wide

echo "Pods in kube-system namespace:"
kubectl get pods -n $KUBE_SYSTEM_NS -o wide

echo "Services in default namespace:"
kubectl get svc -n $DEFAULT_NS

echo "Services in kube-public namespace:"
kubectl get svc -n $KUBE_PUBLIC_NS

echo "=== Deployment completed! ==="
echo "Access URLs:"
echo "Poll: http://poll.dop.io:30021"
echo "Result: http://result.dop.io:30021"
echo "Traefik dashboard: http://localhost:30042"
