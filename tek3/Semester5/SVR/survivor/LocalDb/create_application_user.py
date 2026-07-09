import pyodbc
from dotenv import dotenv_values
import time

config = dotenv_values("secrets.env")

time.sleep(30) # Let the time to the server to start properly

conn = pyodbc.connect(
    'DRIVER={ODBC Driver 18 for SQL Server};'
    'SERVER=127.0.0.1,1433;'
    'UID=sa;'
    'PWD=' + config['SA_DB_PASSWORD'] + ';'
    'TrustServerCertificate=yes;'
)

cursor = conn.cursor()

cursor.execute(f"""
CREATE LOGIN app_user WITH PASSWORD = '{config['APP_USER_PASSWORD']}';
CREATE USER app_user FOR LOGIN app_user;
ALTER ROLE db_datareader ADD MEMBER app_user;
ALTER ROLE db_datawriter ADD MEMBER app_user;
""")
conn.close()