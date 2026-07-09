import json
import logging

from azure.functions import HttpRequest, HttpResponse

from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass
from Auth_Jwt_Class.AuthJwt import AuthJwt

def main(req: HttpRequest) -> HttpResponse:
    startup_id = req.route_params.get('id')
    if startup_id is None or not startup_id.isdigit() or int(startup_id) <= 0:
        return HttpResponse(
            f"Invalid id parameter. It must be a positive integer, got '{startup_id}'",
            status_code=400
        )
    # auth = AuthJwt()
    # if not auth.is_token_valid(req, "admin", startup_dict.get('id', None)):
    #     return HttpResponse("Invalid token", status_code=401)
    logging.info(f"Removing startup data received: {startup_id}")
    db = AzureDatabaseClass()
    db.connect()
    try:
        db.delete_startup(int(startup_id))
    except Exception as e:
        logging.error(f"Error deleting startup: {e}")
        db.close()
        return HttpResponse(
            "Error deleting startup",
            status_code=500
        )
    db.close()
    return HttpResponse(
        status_code=200,
        mimetype="application/json"
    )
