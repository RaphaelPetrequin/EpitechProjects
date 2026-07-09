ssh-add -l

if [ $? -ne 0 ]; then
    echo "SSH agent is not running. Starting it now..."
    eval "$(ssh-agent -s)"
    ssh-add ~/.ssh/id_ed25519
fi

ansible-playbook -i ansible/inventory/hosts.ini --vault-password-file=.vault_password ansible/playbooks/main.yml -e "project_root=$(pwd)"
