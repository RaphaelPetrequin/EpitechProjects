##
## EPITECH PROJECT, 2025
## GitDin.API
## File description:
## AuthJwt
##

from azure.functions import HttpResponse
from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass
import bcrypt, jwt, psycopg2
import datetime
from dotenv import load_dotenv
import os

if os.path.exists('secrets.env'):
    load_dotenv('secrets.env')

class AuthJwt:
    def __init__(self):
        self.algorithm = 'HS256'

    def login(self, email: str, password: str) -> (HttpResponse):
        if not email or not password:
            return HttpResponse(
                body='{"error": "Email and password are required"}',
                status_code=400,
                mimetype="application/json"
            )
        db = AzureDatabaseClass()
        db.connect()
        user = db.get_user_by_email(email)
        db.close()
        if not user:
            return HttpResponse(
                body='{"error": "Invalid credentials"}',
                status_code=401,
                mimetype="application/json"
            )
        role = user['role']
        ps_hash = user['hash']
        startup_id = None
        if role == 'founder':
            startup_id = user.get('startup_id', None)
        if not bcrypt.checkpw(password.encode(), ps_hash.encode()):
            return HttpResponse(
                body='{"error": "Invalid credentials"}',
                status_code=401,
                mimetype="application/json"
            )
        expire = datetime.datetime.utcnow() + datetime.timedelta(hours=4)
        token = jwt.encode({"sub": email,"role": role,"exp": expire, "startup_id": startup_id}, os.getenv('JWT_SECRET'), algorithm=self.algorithm)
        return HttpResponse(
            body=f'{{"token": "{token}", "role": "{role}", "name": "{user["name"]}", "email": "{email}", "startup_id": "{startup_id}", "id": "{user["id"]}"}}',
            status_code=200,
            mimetype="application/json"
        )

    def is_token_valid(self, req, role = None, startup_id = None) -> bool:
        auth_header = req.headers.get('Authorization')
        if not auth_header or not auth_header.startswith('Bearer '):
            return False
        token = auth_header.split(' ')[1]
        try:
            payload = jwt.decode(token, os.getenv('JWT_SECRET'), algorithms=[self.algorithm])
            if role is None:
                return True
            if payload.get("role") == "admin":
                return True
            if payload.get("role") == "founder":
                if startup_id is None:
                    return False
                else:
                    return payload.get("startup_id") == startup_id 
            return False
        except (jwt.ExpiredSignatureError, jwt.InvalidTokenError):
            return False

    def get_name(self, req) -> str:
        if self.is_token_valid(req):
            auth_header = req.headers.get('Authorization')
            token = auth_header.split(' ')[1]
            payload = jwt.decode(token, os.getenv('JWT_SECRET'), algorithms=[self.algorithm])
            return payload.get("name")
        return ""