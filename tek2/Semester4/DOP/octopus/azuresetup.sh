NAME="octopus"
LOCATION="East US"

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

# Create a resource group
az group create --name "${NAME}Group" --location "$LOCATION"

# Create a virtual network and subnet
az network vnet create \
  --resource-group "${NAME}Group" \
  --name "${NAME}VNet" \
  --subnet-name "${NAME}Subnet"

# Create a Network Security Group (NSG) to secure the traffic
az network nsg create \
  --resource-group "${NAME}Group" \
  --name "${NAME}NSG"

# Add SSH rule to the NSG
az network nsg rule create \
  --resource-group "${NAME}Group" \
  --nsg-name "${NAME}NSG" \
  --name allowSSH \
  --protocol tcp \
  --priority 1000 \
  --destination-port-range 22 \
  --access allow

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



echo "Creating bastion host..."
echo "Creating bastion host public IP..."
az network public-ip create \
  --resource-group "${NAME}Group" \
  --name bastionPublicIP

echo "Creating bastion host NIC..."
az network nic create \
  --resource-group "${NAME}Group" \
  --name bastionNIC \
  --vnet-name "${NAME}VNet" \
  --subnet "${NAME}Subnet" \
  --network-security-group "${NAME}NSG" \
  --public-ip-address bastionPublicIP

echo "Creating bastion host VM..."
az vm create \
  --resource-group "${NAME}Group" \
  --name bastion \
  --nics bastionNIC \
  --image Debian:debian-12:12-gen2:latest \
  --admin-username ansibleuser \
  --authentication-type ssh \
  --ssh-key-values "~/.ssh/${validSSHPublic[$selectedSSH]}" \
  --size Standard_DS1_v2 \
  --output table
echo "Bastion host created."



declare -A vm_sizes=(
  [poll]=Standard_B1s
  [redis]=Standard_B1s
  [postgres]=Standard_B1s
  [result]=Standard_B1s
  [worker]=Standard_DS1_v2
)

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
    --ssh-key-values "~/.ssh/${validSSHPublic[$selectedSSH]}" \
    --size "$size" \
    --output table
}


private_vms=("postgres" "redis" "worker")

public_vm=("poll" "result")

echo "Creating Private VMs..."
for vm in "${private_vms[@]}"; do
  create_nic "$vm"
  create_vm "$vm"
done

echo "Creating Public VMs..."
for vm in "${public_vm[@]}"; do
  create_public_ip "$vm"
  create_public_nic "$vm"
  create_vm "$vm"
done

echo "All VMs created."
