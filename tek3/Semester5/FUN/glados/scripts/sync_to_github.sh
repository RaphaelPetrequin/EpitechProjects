#!/bin/bash
CURR_DIR=$(pwd)

AZURE_REPO_SSH="git@ssh.dev.azure.com:v3/titouanpradoura/GLaDOS/GLaDOS"
AZURE_WIKI_SSH="git@ssh.dev.azure.com:v3/titouanpradoura/GLaDOS/GLaDOS.wiki"
AZURE_LINTER_SSH="git@ssh.dev.azure.com:v3/titouanpradoura/GLaDOS.Linter/GLaDOS.Linter"
AZURE_ICONTHEME_SSH="git@ssh.dev.azure.com:v3/titouanpradoura/GLaDOS.IconTheme/GLaDOS.IconTheme"
AZURE_UWU_EXAMPLES_SSH="git@ssh.dev.azure.com:v3/titouanpradoura/GLaDOS.Uwu/GLaDOS.Uwu"

GITHUB_REPO_SSH="git@github.com:EpitechPGE3-2025/G-FUN-500-STG-5-2-glados-4.git"

TMP_WIKI="temp_wiki_repo"
TMP_GITHUB="temp_github_repo"
TMP_AZURE="temp_azure_repo"
TMP_ICONTHEME="temp_icontheme_repo"
TMP_LINTER="temp_linter_repo"
TMP_UWU_EXAMPLES="temp_uwu_examples_repo"

cd 
set -e

echo "Syncing main repository..."
# Clone Azure repo (mirror = all refs, tags, branches)
git clone --mirror $AZURE_REPO_SSH $TMP_AZURE
cd $TMP_AZURE

# Add GitHub as target
git remote add target $GITHUB_REPO_SSH

# Push Azure master → GitHub main (note: refs/heads/master, not refs/remotes/origin/master)
if git show-ref --verify --quiet refs/heads/master; then
    git push --force target refs/heads/master:refs/heads/main
fi

# Push all other branches except master
for branch in $(git for-each-ref --format='%(refname:short)' refs/heads/ | grep -v '^master$'); do
    git push --force target "refs/heads/$branch:refs/heads/$branch"
done
echo "Pushed all branches."


echo "Pushing tags..."
# Push all tags
git push --force target --tags
echo "Pushed all tags."

echo "Removing temporary repository..."
cd ..
rm -rf $TMP_AZURE
echo "Temporary repository removed."

git clone $GITHUB_REPO_SSH $TMP_GITHUB

function sync_subrepo {
    local SUBREPO_SSH=$1
    local TMP_SUBREPO=$2
    local SUBFOLDER=$3

    echo "Syncing $SUBFOLDER repository..."
    git clone "$SUBREPO_SSH" "$TMP_SUBREPO"
    cd "$TMP_GITHUB"

    rm -rf "$SUBFOLDER"
    mkdir "$SUBFOLDER"

    cp -R ../"$TMP_SUBREPO"/* "$SUBFOLDER"/

    git add "$SUBFOLDER"
    git commit -m "Add Azure $SUBFOLDER into project root ($SUBFOLDER folder)"
    git push

    cd ..
    rm -rf "$TMP_SUBREPO"
    echo "$SUBFOLDER repository synced."
}

sync_subrepo "$AZURE_LINTER_SSH" "$TMP_LINTER" "GLaDOS.Linter"
sync_subrepo "$AZURE_ICONTHEME_SSH" "$TMP_ICONTHEME" "GLaDOS.IconTheme"
sync_subrepo "$AZURE_WIKI_SSH" "$TMP_WIKI" "GLaDOS.Wiki"
sync_subrepo "$AZURE_UWU_EXAMPLES_SSH" "$TMP_UWU_EXAMPLES" "GLaDOS.Uwu"

echo "Migration completed successfully."
rm -rf "$TMP_GITHUB"

cd $CURR_DIR