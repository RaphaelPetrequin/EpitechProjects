import json
import logging

from azure.functions import HttpRequest, HttpResponse
from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass

def main(req: HttpRequest) -> HttpResponse:
    db = AzureDatabaseClass()
    user_news = db.get_news()
    db.close()
    return HttpResponse(
        json.dumps({"user_news": user_news}),
        mimetype="application/json"
    )