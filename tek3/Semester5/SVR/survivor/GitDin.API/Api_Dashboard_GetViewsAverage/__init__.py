import json
import logging

from azure.functions import HttpRequest, HttpResponse
from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass
from Auth_Jwt_Class.AuthJwt import AuthJwt

def main(req: HttpRequest) -> HttpResponse:
    auth = AuthJwt()
    if not auth.is_token_valid(req, "admin"):
        return HttpResponse("Invalid token", status_code=401)

    amount = req.route_params.get('amount')
    if amount is None or not amount.isdigit() or int(amount) <= 0:
        return HttpResponse(
            "Invalid amount parameter. It must be a positive integer.",
            status_code=400
        )
    logging.info(f"Fetching {amount} dashboard views.")

    db = AzureDatabaseClass()
    db.connect()
    average_views = db.get_dashboard_views_average(int(amount))
    db.close()
    return HttpResponse(
        json.dumps({"average": average_views}),
        mimetype="application/json"
    )