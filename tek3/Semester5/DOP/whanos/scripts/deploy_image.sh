#!/bin/bash

GetFolderName() {
    FULLPATH="$1"
    FOLDERNAME=$(dirname "$FULLPATH")
    echo "$FOLDERNAME"
}

GetDockerfileVersion() {
    DOCKERFILEPATH="$1"
    VERSION_LINE=$(echo "$DOCKERFILEPATH" | cut -d'.' -f2)
    echo "$VERSION_LINE"
}

DeployDockerImage() {
    FOLDERNAME="$1"
    SHORTNAME=$(basename "$FOLDERNAME")
    DOCKERFILE_VERSION="$2"
    DOCKERFILE_PATH="$3"

    if [ "$DOCKERFILE_VERSION" != "base" ]; then
        echo "Skipping non-base Dockerfile: $DOCKERFILE_PATH"
        return
    fi
    echo "Deploying Docker image for $SHORTNAME with version $DOCKERFILE_VERSION from $DOCKERFILE_PATH"
    docker build -t "$SHORTNAME"-"$DOCKERFILE_VERSION"-local:latest "$FOLDERNAME" -f "$DOCKERFILE_PATH"
    if [ $? -ne 0 ]; then
        echo "Docker build failed"
        exit 1
    fi
    docker tag "$SHORTNAME"-"$DOCKERFILE_VERSION"-local:latest kaiwinta/"$SHORTNAME"-"$DOCKERFILE_VERSION":latest
    docker push --quiet kaiwinta/"$SHORTNAME"-"$DOCKERFILE_VERSION":latest
}


LoopFolder() {
    FOLDERNAME="$1"
    echo "Entering folder: $FOLDERNAME"
    for item in "$FOLDERNAME"/*; do
        if [ -d "$item" ]; then
            echo "Directory: $item"
            LoopFolder "$item"
        elif [ -f "$item" ]; then
            echo "File: $item"
            FOLDERNAME_ONLY=$(GetFolderName "$item")
            DOCKERFILE_VERSION=$(GetDockerfileVersion "$item")
            DeployDockerImage "$FOLDERNAME_ONLY" "$DOCKERFILE_VERSION" "$item"
        else
            echo "Unknown item: $item"
        fi
    done
}

LoopFolder "images"
