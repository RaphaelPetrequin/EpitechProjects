#!/bin/bash
set -e

GIT_REPO_URL=$1
PROJECT_NAME=$2
PROJECT_PATH="Projects/${PROJECT_NAME}"

echo "[Whanos] Linking project ${PROJECT_NAME} from ${GIT_REPO_URL}..."

# Ensure CLI is downloaded
if [ ! -f /tmp/jenkins-cli.jar ]; then
  echo "[Whanos] Downloading Jenkins CLI..."
  curl -s -o /tmp/jenkins-cli.jar http://localhost:8080/jnlpJars/jenkins-cli.jar
fi

# Use the CLI via Java
java -jar /tmp/jenkins-cli.jar -s http://localhost:8080/ -auth Admin:${JENKINS_ADMIN_PASSWORD:-admin123} create-job "${PROJECT_PATH}" <<EOF
<project>
  <actions/>
  <description>Auto-build and deploy ${PROJECT_NAME}</description>

  <scm class="hudson.plugins.git.GitSCM" plugin="git@4.15.1">
    <configVersion>2</configVersion>
    <userRemoteConfigs>
      <hudson.plugins.git.UserRemoteConfig>
        <url>${GIT_REPO_URL}</url>
        <credentialsId>github-creds</credentialsId>
      </hudson.plugins.git.UserRemoteConfig>
    </userRemoteConfigs>
    <branches>
      <hudson.plugins.git.BranchSpec>
        <name>*/main</name>
      </hudson.plugins.git.BranchSpec>
    </branches>
    <doGenerateSubmoduleConfigurations>false</doGenerateSubmoduleConfigurations>
    <submoduleCfg class="list"/>
    <extensions/>
  </scm>

  <triggers>
    <hudson.triggers.SCMTrigger>
      <spec>* * * * *</spec>
    </hudson.triggers.SCMTrigger>
  </triggers>

  <builders>
    <hudson.tasks.Shell>
      <command>
        echo "[Whanos] Containerizing ${PROJECT_NAME}..."
        bash /var/jenkins_home/casc_configs/scripts/containerize.sh
      </command>
    </hudson.tasks.Shell>
  </builders>
</project>
EOF

echo "[Whanos] Project ${PROJECT_NAME} linked successfully with SCM polling."
