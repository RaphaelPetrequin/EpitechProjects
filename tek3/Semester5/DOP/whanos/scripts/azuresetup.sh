NAME="whanosFranceCentral"
LOCATION="France Central"

Y=$1

# Verify if Azure CLI is installed
az version

if [ $? -ne 0 ]; then
    echo "Azure CLI is not installed. Installing Azure CLI..."
else
    echo "Azure CLI is already installed."
fi

# Verify if Azure CLI is logged in
az account show

if [ $? -ne 0 ]; then
    echo "Azure CLI is not logged in. Logging in..."
    az login
    if [ $? -ne 0 ]; then
        echo "Login failed. Please check your Azure credentials."
        exit 1
    else
        echo "Login successful."
    fi
else
    echo "Azure CLI is logged in."
fi

check_yes_no() {
    string="$1"
    function_name="$2"
    if [ "$Y" == "y" ]; then
        $function_name
        return
    fi
    echo "$string (y/n)?"
    read -r response
    case "$response" in
        [Yy]* ) $function_name;;
        [Nn]* ) echo "Operation cancelled.";;
        * ) echo "Please answer y or n.";;
    esac
}

# Create a resource group
create_resource_group() {
    echo "Creating resource group..."
    az group create --name "${NAME}Group" --location "$LOCATION"
}

# Create a virtual network and subnet
create_virtual_network() {
    az network vnet create \
    --resource-group "${NAME}Group" \
    --name "${NAME}VNet" \
    --subnet-name "${NAME}Subnet"
}

# Create a Network Security Group (NSG) to secure the traffic
create_network_security_group() {
    az network nsg create \
      --resource-group "${NAME}Group" \
      --name "${NAME}NSG"
}

# Add SSH rule to the NSG
create_ssh_nsg_rule() {
    az network nsg rule create \
    --resource-group "${NAME}Group" \
    --nsg-name "${NAME}NSG" \
    --name allowSSH \
    --protocol tcp \
    --priority 1000 \
    --destination-port-range 22 \
    --access allow
}

selectSSH() {
    echo "Available SSH:"
    for i in "${!validSSHPublic[@]}"; do
        echo "$i: ${validSSHPublic[$i]}"
    done

    echo "Select an SSH key by number:"
    read -r selectedSSH
    if ! [[ "$selectedSSH" =~ ^[0-9]+$ ]] || [ "$selectedSSH" -lt 0 ]; then
        echo "Not a valid number >= 0"
        exit 1
    fi
    if [ "$selectedSSH" -ge "${#validSSHPublic[@]}" ]; then
        echo "SSH index out of range"
        exit 1
    fi
}

check_Valid_SSH() {
    validSSHPublic=($(ls ~/.ssh | grep .pub))
    if [ ${#validSSHPublic[@]} -eq 0 ]; then
        echo "No SSH keys found in ~/.ssh. Please create an SSH key pair."
        exit 1
    fi
    if [ ${#validSSHPublic[@]} -eq 1 ]; then
        selectedSSH=0
    else
        echo "There are multiple SSH keys available."
        selectSSH
    fi
}

create_nic() {
  local vm=$1
  az network nic create \
    --resource-group "${NAME}Group" \
    --name "${vm}NIC" \
    --vnet-name "${NAME}VNet" \
    --subnet "${NAME}Subnet" \
    --network-security-group "${NAME}NSG"
}

create_public_ip() {
  local vm=$1
  az network public-ip create \
    --resource-group "${NAME}Group" \
    --name "${vm}PublicIP"
}

create_public_nic() {
  local vm=$1
  az network nic create \
    --resource-group "${NAME}Group" \
    --name "${vm}NIC" \
    --vnet-name "${NAME}VNet" \
    --subnet "${NAME}Subnet" \
    --network-security-group "${NAME}NSG" \
    --public-ip-address "${vm}PublicIP"
}

create_vm() {
  local vm=$1
  local size=${vm_sizes[$vm]:-Standard_B1s}
  echo "Creating VM: $vm with size: $size"
  az vm create \
    --resource-group "${NAME}Group" \
    --name "$vm" \
    --nics "${vm}NIC" \
    --image Debian:debian-12:12-gen2:latest \
    --admin-username ansibleuser \
    --authentication-type ssh \
    --ssh-key-values "${HOME}/.ssh/${validSSHPublic[$selectedSSH]}" \
    --size "$size" \
    --output table
}

create_jenkins_vm() {
    vm="jenkins"
    declare -A vm_sizes
    vm_sizes=( ["jenkins"]="Standard_B2s" )

    echo "Creating Public Jenkins VM..."
    create_public_ip "$vm"
    create_public_nic "$vm"
    create_vm "$vm"

    echo "All Jenkins VM created."
}

create_8080_nsg_rule() {
    az network nsg rule create \
    --resource-group "${NAME}Group" \
    --nsg-name "${NAME}NSG" \
    --name allowJenkinsHTTP \
    --protocol tcp \
    --priority 1010 \
    --destination-port-range 8080 \
    --access allow \
    --description "Allow public access to Jenkins UI on port 8080"
}

create_5000_nsg_rule() {
    az network nsg rule create \
    --resource-group "${NAME}Group" \
    --nsg-name "${NAME}NSG" \
    --name allowJenkinsHTTP5000 \
    --protocol tcp \
    --priority 1020 \
    --destination-port-range 5000 \
    --access allow \
    --description "Allow public access to Jenkins UI on port 5000"
}

# Main script execution
check_yes_no "Do you want to create the resource group?" create_resource_group
check_yes_no "Do you want to create the virtual network and subnet?" create_virtual_network
check_yes_no "Do you want to create the Network Security Group (NSG)?" create_network_security_group
check_yes_no "Do you want to add SSH rule to the NSG?" create_ssh_nsg_rule
check_yes_no "Do you want to create the Jenkins VM?" create_jenkins_vm
check_yes_no "Do you want to add HTTP rule for Jenkins to the NSG?" create_8080_nsg_rule
check_yes_no "Do you want to add HTTP rule for Whanos to the NSG?" create_5000_nsg_rule