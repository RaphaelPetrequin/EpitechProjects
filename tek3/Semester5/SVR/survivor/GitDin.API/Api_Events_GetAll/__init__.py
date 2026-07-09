import json
import logging

from azure.functions import HttpRequest, HttpResponse
from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass

def main(req: HttpRequest) -> HttpResponse:
    db = AzureDatabaseClass()
    events = db.get_events()
    db.close()
    return HttpResponse(
        json.dumps({"events": events}),
        mimetype="application/json"
    )