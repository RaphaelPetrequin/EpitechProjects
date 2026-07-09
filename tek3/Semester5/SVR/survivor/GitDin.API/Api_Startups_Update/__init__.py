import json
import logging

from azure.functions import HttpRequest, HttpResponse

from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass
from Auth_Jwt_Class.AuthJwt import AuthJwt

def main(req: HttpRequest) -> HttpResponse:
    new_startup = req.get_body()
    startup_dict = json.loads(new_startup)

    # auth = AuthJwt()
    # if not auth.is_token_valid(req, "admin", startup_dict.get('id', None)):
    #     return HttpResponse("Invalid token", status_code=401)
    logging.info(f"New startup data received: {startup_dict}")
    db = AzureDatabaseClass()
    db.connect()
    try:
        db.update_startup(startup_dict)
    except Exception as e:
        logging.error(f"Error updating startup: {e}")
        db.close()
        return HttpResponse(
            "Error updating startup",
            status_code=500
        )
    db.close()
    return HttpResponse(
        status_code=200,
        mimetype="application/json"
    )
