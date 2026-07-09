# Base Jenkins image
FROM jenkins/jenkins:lts

# -----------------------------
# 1. Install plugins
# -----------------------------
COPY plugins.txt /usr/share/jenkins/ref/plugins.txt
RUN jenkins-plugin-cli --plugin-file /usr/share/jenkins/ref/plugins.txt

# -----------------------------
# 2. Switch to root to install tools
# -----------------------------
USER root

# Install build tools and Docker CLI
RUN apt-get update && \
    apt-get install -y make gcc docker.io python3-pip && \
    rm -rf /var/lib/apt/lists/*

# -----------------------------
# 3. Dynamically match host Docker GID
# -----------------------------
# Pass the host Docker GID from .env
ARG DOCKER_GID

# Modify the docker group inside the container and add jenkins user
RUN groupmod -g ${DOCKER_GID} docker && \
    usermod -aG docker jenkins

# -----------------------------
# 4. Switch back to Jenkins user
# -----------------------------
USER jenkins
