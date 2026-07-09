import json
import logging

from azure.functions import HttpRequest, HttpResponse

from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass

def main(req: HttpRequest) -> HttpResponse:
    try:
        body = req.get_json()
        logging.info(f"Request body: {body}")
        if not isinstance(body, list):
            raise ValueError("Expected a list of partners")
    except Exception as e:
        logging.error(f"Invalid request body: {e}")
        return HttpResponse(
            body=json.dumps({"error": f"Invalid request body: {e}"}),
            status_code=400,
            mimetype="application/json"
        )

    results = []
    for partner in body:
        try:
            name = partner['name']
            legal_status = partner.get('legal_status', None)
            address = partner.get('address', None)
            email = partner['email']
            phone = partner.get('phone', None)
            created_at = partner.get('created_at', None)
            description = partner.get('description', None)
            partnership_type = partner.get('partnership_type', None)
            id = partner['id']
            results.append({
                "id": id,
                "name": name,
                "legal_status": legal_status,
                "address": address,
                "email": email,
                "phone": phone,
                "created_at": created_at,
                "description": description,
                "partnership_type": partnership_type
            })
        except KeyError as e:
            logging.error(f"Missing key in partner: {e}")
            results.append({
                "error": f"Missing key: {e}",
                "partner": partner
            })
    db = AzureDatabaseClass()
    db.connect()
    for partner in results:
        if "error" not in partner:
            db.upsert_partner(partner)
    db.close()
    return HttpResponse(
        body=json.dumps(results),
        status_code=201,
        mimetype="application/json"
    )