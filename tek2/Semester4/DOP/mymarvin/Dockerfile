FROM jenkins/jenkins:latest

# Install Jenkins plugins
COPY plugins.txt /usr/share/jenkins/ref/plugins.txt
RUN jenkins-plugin-cli --plugin-file /usr/share/jenkins/ref/plugins.txt

# Install make and gcc
USER root
RUN apt update && apt install -y make gcc
USER jenkins
