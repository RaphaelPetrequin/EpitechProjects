import json
import logging

from azure.functions import HttpRequest, HttpResponse
from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass
from Auth_Jwt_Class.AuthJwt import AuthJwt

def main(req: HttpRequest) -> HttpResponse:
    amount = req.route_params.get('amount')
    if amount is None or not amount.isdigit() or int(amount) <= 0:
        if amount == "add":
            db = AzureDatabaseClass()
            db.connect()
            db.add_dashboard_today_view()
            db.close()
            return HttpResponse(
                status_code=200,
                mimetype="application/json"
            )
        return HttpResponse(
            f"Invalid amount parameter. It must be a positive integer, got '{amount}'",
            status_code=400
        )
    auth = AuthJwt()
    if not auth.is_token_valid(req, "admin"):
        return HttpResponse("Invalid token", status_code=401)

    logging.info(f"Fetching {amount} dashboard views.")

    db = AzureDatabaseClass()
    db.connect()
    views = db.get_dashboard_views(int(amount))
    db.close()
    return HttpResponse(
        json.dumps(views),
        mimetype="application/json"
    )