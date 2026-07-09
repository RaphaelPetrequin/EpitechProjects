#!/bin/bash
set -e

echo "[Whanos] Starting containerization process..."

DOCKER_CONTEXT="/var/jenkins_home/casc_configs"

if [ -f Makefile ]; then
    LANG="c"
elif [ -f app/pom.xml ]; then
    LANG="java"
elif [ -f package.json ]; then
    LANG="javascript"
elif [ -f requirements.txt ]; then
    LANG="python"
elif [ -f app/main.bf ]; then
    LANG="befunge"
else
    echo "[Whanos] ERROR: Unknown language — not Whanos-compatible"
    exit 1
fi
echo "[Whanos] Detected language: ${LANG}"

APP_NAME=$(basename $(pwd))
IMAGE_NAME="whanos-${APP_NAME,,}"

if [ -f Dockerfile ]; then
    echo "[Whanos] Found custom Dockerfile — using it"
    docker build -t ${IMAGE_NAME} .
else
    echo "[Whanos] Using Standalone Whanos image whanos-${LANG}"
    docker build -t ${IMAGE_NAME} -f ${DOCKER_CONTEXT}/images/${LANG}/Dockerfile.standalone .
fi

if [ -f whanos.yml ]; then
    echo "[Whanos] Found whanos.yml — deploying to Kubernetes..."
    ./scripts/deploy.sh whanos.yml
else
    echo "[Whanos] No deployment file — skipping deployment."
fi

echo "[Whanos] Containerization complete!"

echo "[Whanos] Starting local registry publish process..."
docker tag ${IMAGE_NAME} localhost:5000/${IMAGE_NAME}:latest
docker push localhost:5000/${IMAGE_NAME}:latest
echo "[Whanos] Docker image published to local registry as localhost:5000/${IMAGE_NAME}:latest"
