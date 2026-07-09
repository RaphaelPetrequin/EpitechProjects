import json

from azure.functions import HttpRequest, HttpResponse
from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass
from Auth_Jwt_Class.AuthJwt import AuthJwt

def main(req: HttpRequest) -> HttpResponse:
    auth = AuthJwt()
    if not auth.is_token_valid(req, "admin"):
        return HttpResponse("Invalid token", status_code=401)

    db = AzureDatabaseClass()
    total_funded = db.get_total_funded()
    db.close()
    return HttpResponse(
        json.dumps({"total_funded": total_funded}),
        mimetype="application/json"
    )