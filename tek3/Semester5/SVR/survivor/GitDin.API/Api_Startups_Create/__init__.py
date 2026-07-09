import json
import logging

from azure.functions import HttpRequest, HttpResponse

from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass
from Auth_Jwt_Class.AuthJwt import AuthJwt

def main(req: HttpRequest) -> HttpResponse:
    # auth = AuthJwt()
    # if not auth.is_token_valid(req, "admin"):
    #     return HttpResponse("Invalid token", status_code=401)
    new_startup = req.get_body()
    logging.info(f"New startup data received: {new_startup}")
    db = AzureDatabaseClass()
    db.connect()
    try:
        startup_dict = json.loads(new_startup)
        if 'id' in startup_dict:
            return HttpResponse(
                "ID should not be provided when creating a new startup in other scenarios than bulk post",
                status_code=400
            )
        new_id = db.create_startup_without_id(startup_dict)
        founders = []
        for founder in startup_dict.get('founders', []):
            logging.info(f"Processing founder: {founder} {new_id}")
            try:
                founders.append({
                    "name": founder['name'],
                    "id": founder['id'],
                    "startup_id": new_id
                })
            except KeyError as e:
                logging.error(f"Missing key in founder: {e}")
                founders.append({
                    "error": f"Missing key: {e}",
                    "founder": founder,
                    "startup_id": new_id
                })
        for founder in founders:
            if 'error' not in founder:
                db.upsert_founder(founder)
    except Exception as e:
        logging.error(f"Error creating startup: {e}")
        db.close()
        return HttpResponse(
            "Error creating startup",
            status_code=500
        )
    db.close()
    return HttpResponse(
        status_code=200,
        body=json.dumps({"message": "Startup created successfully"}),
        mimetype="application/json"
    )
