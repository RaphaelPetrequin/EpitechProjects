import json
import logging

from azure.functions import HttpRequest, HttpResponse

from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass

def main(req: HttpRequest) -> HttpResponse:
    try:
        body = req.get_json()
        logging.info(f"Request body: {body}")
        if not isinstance(body, list):
            raise ValueError("Expected a list of startups")
    except Exception as e:
        logging.error(f"Invalid request body: {e}")
        return HttpResponse(
            body=json.dumps({"error": f"Invalid request body: {e}"}),
            status_code=400,
            mimetype="application/json"
        )

    results = []
    founders = []
    for startup in body:
        try:
            for founder in startup.get('founders', []):
                try:
                    founders.append({
                        "name": founder['name'],
                        "id": founder['id'],
                        "startup_id": startup['id']
                    })
                except KeyError as e:
                    logging.error(f"Missing key in founder: {e}")
                    founders.append({
                        "error": f"Missing key: {e}",
                        "founder": founder,
                        "startup_id": startup['id']
                    })
            id = startup['id']
            name = startup['name']
            email = startup['email']
            legal_status = startup.get('legal_status', None)
            address = startup.get('address', None)
            phone = startup.get('phone', None)
            sector = startup.get('sector', None)
            maturity = startup.get('maturity', None)
            created_at = startup.get('created_at', None)
            description = startup.get('description', None)
            website_url = startup.get('website_url', None)
            social_media_url = startup.get('social_media_url', None)
            project_status = startup.get('project_status', None)
            needs = startup.get('needs', None)

            results.append({
                "id": id,
                "name": name,
                "legal_status": legal_status,
                "address": address,
                "email": email,
                "phone": phone,
                "created_at": created_at,
                "description": description,
                "website_url": website_url,
                "social_media_url": social_media_url,
                "project_status": project_status,
                "needs": needs,
                "sector": sector,
                "maturity": maturity
            })
        except KeyError as e:
            logging.error(f"Missing key in startup: {e}")
            results.append({
                "error": f"Missing key: {e}",
                "startup": startup
            })
    db = AzureDatabaseClass()
    db.connect()
    for startup in results:
        if "error" not in startup:
            db.upsert_startup(startup)
    for founder in founders:
        if "error" not in founder:
            db.upsert_founder(founder)
    db.close()
    return HttpResponse(
        body=json.dumps(results),
        status_code=201,
        mimetype="application/json"
    )