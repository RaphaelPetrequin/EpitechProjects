FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive
ENV TERM=xterm

# Installer dépendances système
COPY .apt-dependencies /tmp/.apt-dependencies
RUN apt-get update && \
    apt-get install -y apt-utils curl gcc g++ make xz-utils && \
    xargs -a /tmp/.apt-dependencies apt-get install -y && \
    rm -rf /var/lib/apt/lists/*

# Install Stack
RUN apt-get update && curl -sSL https://get.haskellstack.org/ | sh


WORKDIR /workspace

# Set default command
CMD ["/bin/bash"]
