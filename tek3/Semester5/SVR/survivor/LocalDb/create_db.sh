source secrets.env

docker volume create mysql-data

docker pull mcr.microsoft.com/mssql/server:2022-latest

docker run -e "ACCEPT_EULA=Y" \
           -e "SA_PASSWORD=$SA_DB_PASSWORD" \
           -p 1433:1433 \
           --name gitDin-Sql1 \
           --restart always \
           -v mysql-data:/var/opt/mssql \
           -d mcr.microsoft.com/mssql/server:2022-latest

