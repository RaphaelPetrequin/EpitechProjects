import json
import os
import requests

from azure.functions import HttpRequest, HttpResponse

from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass

def main(req: HttpRequest) -> HttpResponse:
    startup_id = req.route_params.get('startup_id')
    if not startup_id or not startup_id.isdigit():
        return HttpResponse(
            json.dumps({"error": "Startup ID is required"}),
            status_code=400,
            mimetype="application/json"
        )
    db = AzureDatabaseClass()
    startup_id = int(startup_id)
    messages = db.get_messages_by_startup_id(startup_id)
    db.close()
    return HttpResponse(
        json.dumps({"messages": messages}),
        mimetype="application/json"
    )