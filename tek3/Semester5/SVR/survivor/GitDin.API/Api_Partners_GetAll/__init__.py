import json
import logging

from azure.functions import HttpRequest, HttpResponse
from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass

def main(req: HttpRequest) -> HttpResponse:
    db = AzureDatabaseClass()
    partners = db.get_partners()
    db.close()
    return HttpResponse(
        json.dumps({"partners": partners}),
        mimetype="application/json"
    )