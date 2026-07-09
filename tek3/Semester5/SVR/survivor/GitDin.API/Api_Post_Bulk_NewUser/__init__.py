import json
import logging

from azure.functions import HttpRequest, HttpResponse

from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass

def main(req: HttpRequest) -> HttpResponse:
    try:
        body = req.get_json()
        logging.info(f"Request body: {body}")
        if not isinstance(body, list):
            raise ValueError("Expected a list of users")
    except Exception as e:
        logging.error(f"Invalid request body: {e}")
        return HttpResponse(
            body=json.dumps({"error": f"Invalid request body: {e}"}),
            status_code=400,
            mimetype="application/json"
        )

    results = []
    for user in body:
        try:
            id = user['id']
            name = user['name']
            email = user['email']
            role = user['role']
            founder_id = user.get('founder_id')
            investor_id = user.get('investor_id')
            results.append({
                "id": id,
                "name": name,
                "email": email,
                "founder_id": founder_id,
                "investor_id": investor_id,
                "role": role
            })
        except KeyError as e:
            logging.error(f"Missing key in user: {e}")
            results.append({
                "error": f"Missing key: {e}",
                "user": user
            })
    db = AzureDatabaseClass()
    db.connect()
    for user in results:
        if "error" not in user:
            db.upsert_user(user)
    db.close()
    return HttpResponse(
        body=json.dumps(results),
        status_code=201,
        mimetype="application/json"
    )