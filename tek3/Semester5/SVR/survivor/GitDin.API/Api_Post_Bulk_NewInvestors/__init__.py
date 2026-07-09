import json
import logging

from azure.functions import HttpRequest, HttpResponse
from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass

def main(req: HttpRequest) -> HttpResponse:
    try:
        body = req.get_json()
        logging.info(f"Request body: {body}")
        if not isinstance(body, list):
            raise ValueError("Expected a list of investors")
    except Exception as e:
        logging.error(f"Invalid request body: {e}")
        return HttpResponse(
            body=json.dumps({"error": f"Invalid request body: {e}"}),
            status_code=400,
            mimetype="application/json"
        )

    results = []
    for investor in body:
        try:
            name = investor['name']
            legal_status = investor.get('legal_status', None)
            address = investor.get('address', None)
            email = investor['email']
            phone = investor.get('phone', None)
            created_at = investor.get('created_at', None)
            description = investor.get('description', None)
            investor_type = investor.get('investor_type', None)
            investment_focus = investor.get('investment_focus', None)
            id = investor['id']
            results.append({
                "id": id,
                "name": name,
                "legal_status": legal_status,
                "address": address,
                "email": email,
                "phone": phone,
                "created_at": created_at,
                "description": description,
                "investor_type": investor_type,
                "investment_focus": investment_focus
            })
        except KeyError as e:
            logging.error(f"Missing key in investor: {e}")
            results.append({
                "error": f"Missing key: {e}",
                "investor": investor
            })
    db = AzureDatabaseClass()
    db.connect()
    for investor in results:
        if "error" not in investor:
            db.upsert_investor(investor)
    db.close()
    return HttpResponse(
        body=json.dumps(results),
        status_code=201,
        mimetype="application/json"
    )