import json
import logging

from azure.functions import HttpRequest, HttpResponse
from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass
from Auth_Jwt_Class.AuthJwt import AuthJwt

def main(req: HttpRequest) -> HttpResponse:
    auth = AuthJwt()
    if not auth.is_token_valid(req, "admin"):
        return HttpResponse("Invalid token", status_code=401)
    db = AzureDatabaseClass()
    investors = db.get_investors_amount()
    db.close()
    return HttpResponse(
        body=json.dumps({"investor_amount": investors}),
        status_code=200,
        mimetype="application/json"
    )