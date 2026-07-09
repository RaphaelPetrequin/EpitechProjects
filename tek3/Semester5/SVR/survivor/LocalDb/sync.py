##
## EPITECH PROJECT, 2025
## LocalDb
## File description:
## sync
##

import pyodbc
from dotenv import dotenv_values
import requests

config = dotenv_values("secrets.env")

azure_server = 'gitdinserver.database.windows.net'
azure_db = 'GitBinSqlDatabase'
username = 'titouan'
password = config['SA_DB_PASSWORD']
driver = '{ODBC Driver 18 for SQL Server}'

def connect_to_azure():
    # Création de la connexion
    try:
        conn = pyodbc.connect(f'DRIVER={driver};SERVER={azure_server};DATABASE={azure_db};UID={username};PWD={password};Encrypt=yes;TrustServerCertificate=no;Connection Timeout=30;')
        print("Connexion réussie !")
    except Exception as e:
        print("Erreur de connexion :", e)

    # Création d'un curseur et exécution d'une requête
    cursor = conn.cursor()
    cursor.execute("""
    SELECT TABLE_SCHEMA, TABLE_NAME
    FROM INFORMATION_SCHEMA.TABLES
    WHERE TABLE_TYPE = 'BASE TABLE'
    ORDER BY TABLE_SCHEMA, TABLE_NAME
    """)
    rows = cursor.fetchall()

    # Affichage des résultats
    for row in rows:
        print(row)

    # Fermeture
    cursor.close()
    conn.close()

def connect_to_db():
    conn = pyodbc.connect(
        'DRIVER={ODBC Driver 18 for SQL Server};'
        'SERVER=127.0.0.1,1433;'
        'UID=sa;'
        'PWD=' + config['SA_DB_PASSWORD'] + ';'
        'TrustServerCertificate=yes;'
    )
    return conn

def get_jeb_api_data():
    startups    = requests.get(f"{config['BASE_URL']}/startups", headers={"x-api-key": config['API_KEY']}).json()
    investors   = requests.get(f"{config['BASE_URL']}/investors", headers={"x-api-key": config['API_KEY']}).json()
    partners    = requests.get(f"{config['BASE_URL']}/partners", headers={"x-api-key": config['API_KEY']}).json()
    news        = requests.get(f"{config['BASE_URL']}/news", headers={"x-api-key": config['API_KEY']}).json()
    events      = requests.get(f"{config['BASE_URL']}/events", headers={"x-api-key": config['API_KEY']}).json()
    users       = requests.get(f"{config['BASE_URL']}/users", headers={"x-api-key": config['API_KEY']}).json()
    return startups, investors, partners, news, events, users


def main():
    # conn = connect_to_db()
    # cursor = conn.cursor()
    # conn.close()
    connect_to_azure()

if __name__ == "__main__":
    main()
