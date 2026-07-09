import org.jenkinsci.plugins.scriptsecurity.scripts.ScriptApproval

folder('Tools')
{
    description('Folder for miscellaneous tools.')
}

job('Tools/clone-repository')
{
    parameters
    {
        stringParam('GIT_REPOSITORY_URL', '', 'Git URL of the repository to clone')
    }

    // Clean before build
    wrappers
    {
        preBuildCleanup
        {
            includePattern('**/*')
            deleteDirectories()
        }
    }

    // Clone repo
    steps
    {
        shell("""
            git clone \${GIT_REPOSITORY_URL}
        """)
    }
}

job('Tools/SEED')
{
    parameters
    {
        stringParam('GITHUB_NAME', '', 'GitHub repository owner/repo_name (e.g.: "EpitechIT31000/chocolatine")')
        stringParam('DISPLAY_NAME', '', 'Display name for the job')
    }

    steps
    {
        dsl
        {
            text("""
                job("\${DISPLAY_NAME}")
                {
                    properties
                    {
                        githubProjectUrl("https://github.com/\${GITHUB_NAME}")
                    }

                    scm
                    {
                        git
                        {
                            remote
                            {
                                url("https://github.com/\${GITHUB_NAME}.git")
                            }
                        }
                    }

                    triggers
                    {
                        scm('* * * * *')
                    }

                    wrappers
                    {
                        preBuildCleanup()
                    }

                    steps
                    {
                        shell('make fclean')
                        shell('make')
                        shell('make tests_run')
                        shell('make clean')
                    }
                }
            """)
        }
    }
}

ScriptApproval scriptApproval = ScriptApproval.get()
scriptApproval.pendingScripts.each
{
    scriptApproval.approveScript(it.hash)
}
