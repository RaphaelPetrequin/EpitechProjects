#!/bin/bash
set -e

MASTER_NAME="k3s-master"
WORKER1_NAME="k3s-worker1"
WORKER2_NAME="k3s-worker2"

echo "=== Stopping and deleting k3s cluster VMs ==="

# Stop the VMs if they are running
multipass stop $MASTER_NAME $WORKER1_NAME $WORKER2_NAME || true

# Delete the VMs completely
multipass delete $MASTER_NAME $WORKER1_NAME $WORKER2_NAME || true

# Purge them from cache
multipass purge

# Remove local kubeconfig if it exists
rm -f kubeconfig.yaml

echo "✅ All VMs deleted and cluster cleaned up."
