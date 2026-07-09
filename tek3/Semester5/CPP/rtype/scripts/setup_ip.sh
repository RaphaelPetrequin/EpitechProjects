#!/bin/bash

# -------------------- Detect local IP --------------------
PUBLIC_IP=$(curl -s https://api.ipify.org)
if [ -z "$PUBLIC_IP" ]; then
    echo "Failed to retrieve public IP address."
    exit 1
fi

# -------------------- Define port --------------------
PORT=12345

# -------------------- Setup NAT loopback --------------------
echo "Adding iptables DNAT rule for UDP port $PORT..."
sudo iptables -t nat -A OUTPUT -d "$PUBLIC_IP" -p udp --dport "$PORT" -j DNAT --to-destination 127.0.0.1:"$PORT"

sudo iptables -t nat -A POSTROUTING -p udp --sport "$PORT" -d 127.0.0.1 -j MASQUERADE
echo "NAT loopback setup complete."