import json
import logging

from azure.functions import HttpRequest, HttpResponse
from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass
from Auth_Jwt_Class.AuthJwt import AuthJwt

def main(req: HttpRequest) -> HttpResponse:
    id = req.route_params.get('id')
    if not id or not id.isdigit():
        return HttpResponse(
            json.dumps({"error": "User ID is required"}),
            status_code=400,
            mimetype="application/json"
        )
    id = int(id)
    body = req.get_json()
    db = AzureDatabaseClass()
    users = db.update_user(body, id)
    db.close()
    return HttpResponse(
        json.dumps({"users": users}),
        mimetype="application/json"
    )