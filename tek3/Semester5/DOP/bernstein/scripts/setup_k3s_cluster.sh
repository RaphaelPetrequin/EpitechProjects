#!/bin/bash
set -e

MASTER_NAME="k3s-master"
WORKER1_NAME="k3s-worker1"
WORKER2_NAME="k3s-worker2"

MASTER_IP=""
NODE_TOKEN=""

echo "=== Launching Multipass VMs ==="
multipass launch --name $MASTER_NAME --memory 2G --disk 20G --cpus 2 22.04
multipass launch --name $WORKER1_NAME --memory 2G --disk 20G --cpus 2 22.04
multipass launch --name $WORKER2_NAME --memory 2G --disk 20G --cpus 2 22.04

echo "=== Installing k3s on master ==="
multipass exec $MASTER_NAME -- bash -c "curl -sfL https://get.k3s.io | sh -"

# Get master IP and node token
MASTER_IP=$(multipass info $MASTER_NAME | grep IPv4 | awk '{print $2}')
NODE_TOKEN=$(multipass exec $MASTER_NAME -- sudo cat /var/lib/rancher/k3s/server/node-token)

echo "Master IP: $MASTER_IP"
echo "Node token: $NODE_TOKEN"

echo "=== Installing k3s agent on worker1 ==="
multipass exec $WORKER1_NAME -- bash -c "curl -sfL https://get.k3s.io | K3S_URL=https://$MASTER_IP:6443 K3S_TOKEN=$NODE_TOKEN sh -"

echo "=== Installing k3s agent on worker2 ==="
multipass exec $WORKER2_NAME -- bash -c "curl -sfL https://get.k3s.io | K3S_URL=https://$MASTER_IP:6443 K3S_TOKEN=$NODE_TOKEN sh -"

echo "=== Copying kubeconfig to host ==="
multipass exec $MASTER_NAME -- sudo cat /etc/rancher/k3s/k3s.yaml > kubeconfig.yaml
sed -i "s/127.0.0.1/$MASTER_IP/" kubeconfig.yaml

echo "Export this kubeconfig to use kubectl:"
echo "export KUBECONFIG=$(pwd)/kubeconfig.yaml"

echo "=== Cluster setup complete! ==="
echo "Check nodes with:"
echo "kubectl get nodes"
