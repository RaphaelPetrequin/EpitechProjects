import json
import logging

from azure.functions import HttpRequest, HttpResponse
from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass
from Auth_Jwt_Class.AuthJwt import AuthJwt

def main(req: HttpRequest) -> HttpResponse:
    db = AzureDatabaseClass()
    users = db.get_users()
    db.close()
    return HttpResponse(
        json.dumps({"users": users}),
        mimetype="application/json"
    )