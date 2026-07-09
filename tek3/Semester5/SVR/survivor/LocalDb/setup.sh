##
## EPITECH PROJECT, 2025
## LocalDb
## File description:
## setup
##

./create_db.sh

if [ $? -eq 0 ]; then
    echo "Database created successfully."
else
    echo "Failed to create database."
    exit 1
fi

if [ $((docker ps | grep "0.0.0.0:1433->1433/tcp") | wc -l ) -eq 1 ]; then
    echo "The port 1433 is being used."
else
    echo "The port 1433 is not being used."
    exit 1
fi

python -m venv venv
source venv/bin/activate

venv/bin/pip install -r requirements.txt
python create_application_user.py

if [ $? -eq 0 ]; then
    echo "User created successfully."
else
    echo "User creation failed."
    exit 1
fi

sudo ufw allow 1433/tcp
sudo ufw reload

echo "Firewall rules reloaded."

echo "Public IP address:"
curl https://ipinfo.io/ip

echo "Setup completed successfully."