import json
import logging

from azure.functions import HttpRequest, HttpResponse
from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass

def main(req: HttpRequest) -> HttpResponse:
    db = AzureDatabaseClass()
    investors = db.get_investors()
    db.close()
    return HttpResponse(
        body=json.dumps(investors),
        status_code=200,
        mimetype="application/json"
    )