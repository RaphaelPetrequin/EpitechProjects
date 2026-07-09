ssh-add -l

if [ $? -ne 0 ]; then
    echo "SSH agent is not running. Starting it now..."
    eval "$(ssh-agent -s)"
    ssh-add ~/.ssh/id_ed25519
fi


ansible-vault encrypt --vault-password-file .vault_pass.txt group_vars/all.yml

export ANSIBLE_VAULT_PASSWORD_FILE=/tmp/.vault_pass

cat .vault_pass.txt > /tmp/.vault_pass

ansible-playbook -i inventory.ini playbook.yml
