# Base image
FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive
ENV TERM=xterm
ENV RTYPE_HOME=/opt/r-type
ENV VCPKG_ROOT=/opt/vcpkg
ENV PATH=$VCPKG_ROOT:$PATH

# Install system packages
COPY .apt-dependencies /tmp/.apt-dependencies
RUN apt-get update && \
    apt-get install -y apt-utils && \
    xargs -a /tmp/.apt-dependencies apt-get install -y && \
    rm -rf /var/lib/apt/lists/*

# Copy project scripts and vcpkg.json
COPY scripts ${RTYPE_HOME}/scripts
COPY vcpkg.json ${RTYPE_HOME}/vcpkg.json

# Set working directory
WORKDIR ${RTYPE_HOME}

# Install vcpkg
RUN bash ${RTYPE_HOME}/scripts/install.sh

# Make vcpkg writable by all users
RUN chmod -R a+rwX $VCPKG_ROOT

# Install all dependencies from vcpkg manifest
RUN $VCPKG_ROOT/vcpkg install

# Default command
CMD ["/bin/bash"]
