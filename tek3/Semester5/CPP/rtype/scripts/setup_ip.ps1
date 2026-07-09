# -------------------- Detect public IP --------------------
try {
    $PublicIP = Invoke-RestMethod -Uri "https://api.ipify.org"
} catch {
    Write-Error "Failed to retrieve public IP."
    exit 1
}

Write-Host "Detected public IP: $PublicIP"

# -------------------- Setup NAT loopback --------------------
# Note: Windows requires running PowerShell as Administrator

# Check if NAT exists already (optional)
$natName = "RTypeLoopbackNAT"
$existingNat = Get-NetNat -Name $natName -ErrorAction SilentlyContinue
if ($existingNat) {
    Write-Host "NAT '$natName' already exists. Removing..."
    Remove-NetNat -Name $natName
}

# Create a NAT to redirect traffic to localhost
# This works for Windows 10/11 with the built-in NAT feature
Write-Host "Creating NAT for UDP port 12345 to 127.0.0.1..."
New-NetNat -Name $natName -ExternalIPInterfaceAddressPrefix "$PublicIP/32" -InternalIPInterfaceAddressPrefix "127.0.0.1/32"

# Add a port mapping for UDP
Add-NetNatStaticMapping -NatName $natName -Protocol UDP -ExternalIPAddress $PublicIP `
    -ExternalPort 12345 -InternalIPAddress 127.0.0.1 -InternalPort 12345

Write-Host "NAT setup complete."
