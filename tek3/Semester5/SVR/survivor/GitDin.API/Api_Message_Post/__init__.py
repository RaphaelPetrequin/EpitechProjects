import json
import os
import requests

from azure.functions import HttpRequest, HttpResponse

from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass

def main(req: HttpRequest) -> HttpResponse:
    db = AzureDatabaseClass()
    try:
        body = req.get_json()
        if "data" in body:
            body = body["data"]
        db.post_message(body)
    except Exception as e:
        db.close()
        return HttpResponse(
            json.dumps({"error": str(e)}),
            status_code=400,
            mimetype="application/json"
        )
    db.close()
    return HttpResponse(
        json.dumps({"message": "Message posted successfully"}),
        status_code=200,
        mimetype="application/json"
    )