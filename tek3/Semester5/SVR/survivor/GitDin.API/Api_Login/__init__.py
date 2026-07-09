import json
import logging

from azure.functions import HttpRequest, HttpResponse
from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass
from Auth_Jwt_Class.AuthJwt import AuthJwt

def main(req: HttpRequest) -> HttpResponse:
    body = req.get_json()
    email = body.get('email')
    password = body.get('password')
    auth = AuthJwt()
    return auth.login(email, password)
