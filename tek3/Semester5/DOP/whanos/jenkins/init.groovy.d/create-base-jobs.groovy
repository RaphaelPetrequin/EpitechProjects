import jenkins.model.*
import hudson.model.*

def jenkins = Jenkins.instance
def baseFolderName = "Whanos base images"
def baseFolder = jenkins.getItem(baseFolderName)

// Create Whanos base images folder
if (baseFolder == null) {
    println "[Whanos] Creating folder '${baseFolderName}'..."
    baseFolder = jenkins.createProject(hudson.model.Folder, baseFolderName)
} else {
    println "[Whanos] Folder '${baseFolderName}' already exists."
}

// List supported images
def languages = ["c", "java", "javascript", "python", "befunge"]

// Create jobs for each supported language
languages.each { lang ->
    def jobName = "whanos-${lang}"
    def job = baseFolder.getItem(jobName)
    if (job == null) {
        job = new FreeStyleProject(baseFolder, jobName)
        println "[Whanos] Created job for ${lang}"
    } else {
        println "[Whanos] Updating job for ${lang}"
        job.buildersList.clear() // remove old shell commands
    }

    def shellCommand = "docker build -t whanos-${lang} -f /var/jenkins_home/casc_configs/images/${lang}/Dockerfile.base /var/jenkins_home/casc_configs/images"
    job.buildersList.add(new hudson.tasks.Shell(shellCommand))
    job.save()
}

// Create a job to build all base images
def buildAllJobName = "Build all base images"
def buildAllJob = baseFolder.getItem(buildAllJobName)

if (buildAllJob == null) {
    println "[Whanos] Creating 'Build all base images' job..."

    def job = new FreeStyleProject(baseFolder, buildAllJobName)
    job.description = "Triggers all Whanos base image build jobs"

    // Generate shell that sequentially triggers all jobs
    def triggerScript = new StringBuilder()
    languages.each { lang ->
        triggerScript.append("""
            echo "[Whanos] Triggering build for ${lang}..."
            java -jar /tmp/jenkins-cli.jar -s http://localhost:8080/ -auth Admin:${System.getenv('JENKINS_ADMIN_PASSWORD') ?: 'admin123'} build "${baseFolderName}/whanos-${lang}" || echo "[Whanos] Failed to trigger ${lang}"
        """.stripIndent())
    }

    job.buildersList.add(new hudson.tasks.Shell(triggerScript.toString()))
    job.save()
    println "[Whanos] 'Build all base images' job created."
} else {
    println "[Whanos] 'Build all base images' job already exists."
}

// Save Jenkins state
jenkins.save()
println "[Whanos] All base image jobs configured successfully."
